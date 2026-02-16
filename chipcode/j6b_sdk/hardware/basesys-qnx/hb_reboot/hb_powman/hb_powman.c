#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <string.h>
#include <sched.h>
#include <sys/procmgr.h>

#include <osal.h>

#include "hb_powman_service.h"
#include "osal_log_ctx.h"

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_suspend = HB_PM_STATE_SUSPEND;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_on = HB_PM_STATE_ON;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_error = HB_PM_STATE_ERROR;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static struct hb_powman_service_data service_data;

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t hb_powman_ser_connect(int32_t rcvid, pid_t pid, hb_powman_msg_t *msg)
{
	int32_t client_coid;
	int32_t ret;
	hb_powman_client_t *tmp_client;

	client_coid = ConnectAttach(ND_LOCAL_NODE, pid, msg->chid, _NTO_SIDE_CHANNEL, 0);
	if (client_coid == -1) {
		perror("ConnectAttach to client");
		MsgReply(rcvid, -1, NULL, 0);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tmp_client = hb_powman_client_search(&service_data.client_tree, (uint32_t)pid, msg->name);
	if (tmp_client != NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR,
			"client already registered: %s pid=%d, chid=%d, coid=%d\n",
			msg->name, pid, msg->chid, client_coid);
		MsgReply(rcvid, -1, NULL, 0);
		return -1;
	}
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	tmp_client = (hb_powman_client_t *)osal_kmalloc(sizeof(hb_powman_client_t), (int32_t)OSAL_KMALLOC_KERNEL);
	if (tmp_client == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "hb_powman_create: malloc failed\n");
		MsgReply(rcvid, -ENOMEM, NULL, 0);
		return -ENOMEM;
	}
	tmp_client->pid = pid;
	tmp_client->coid = client_coid;
	tmp_client->priority = msg->priority;
	memcpy(tmp_client->name, msg->name, NAME_MAX_LEN);
	tmp_client->cur_state = pm_state_on;
	ret = hb_powman_client_add(&service_data.client_tree, tmp_client);
	if (ret != 0) {
		osal_kfree(tmp_client);
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "hb_powman_create: add pid %d to tree failed with %d\n", pid, ret);
		MsgReply(rcvid, -1, NULL, 0);
		return ret;
	}

	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "Client registered: %s pid=%d, chid=%d, coid=%d, priority=%d\n", msg->name, pid, msg->chid, client_coid, msg->priority);
	MsgReply(rcvid, EOK, NULL, 0);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_powman_sendmsg_to_all_clients(hb_powman_client_t *client, void *args)
{
	int32_t status;
	int32_t ret = 0;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	hb_powman_msg_t *msg = (hb_powman_msg_t *)args;
	HB_PM_PRINTF(HB_POWMAN_LOG_INFO, "Sending message to client %d %s\n", client->pid, client->name);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = MsgSend(client->coid, msg, sizeof(*msg), &status, sizeof(status));
	if (ret == -1) {
		perror("MsgSend to client");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "Failed to send message to client %d %s\n", client->pid, client->name);
	} else {
		HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "Client %d ack: %d\n", client->pid, status);
	}

	return ret;
}

static int32_t hb_powman_ser_change_allowed_modes(int32_t rcvid, pid_t pid, hb_powman_msg_t *msg)
{
	MsgReply(rcvid, EOK, NULL, 0);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_powman_client_state_check(hb_powman_client_t *client, void *args)
{
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	hb_pm_state_t *target_state = (hb_pm_state_t *)args;

	if (client->cur_state.value == pm_state_error.value) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "client %d %s is in error state\n", client->pid, client->name);
		return -1;
	}

	if (client->cur_state.value == target_state->value) {
		return 0;
	}

	return 1;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_powman_ser_get_allowed_modes(int32_t rcvid, pid_t pid, hb_powman_msg_t *msg)
{
	int32_t ret;
	hb_powman_states_t state;
	hb_powman_client_t *tmp_client;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tmp_client = hb_powman_client_search(&service_data.client_tree, pid, msg->name);
	if (tmp_client == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "failed to find client pid:%d %s\n", pid, msg->name);
		MsgReply(rcvid, -1, NULL, 0);
		return -1;
	}

	state.num_pm_states = 1;
	if (strcmp(tmp_client->name, "hb_shutdown") == 0) {
		ret = hb_powman_client_for_each(&service_data.client_tree, hb_powman_client_state_check, &pm_state_suspend);
		if (ret == 0) {
			state.pm_states[0] = pm_state_suspend;
		} else if (ret == -1) {
			state.pm_states[0] = pm_state_error;
		} else {
			state.pm_states[0] = pm_state_on;
		}
	} else {
		state.pm_states[0] = pm_state_suspend;
	}

	MsgReply(rcvid, EOK, &state, sizeof(state));

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t hb_powman_ser_set_cur_mode(int32_t rcvid, pid_t pid, hb_powman_msg_t *msg)
{
	hb_powman_client_t *tmp_client;
	hb_powman_msg_t send_msg;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tmp_client = hb_powman_client_search(&service_data.client_tree, pid, msg->name);
	if (tmp_client == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "failed to find client pid:%d %s\n", pid, msg->name);
		MsgReply(rcvid, -1, NULL, 0);
		return -1;
	}
	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "client pid:%d %s\n", pid, tmp_client->name);
	tmp_client->cur_state = msg->powman_states.pm_states[0];

	if (strcmp(tmp_client->name, "hb_shutdown") == 0) {
		/** notify all clients to shutdown */
		send_msg.type = HB_POWMAN_CHANGE_ALLOWED_MODES;
		send_msg.powman_states.pm_states[0] = pm_state_suspend;
		ret = hb_powman_client_for_each_by_priority(&service_data.client_tree, hb_powman_sendmsg_to_all_clients, &send_msg);
		if (ret != 0) {
			HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "Failed to send change allowed modes to all clients\n");
		} else {
			HB_PM_PRINTF(HB_POWMAN_LOG_INFO, "All clients notified. Proceeding with shutdown...\n");
		}
	} else {
		/** do nothing for other clients */
	}

	MsgReply(rcvid, ret, NULL, 0);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_powman_ser_request_allowed_modes_event(int32_t rcvid, pid_t pid, hb_powman_msg_t *msg)
{
	hb_powman_client_t *tmp_client;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tmp_client = hb_powman_client_search(&service_data.client_tree, pid, msg->name);
	if (tmp_client == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "failed to find client pid:%d %s\n", pid, msg->name);
		MsgReply(rcvid, -1, NULL, 0);
		return -1;
	}
	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "client pid:%d\n", pid);

	MsgReply(rcvid, EOK, NULL, 0);

	return 0;
}

static int32_t hb_powman_ser_remove(pid_t pid)
{
	struct rb_node *current, *next;
	current = rb_first(&service_data.client_tree);
	while (current != NULL) {
		next = rb_next(current);
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		hb_powman_client_t *this = rb_entry(current, hb_powman_client_t, node);
		if (this->pid == pid) {
			rb_erase(current, &service_data.client_tree);
			osal_kfree(this);
		}
		current = next;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_powman_ser_unregister(int32_t rcvid, pid_t pid, hb_powman_msg_t *msg)
{
	hb_powman_client_t *client = NULL;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	client = hb_powman_client_delete(&service_data.client_tree, pid, msg->name);
	if (client == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "failed to remove client %d %s\n", pid, msg->name);
		MsgReply(rcvid, -1, NULL, 0);
		return -1;
	}
	osal_kfree(client);

	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "Client unregistered: pid=%d, chid=%d\n", pid, msg->chid);
	MsgReply(rcvid, EOK, NULL, 0);

	return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t main(void) {
	name_attach_t *attach;
	hb_powman_msg_t msg;
	int32_t rcvid;
	int32_t fd;
	server_info_t *ser_info;

	service_data.chid = ChannelCreate(0);
	if (service_data.chid == -1) {
		perror("ChannelCreate");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "channel create failed\n");
		return -1;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	fd = shm_open(HB_POWMAN_SERVER_INFO_NAME, O_CREAT | O_RDWR, 0666);
	if (fd == -1) {
		perror("shm_open");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "shm_open pm_server_info failed\n");
		ChannelDestroy(service_data.chid);

		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ftruncate(fd, sizeof(server_info_t));
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ser_info = mmap(NULL, sizeof(server_info_t), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	if (ser_info == MAP_FAILED) {
		perror("mmap");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "mmap shmem pm_server_info failed\n");
		ChannelDestroy(service_data.chid);
		shm_unlink(HB_POWMAN_SERVER_INFO_NAME);
		close(fd);

		return -ENOMEM;
	}

	ser_info->pid = getpid();
	ser_info->chid = service_data.chid;
	munmap(ser_info, sizeof(server_info_t));
	close(fd);

	attach = name_attach(NULL, HB_POWMAN_SERVER_NAME, 0);
	if (attach == NULL) {
		perror("name_attach");
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "attach pm_server failed\n");
		ChannelDestroy(service_data.chid);
		shm_unlink(HB_POWMAN_SERVER_NAME);

		return -1;
	}

	osal_spin_init(&service_data.lock);
	service_data.client_tree = RB_ROOT;

	HB_PM_PRINTF(HB_POWMAN_LOG_INFO, "PM Server started.\n");

	while (1) {
		struct _msg_info info;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		rcvid = MsgReceive(service_data.chid, &msg, sizeof(msg), &info);
		if (rcvid == -1) {
			perror("MsgReceive");
			continue;
		}

		switch (msg.type) {
			case HB_POWMAN_REGISTER:
				break;
			case HB_POWMAN_CONNECT:
				hb_powman_ser_connect(rcvid, info.pid, &msg);
				break;
			case HB_POWMAN_CHANGE_ALLOWED_MODES:
				hb_powman_ser_change_allowed_modes(rcvid, info.pid, &msg);
				break;
			case HB_POWMAN_GET_ALLOWED_MODES:
				hb_powman_ser_get_allowed_modes(rcvid, info.pid, &msg);
				break;
			case HB_POWMAN_SET_CUR_MODE:
				hb_powman_ser_set_cur_mode(rcvid, info.pid, &msg);
				break;
			case HB_POWMAN_REQUEST_ALLOWED_MODES_EVENT:
				hb_powman_ser_request_allowed_modes_event(rcvid, info.pid, &msg);
				break;
			case HB_POWMAN_UNREGISTER:
				hb_powman_ser_unregister(rcvid, info.pid, &msg);
				break;
			default:
				ConnectDetach(info.scoid);
				hb_powman_ser_remove(info.pid);
				HB_PM_PRINTF(HB_POWMAN_LOG_INFO, "message type %d from %d %s, rcvid:%d\n", msg.type, info.pid, msg.name, rcvid);
				MsgReply(rcvid, -1, NULL, 0);
				break;
		}
		memset(&msg, 0, sizeof(msg));
		memset(&info, 0, sizeof(info));
	}
}
