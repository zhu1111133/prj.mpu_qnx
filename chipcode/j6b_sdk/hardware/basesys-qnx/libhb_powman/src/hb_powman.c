/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: hb_powman.c
 * @
 * @NO{S15E06C01}
 * @ASIL{B}
 */

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <errno.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <sys/shutdown.h>
#include <sys/procfs.h>
#include <dirent.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#include <osal.h>

#include "osal_log_ctx.h"
#include "hb_powman.h"

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_on	= HB_PM_STATE_ON;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_suspend	= HB_PM_STATE_SUSPEND;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_error	= HB_PM_STATE_ERROR;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static hb_pm_state_t *pm_states_list[]	= { &pm_state_on, &pm_state_suspend, &pm_state_error, NULL };

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_18_5_violation:SUPPRESS], ## violation reason SYSSW_V_18.5_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct hb_powman *hb_powman_create(char *name, char *locale, char *generic, void ***modes, int initial_alive_status, void *initial_mode)
{
	struct hb_powman *powman;

	if (name == NULL || locale == NULL || generic == NULL || modes == NULL || initial_mode == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "invalid input, please check input parameters\n");
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	powman = (struct hb_powman *)osal_kmalloc(sizeof(struct hb_powman), (int32_t)OSAL_KMALLOC_KERNEL);
	if (powman == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "hb_powman_create: malloc failed\n");
		return NULL;
	}

	powman->powman_states = (hb_pm_state_t **)modes;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	snprintf(powman->name, min(NAME_MAX_LEN, strlen(name) + 1), "%s", name);

	return powman;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_powman_connect(struct hb_powman *powman)
{
	hb_powman_msg_t msg;
	int32_t server_pid, server_chid;
	server_info_t *info;
	int32_t fd;

	if (powman == NULL) {
		return -EINVAL;
	}

	fd = shm_open(HB_POWMAN_SERVER_INFO_NAME, O_RDONLY, 0);
	if (fd == -1) {
		perror("shm_open");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "shm_open pm_server_info failed\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	info = mmap(NULL, sizeof(server_info_t), PROT_READ, MAP_SHARED, fd, 0);
	// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (info == MAP_FAILED) {
		perror("mmap");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "mmap shmem pm_server_info failed\n");
		close(fd);

		return -ENOMEM;
	}

	server_pid = info->pid;
	server_chid = info->chid;
	close(fd);
	munmap(info, sizeof(server_info_t));

	powman->attach = name_attach(NULL, powman->name, 0);
	if (powman->attach == NULL) {
		perror("name_attach");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "attach %s failed\n", powman->name);

		return -1;
	}

	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "get server pid:%d chid:%d\n", server_pid, server_chid);

	powman->coid = ConnectAttach(0, server_pid, server_chid, 0, 0);
	if (powman->coid == -1) {
		perror("ConnectAttach");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "connect attach server failed\n");
		name_detach(powman->attach, 0);

		return -1;
	}

	msg.type = HB_POWMAN_CONNECT;
	msg.chid = powman->attach->chid;
	msg.priority = powman->priority;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	snprintf(msg.name, min(NAME_MAX_LEN, strlen(powman->name) + 1), "%s", powman->name);
	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "%s connect to server\n", msg.name);

	if (MsgSend(powman->coid, &msg, sizeof(msg), NULL, 0) == -1) {
		perror("MsgSend connect");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "connect server failed\n");
		name_detach(powman->attach, 0);
		return -1;
	}

	return 0;
}

//coverity[misra_c_2012_rule_18_5_violation:SUPPRESS], ## violation reason SYSSW_V_18.5_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_powman_get_allowed_modes(struct hb_powman *powman, uint32_t *num_modes, void ***modes)
{
	int32_t ret = 0;
	int32_t idx;
	hb_powman_msg_t msg;
	hb_powman_states_t allowed_states;

	if (powman == NULL) {
		return -EINVAL;
	}
	msg.type = HB_POWMAN_GET_ALLOWED_MODES;
	msg.chid = powman->attach->chid;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	snprintf(msg.name, min(NAME_MAX_LEN, strlen(powman->name) + 1), "%s", powman->name);

	if (MsgSend(powman->coid, &msg, sizeof(msg), &allowed_states, sizeof(hb_powman_states_t)) == -1) {
		perror("MsgSend get_allowed_modes");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "%s get_allowed_modes failed\n", powman->name);
		return -1;
	}

	for (idx = 0; powman->powman_states[idx]!= NULL; idx++) {
		if (powman->powman_states[idx]->value == allowed_states.pm_states[0].value) {
			modes[0] = (void **)powman->powman_states[idx];
			*num_modes = 1;
			break;
		}
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_powman_set_current_mode(struct hb_powman *powman, uint32_t num_modes, void **modes)
{
	int32_t ret = 0;
	hb_powman_msg_t msg;

	if (powman == NULL) {
		return -EINVAL;
	}
	msg.type = HB_POWMAN_SET_CUR_MODE;
	msg.chid = powman->attach->chid;

	msg.powman_states.num_pm_states = 1;
	msg.powman_states.pm_states[0] = *(hb_pm_state_t *)modes;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	snprintf(msg.name, min(NAME_MAX_LEN, strlen(powman->name) + 1), "%s", powman->name);
	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "%s %s %d %s\n", powman->name,
		msg.powman_states.pm_states[0].domain, msg.powman_states.pm_states[0].value, msg.powman_states.pm_states[0].desc);

	if (MsgSend(powman->coid, &msg, sizeof(msg), NULL, 0) == -1) {
		perror("MsgSend set_current_mode");
		return -1;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_powman_request_allowed_modes_event(struct hb_powman *powman, struct sigevent *event)
{
	int32_t ret = 0;
	hb_powman_msg_t msg;

	if (powman == NULL) {
		return -EINVAL;
	}
	msg.type = HB_POWMAN_REQUEST_ALLOWED_MODES_EVENT;
	msg.chid = powman->attach->chid;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	snprintf(msg.name, min(NAME_MAX_LEN, strlen(powman->name) + 1), "%s", powman->name);
	memcpy(&msg.event, event, sizeof(struct sigevent));

	if (MsgSend(powman->coid, &msg, sizeof(msg), NULL, 0) == -1) {
		perror("MsgSend request_allowed_modes_event");
		return -1;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_powman_disconnect(struct hb_powman *powman)
{
	int32_t ret = 0;
	hb_powman_msg_t msg;

	if (powman == NULL) {
		return -EINVAL;
	}

	msg.type = HB_POWMAN_UNREGISTER;
	msg.chid = powman->attach->chid;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	snprintf(msg.name, min(NAME_MAX_LEN, strlen(powman->name) + 1), "%s", powman->name);

	if (MsgSend(powman->coid, &msg, sizeof(msg), NULL, 0) == -1) {
		perror("MsgSend disconnect");
		return -1;
	}

	ret = name_close(powman->coid);
	if (ret == -1) {
		perror("name_close");
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_powman_destroy(struct hb_powman *powman)
{
	int32_t ret = 0;

	if (powman == NULL) {
		return -EINVAL;
	}

	ret = name_detach(powman->attach, 0);
	if (ret == -1) {
		perror("name_detach");

		return -1;
	}

	osal_kfree(powman);

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static int hb_powman_allowed_mode_list_update(int32_t rcvid, struct hb_powman *powman, hb_pm_state_t *new_state)
{
	struct sigevent	event;
	void **mode = (void **)&pm_state_error;
	int status;

	if (new_state->value == pm_state_on.value) {
		HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "resume device\n");
		if (powman->pm_ops != NULL && powman->pm_ops->resume != NULL) {
			status = powman->pm_ops->resume(powman->dev);
			if (status) {
				HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "%s resume failed with %d\n", powman->name, status);
			} else {
				mode = (void **)&pm_state_on;
			}
		}
	} else if (new_state->value == pm_state_suspend.value) {
		HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "suspend device\n");
		if (powman->pm_ops != NULL && powman->pm_ops->suspend != NULL) {
			status = powman->pm_ops->suspend(powman->dev);
			if (status) {
				HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "%s suspend failed with %d\n", powman->name, status);
			} else {
				mode = (void **)&pm_state_suspend;
			}
		}
	} else {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "unsupport mode\n");
		MsgReply(rcvid, -1, NULL, 0);
		return -1;
	}
	MsgReply(rcvid, EOK, NULL, 0);

	status = hb_powman_set_current_mode(powman, 1, mode);
	if(status != 0) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "mode_set failed with %d\n", status);
		return status;
	}

	// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	SIGEV_PULSE_INIT(&event, powman->coid, 0, 0, NULL );
	status = hb_powman_request_allowed_modes_event(powman, &event);
	if(status != 0) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "Failed re-register for power events with %d\n", status);
	}

	return status;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static int32_t hb_powman_thread_fn(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct hb_powman *powman = (struct hb_powman *)data;
	int32_t rcvid;
	hb_powman_msg_t msg;

	while (!osal_thread_should_stop(&powman->thread)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		rcvid = MsgReceive(powman->attach->chid, &msg, sizeof(msg), NULL);
		if (rcvid == -1) {
			perror("MsgReceive");
			continue;
		}
		HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "recive msg type %d\n", msg.type);

		if (msg.type == HB_POWMAN_CHANGE_ALLOWED_MODES) {
			HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "Power state update\n");
			hb_powman_allowed_mode_list_update(rcvid, powman, &msg.powman_states.pm_states[0]);
			continue;
		} else {
			MsgReply(rcvid, ENOSYS, NULL, 0);
		}
		osal_msleep(10);
	}

	hb_powman_disconnect(powman);
	hb_powman_destroy(powman);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static int32_t hb_powman_thread_init(struct hb_powman *powman)
{
	int ret = 0;
	osal_thread_attr_t attr = {0};

	snprintf(attr.name, sizeof(attr.name), powman->name);

	ret = osal_thread_init(&powman->thread, &attr, hb_powman_thread_fn, (void*)powman);
	if (ret) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "create monitor thread for %s failed with %d\n", powman->name, ret);
		return ret;
	}

	ret = osal_thread_start(&powman->thread);
	if (ret < 0) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "thread start for %s failed with %d\n", powman->name, ret);
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct hb_powman *hb_powman_register(struct device *dev, char *name, int32_t priority, struct hb_powman_pm_ops* pm_ops)
{
	int ret;
	struct hb_powman *powman;

	if (dev == NULL || name == NULL || pm_ops == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "invalid input\n");
		return NULL;
	}

	powman = hb_powman_create(name, "test", "generic", (void ***)pm_states_list, 1, (void *)pm_states_list[0]);
	if (powman == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "hb_powman_create failed for %s\n", name);
		return NULL;
	}

	powman->priority = priority;

	ret = hb_powman_connect(powman);
	if (ret) {
		hb_powman_destroy(powman);
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "hb_powman_connect failed\n");
		return NULL;
	}
	powman->pm_ops = pm_ops;
	powman->dev = dev;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	snprintf(powman->name, min(sizeof(powman->name), strlen(name) + 1), "%s", name);

	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "Client %s registered to PM server.\n", powman->name);

	ret = hb_powman_thread_init(powman);
	if (ret) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "create monitor thread for %s failed with %d\n", name, ret);
		hb_powman_disconnect(powman);
		hb_powman_destroy(powman);

		return NULL;
	}

	return powman;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_powman_unregister(struct hb_powman *powman)
{
	if (powman == NULL) {
		return -EINVAL;
	}

	hb_powman_disconnect(powman);
	hb_powman_destroy(powman);

	return 0;
}
