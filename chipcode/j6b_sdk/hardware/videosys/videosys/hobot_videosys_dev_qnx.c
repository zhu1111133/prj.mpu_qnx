/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_videosys_dev: " fmt

#include "osal.h"
#include "linux_compat/types.h"
#include "linux_compat/io.h"
#include <sys/resource.h>
#include "ion_client.h"
#include "videosys_hw_common_api.h"
#include "hobot_videosys_dev.h"

#define VIDEOSYS_MAX_ULIMIT_FD		10000

#define MODULE_NAME "video subsys"
#define VIDOESYS_PD_DELAY_TIME 500
#define VIDEOSYS_RST_NAME_MAX  16
/**
 * Purpose: point to videosys device struct, for extern interface
 * Range: hobot_videosys_dev.c
 * Attention: NA
 */
extern struct videosys_dev *g_videosys_dev;

#define CLIENT_SEMA_TIMEOUT	(1000)
#define CLIENT_EXIT_TIMEOUT	(1000)
struct videosys_client {
	uint32_t module_id;
	int32_t tgid;
	osal_list_head_t node;
};

int32_t videosys_complete_module_exit(uint32_t modules)
{
	int32_t ret = 0;

	if ((g_videosys_dev == NULL) ||
		(modules >= VIDEOSYS_MODULE_MAX)) {
		(void)osal_pr_err("%s:%d: Invalid param: module(%d)\n", __func__, __LINE__, modules);
		return -EINVAL;
	}

	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	// Not need to wake up the client_exit_wait_q
	if (g_videosys_dev->state < (uint32_t)VIDEOSYS_STATE_PRE_EXIT) {
		osal_sema_up(&g_videosys_dev->client_sem);
		return 0;
	}
	osal_wake_up(&g_videosys_dev->client_exit_wait_q[modules]);

	osal_sema_up(&g_videosys_dev->client_sem);
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS]
static int32_t videosys_wait_all_client_exit(void)
{
	int32_t ret;
	uint32_t i = 0U;
	if (g_videosys_dev == NULL) {
		(void)osal_pr_err("%s:%d: g_videosys_dev is NULL!\n", __func__, __LINE__);
		return -EFAULT;
	}

	for (i = 0U; i < VIDEOSYS_MODULE_MAX; i++) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret = (int32_t)osal_wait_event_interruptible_timeout /* PRQA S ALL */
				(g_videosys_dev->client_exit_wait_q[i], 
				(g_videosys_dev->client_count[i] == 0U), CLIENT_EXIT_TIMEOUT);
		if (ret <= 0) {
			g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_BUSY;
			osal_pr_info("%s: ret = %d, remain client_count[%d] = %d.\n",
					__func__, ret, i, g_videosys_dev->client_count[i]);
			return -EBUSY;
		}
	}

	(void)osal_pr_info("%s: done.\n", __func__);
	return 0;
}

void videosys_prepare_for_clients(struct videosys_dev *videosys)
{
	uint32_t i;
	osal_sema_init(&videosys->client_sem, 1);
	osal_list_head_init(&videosys->client_list);
	for (i = 0U; i < VIDEOSYS_MODULE_MAX; i++) {
		videosys->client_count[i] = 0U;
		osal_waitqueue_init(&videosys->client_exit_wait_q[i]);
	}
	videosys->total_client_count = 0U;
	videosys->state = (uint32_t)VIDEOSYS_STATE_READY;
}

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t videosys_register_client(uint32_t modules, int32_t tgid)
{
	int32_t ret = 0;

	if ((g_videosys_dev == NULL) ||
		(modules >= VIDEOSYS_MODULE_MAX)) {
		(void)osal_pr_err("%s:%d: Invalid param: module(%d)\n", __func__, __LINE__, modules);
		return -EINVAL;
	}
	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	if (g_videosys_dev->state >= (uint32_t)VIDEOSYS_STATE_PRE_EXIT) {
		osal_sema_up(&g_videosys_dev->client_sem);
		(void)osal_pr_err("%s:%d: Should not register new client, videosys state(%d).\n",
				__func__, __LINE__, g_videosys_dev->state);
		return -EFAULT;
	}
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct videosys_client *client = (struct videosys_client *)osal_kzalloc(sizeof(*client), 0);
	if (client == NULL) {
		osal_sema_up(&g_videosys_dev->client_sem);
		(void)osal_pr_err("%s:%d: Fail to create client.\n", __func__, __LINE__);
		return -ENOMEM;
	}

	client->module_id = modules;
	client->tgid = tgid;
	(void)osal_list_add(&client->node, &g_videosys_dev->client_list);
	g_videosys_dev->client_count[modules]++;
	g_videosys_dev->total_client_count++;
	g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_BUSY;

	osal_sema_up(&g_videosys_dev->client_sem);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t videosys_unregister_client(uint32_t modules, int32_t tgid)
{
	int32_t ret = 0;
	struct videosys_client *temp, *next;

	if ((g_videosys_dev == NULL) ||
		(modules >= VIDEOSYS_MODULE_MAX)) {
		(void)osal_pr_err("%s:%d: Invalid param: module(%d)\n", __func__, __LINE__, modules);
		return -EINVAL;
	}

	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(temp, next, &g_videosys_dev->client_list, /* PRQA S 3673,0497,2810,1020,3432,0306,1021,3418 */
		node) {
		if ((temp->module_id == modules) && (temp->tgid == tgid)) {
			osal_list_del(&temp->node);
			osal_kfree(temp);
			g_videosys_dev->client_count[modules]--;
			g_videosys_dev->total_client_count--;

			if ((g_videosys_dev->state == (uint32_t)VIDEOSYS_STATE_PRE_EXIT) &&
				(g_videosys_dev->client_count[modules] == 0U)) {
				osal_wake_up(&g_videosys_dev->client_exit_wait_q[modules]);
				(void)osal_pr_info("%s:%d: wake_up modules(%d).\n", __func__, __LINE__, modules);
			}
			break;
		}
	}
	if (g_videosys_dev->total_client_count == 0U) {
		g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_READY;
	}

	osal_sema_up(&g_videosys_dev->client_sem);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static int32_t videosys_force_remove_client(void)
{
	int32_t ret = 0;
	struct videosys_client *temp, *next;

	if (g_videosys_dev == NULL) {
		(void)osal_pr_err("%s:%d: g_videosys_dev is NULL!\n", __func__, __LINE__);
		return -EFAULT;
	}

	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	// Not need to kill client process
	if (g_videosys_dev->state == (uint32_t)VIDEOSYS_STATE_READY) {
		g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_PRE_EXIT;
		osal_sema_up(&g_videosys_dev->client_sem);
		return 0;
	}
	// Mask the state to refuse new client process
	g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_PRE_EXIT;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(temp, next, &g_videosys_dev->client_list, /* PRQA S 3673,0497,2810,1020,3432,0306,1021,3418 */
		node) {
		(void)osal_pr_info("%s:%d: Kill process(tgid=%d).\n", __func__, __LINE__, temp->tgid);
		kill(temp->tgid, SIGTERM);
		osal_msleep(10);
		kill(temp->tgid, SIGKILL);
	}

	osal_sema_up(&g_videosys_dev->client_sem);

	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
struct ion_device *hb_ion_dev;

enum {
	VIDEOSYS_SUBMODULE_VPU,
	VIDEOSYS_SUBMODULE_JPU,
	VIDEOSYS_SUBMODULE_MAX
};
static struct platform_device *videosys_resource_pdev[VIDEOSYS_SUBMODULE_MAX];

extern int32_t vpu_probe(struct platform_device *pdev);
extern int32_t jpu_probe(struct platform_device *pdev);
extern int32_t videosys_probe(struct platform_device *pdev);
extern int32_t vpu_remove(struct platform_device *pdev);
extern int32_t jpu_remove(struct platform_device *pdev);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void videosys_setting_ulimit(int32_t val)
{
	struct rlimit old, new;
	pid_t hb_pid = getpid();
	prlimit(hb_pid, RLIMIT_NOFILE, NULL, &old);
	(void)osal_pr_info("(%d) old ulimit -n:%ld\n", hb_pid, old.rlim_cur);
	new.rlim_cur = new.rlim_max = (rlim_t)val;
	prlimit(hb_pid, RLIMIT_NOFILE, &new, NULL);
	prlimit(hb_pid, RLIMIT_NOFILE, NULL, &old);
	(void)osal_pr_info("(%d) new ulimit -n:%ld\n", hb_pid, old.rlim_cur);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t hobot_videosys_module_init(void)
{
	int32_t ret = 0;
	struct platform_device *pdev;
	(void)osal_pr_info("%s start.\n", __func__);

	videosys_setting_ulimit(VIDEOSYS_MAX_ULIMIT_FD);

	// probe videosys and reset hw.
	pdev = qnx_drv_register_device("videosys", "hobot,j5-video-subsys", videosys_probe);
	if (pdev == NULL) {
		(void)osal_pr_err("%s: platform_driver_register failed\n", __func__);
		return -1;
	}

	// probe submodule and manage submodule resource.
	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev == NULL) {
		osal_pr_err("%s: hb_ion_dev is null.\n", __func__);
		return -1;
	}

	return ret;
}

extern bool videosys_runing;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void cleanup_submodule_handler(int sig)
{
	int32_t ret;
	if (sig != SIGTERM) {
		return ;
	}

	// Signal kill to all client process firstly.
	videosys_force_remove_client();

	// Make sure that all client process exit finish.
	ret = videosys_wait_all_client_exit();
	if (ret < 0) {
		(void)osal_pr_info("%s: Some client processes have not exited, skip cleanup.\n", __func__);
		return ;
	}

	// Then cleanup the driver resource.
	if (videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU] != NULL) {
		(void)osal_pr_info("%s: remove VIDEOSYS_SUBMODULE_VPU.\n", __func__);
		vpu_remove(videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU]);
		qnx_drv_release_device(videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU]);
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU] = NULL;
	}

	if (videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU] != NULL) {
		(void)osal_pr_info("%s: remove VIDEOSYS_SUBMODULE_JPU.\n", __func__);
		jpu_remove(videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU]);
		qnx_drv_release_device(videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU]);
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU] = NULL;
	}

	if (hb_ion_dev != NULL) {
		osal_free(hb_ion_dev);
		hb_ion_dev = NULL;
	}

	videosys_runing = false;
}

static void *jpu_probe_thread(void *arg)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("jpu", NULL, jpu_probe);
	if (pdev != NULL) {
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU] = pdev;
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	}
	return NULL;
}

static void *vpu_probe_thread(void *arg)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("vpu", NULL, vpu_probe);
	if (pdev != NULL) {
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU] = pdev;
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	}
	return NULL;
}

int32_t hobot_videosys_register_submodule(void)
{
	int32_t ret;
	pthread_t vpu_tid;

	// 1. execute submodule probe
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	pthread_t jpu_tid;
	ret = pthread_create(&jpu_tid, NULL, (void*(*)(void*))jpu_probe_thread, NULL);
	if (ret != 0) {
		osal_pr_err("Can not probe jpu.\n");
		return -1;
	}
#endif
	ret = pthread_create(&vpu_tid, NULL, (void*(*)(void*))vpu_probe_thread, NULL);
	if (ret != 0) {
		osal_pr_err("Can not probe vpu.\n");
		return -1;
	}
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	pthread_join(jpu_tid, NULL);
#endif
	pthread_join(vpu_tid, NULL);

	// 2. register submodule cleanup
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = cleanup_submodule_handler;
	sa.sa_flags = 0;
	if (sigaction(SIGTERM, &sa, NULL) < 0) {
        perror("sigaction SIGTERM failed");
        return -1;
    }
	return 0;
}
