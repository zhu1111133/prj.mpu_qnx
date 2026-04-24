/**
 * @file: camsys.c
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2024 by horizon, All Rights Reserved.
 */

/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <sys/resource.h>
#include "vio_config.h"
#include "camsys.h"
#include "osal_log_ctx.h"
#include <dlfcn.h>
#include "hb_ide_wrapper_drv.h"
#include "hb_powman.h"
#include "global_time.h"
#include "ptp_clock.h"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void* g_stl_handle = NULL;
struct workqueue_struct *system_wq;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define LINE_MAX_LEN 256u
static int8_t *trim(int8_t *str)
{
	size_t len;
	size_t i;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	while (isspace((uint8_t)*str)) {
		str++;
	}
	if (*str == (int8_t)'\0') {
		return str;
	}
	len = strlen((const char *)str);
	i = len;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	while ((i > 0U) && isspace((unsigned char)str[i - 1U])) {
		i--;
	}
	str[i] = (int8_t)'\0';
	return str;
}

static int32_t parse_config(const int8_t *filename, int32_t *sen_num)
{
	int8_t *key, *val, *p, *eq;
	int8_t line[LINE_MAX_LEN];
	int32_t len;
	FILE *fp;
	fp = fopen(filename, "r");
	if (fp == NULL) {
		vio_warn("unable to open %s file\n", filename);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	while (fgets(line, sizeof(line), fp) != NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
		len = strcspn(line, "\r\n");
		line[(uint32_t)len] = '\0';
		p = trim(line);
		if ((*p == (int8_t)'\0') || (*p == (int8_t)'#')) {
			continue;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
		eq = strchr(p, '=');
		if (eq == NULL) {
			continue;
		}
		*eq = (int8_t)'\0';
		key = trim(p);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		val = trim(eq + 1);
		if (strcmp(key, "sensor_num") == 0) {
			//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
			*sen_num = atoi(val);
		}
	}
	(void)fclose(fp);
	return 0;
}
#endif

static void camsys_setlimit(void)
{
	struct rlimit64 rlim64;

	rlim64.rlim_cur = 2048;
	rlim64.rlim_max = 2048;
	setrlimit64(RLIMIT_NOFILE, &rlim64);
	memset(&rlim64, 0, sizeof(struct rlimit64));
	getrlimit64(RLIMIT_NOFILE, &rlim64);
	vio_info("set number of files that can be open at once to %ld:%ld.\n", rlim64.rlim_cur, rlim64.rlim_max);

	rlim64.rlim_cur = 512;
	rlim64.rlim_max = 512;
	setrlimit64(RLIMIT_CHANNELS_NP, &rlim64);
	memset(&rlim64, 0, sizeof(struct rlimit64));
	getrlimit64(RLIMIT_CHANNELS_NP, &rlim64);
	vio_info("set number of channel that can be use at once to %ld:%ld.\n", rlim64.rlim_cur, rlim64.rlim_max);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief: Parse the input options of driver process;
 * @param[in] argc: the num of options;
 * @param[in] *argv: point to the input options string;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void parse_options(int argc, char *argv[])
{
	int c;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	uint32_t sen_num = 0;
#endif
	static const char short_options[] = "t:s:m:c:i:g:S:";

	while ((c = getopt(argc, argv, short_options)) != -1) {
		switch ((char)c) {
			case 'S':
				g_stl_handle = dlopen(optarg, RTLD_NOW);
				vio_info("dlopen and dlsym start, so_file = %s, g_stl_handle = %pK\n", optarg, g_stl_handle);
				break;
			case 'c':
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
				if (parse_config(optarg, &sen_num) == 0) {
					sensor_dev_set_defualt_num(sen_num);
				}
#endif
				break;
			default:
				vio_err("Not valid para! %c\n", c);
				break;
		}
	}
}
typedef int32_t __init (*stl_init_t)(void);
typedef void __exit (*stl_exit_t)(void);
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief: stl init common thread;
 * @param[in] argc: the name of init function;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void *stl_init_func(void *arg){
	stl_init_t stl_init;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl_init = (stl_init_t)dlsym(g_stl_handle, arg);
	if(stl_init == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		vio_err("stl_init NULL, func_name = %s\n", (char*)arg);
		return NULL;
	}
	if (stl_init() <0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		vio_err("%s faild\n", (char*)arg);
	}
	return NULL;
}

static inline void qnx_vio_stl_exit(char* symbol_name)
{
	stl_exit_t stl_exit;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl_exit = (stl_exit_t)dlsym(g_stl_handle, symbol_name);
	if(stl_exit == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		vio_err("stl_exit NULL, func_name = %s\n", symbol_name);
		return;
	}
	stl_exit();
}

static inline void qnx_vio_module_remove(struct camsys_thread_entity* entity)
{
	u32 i;
	if (entity->hw_nums != 0u && entity->stl_exit_symbol != NULL)
		qnx_vio_stl_exit(entity->stl_exit_symbol);

	if (entity->func_driver_exit != NULL)
		entity->func_driver_exit();
	for (i = 0; i < entity->hw_nums; i++) {
		if (entity->func_driver_remove != NULL && entity->pdev[i] != NULL)
			entity->func_driver_remove(entity->pdev[i]);
	}
}


//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct camsys_thread_entity cim, isp, pym, gdc, mipidebug, vinnode;
static struct camsys_thread_entity lpwm, mipihost, deserial, sensor, ynr, stitch;
static struct camsys_thread_entity* thd_entitys[CAMSYS_MAX_ENTITYS_MUN] = {0};
static struct hb_powman *powman;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct camsys_thread_entity idu, mipidev, ide_wrapper_th, txdphy;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static struct camsys_thread_entity mipidsi;
#endif
static int32_t qnx_vio_register_thread_entity(struct camsys_thread_entity* entity)
{
	u32 i;
	for(i = 0; i < CAMSYS_MAX_ENTITYS_MUN; i++) {
		if (thd_entitys[i] == NULL) {
			thd_entitys[i] = entity;
			break;
		}
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *common_probe_func(void *arg)
{
	u32 i;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct camsys_thread_entity* entity = (struct camsys_thread_entity *)arg;
	if (entity->func_driver_init != NULL)
		entity->func_driver_init();

	if (entity->func_driver_probe != NULL) {
		for (i = 0; i < entity->hw_nums; i++) {
			entity->index = i;
			entity->func_driver_probe(arg);
		}
	}

	if (entity->hw_nums != 0u && g_stl_handle != NULL && entity->stl_init_symbol != NULL) {
		stl_init_func(entity->stl_init_symbol);
	}
	return NULL;
}

static void common_remove_func(int signum)
{
	// remove stitch
	qnx_vio_module_remove(&stitch);

	// remove GDC
	qnx_vio_module_remove(&gdc);

	// remove YNR
	qnx_vio_module_remove(&ynr);

	// remove PYM
	qnx_vio_module_remove(&pym);

	// remove ISP
	qnx_vio_module_remove(&isp);

	//remove cim
	qnx_vio_module_remove(&cim);

	//remove mipi tx
	qnx_vio_module_remove(&mipidev);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//remove mipi dsi
	qnx_vio_module_remove(&mipidsi);
#endif
	//remove idu
	qnx_vio_module_remove(&idu);

	//remove lpwm
	qnx_vio_module_remove(&lpwm);

	//remove mipi host debug
	hobot_mipi_csi_debug_exit();

	//remove mipihost
	qnx_vio_module_remove(&mipihost);

	//remove sensor
	qnx_vio_module_remove(&sensor);

	//remove deserial
	qnx_vio_module_remove(&deserial);

	//remove vin node
	qnx_vio_module_remove(&vinnode);

	j6_camsys_exit();
	hb_powman_unregister(powman);
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	(void)signal(signum, SIG_DFL);
	(void)raise(signum);
}

static int32_t qnx_vio_module_suspend(struct camsys_thread_entity* entity)
{
	uint32_t i, j = 0;
	int32_t ret;

	if (entity == NULL)
		return 0;
	for (i = 0; i < entity->hw_nums; i++) {
		if (entity->func_driver_suspend != NULL && entity->pdev[i] != NULL) {
			ret = entity->func_driver_suspend(&entity->pdev[i]->dev);
			if (ret != 0) {
				for(j = 0; j < i; j++) {
					if (entity->func_driver_resume != NULL && entity->pdev[j] != NULL) {
						entity->func_driver_resume(&entity->pdev[j]->dev);
					}
				}
				vio_warn("camsys_suspend:  %s, ret = %d \n", thd_entitys[i]->pdev[i]->dev.name, ret);
				return ret;
			}
		}
	}
	return 0;
}


static int32_t qnx_vio_module_resume(struct camsys_thread_entity* entity)
{
	uint32_t i;
	int32_t ret;

	if (entity == NULL)
		return 0;
	for (i = 0; i < entity->hw_nums; i++) {
		if (entity->func_driver_resume != NULL && entity->pdev[i] != NULL) {
			ret = entity->func_driver_resume(&entity->pdev[i]->dev);
			if (ret != 0) {
				vio_warn("camsys_resume:  %s, ret = %d \n", thd_entitys[i]->pdev[i]->dev.name, ret);
			}
		}
	}
	return 0;
}

static int32_t camsys_suspend(struct device *dev)
{
	int32_t ret = 0;
	uint32_t i = 0, j = 0;
	vio_info("suspend for %s %d\n", dev->name, getpid());

	for(i = 0; i < CAMSYS_MAX_ENTITYS_MUN; i++) {
		ret = qnx_vio_module_suspend(thd_entitys[i]);
		if (ret != 0) {
			for(j = 0; j < i; j++)
				qnx_vio_module_resume(thd_entitys[j]);
			return ret;
		}
	}

    return 0;
}

static int32_t camsys_resume(struct device *dev)
{
	uint32_t i = 0;
	vio_info("resume for %s %d\n", dev->name, getpid());

	for(i = 0; i < CAMSYS_MAX_ENTITYS_MUN; i++) {
		qnx_vio_module_resume(thd_entitys[i]);
	}

    return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct hb_powman_pm_ops camsys_pm_ops = {
   .suspend = camsys_suspend,
   .resume = camsys_resume,
};


/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief: the main thread of driver process;
 * @param[in] argc: the num of options;
 * @param[in] *argv: point to the input options string;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
int main(int argc, char **argv)
{
	int ret = 0;
	camsys_setlimit();
	parse_options(argc, argv);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1);
	if(!alloc_system_wq())
		return	-1;

	(void)hobot_global_time_init();
	ret = hobot_eth_phc_time_init();
	if (ret) {
        vio_err("Failed to init ptp time\n");
	}

	vpf_thread(NULL);

	ret = j6_camsys_init();
	if (ret < 0) {
		vio_err("j6 camsys init err\n");
		return ret;
	}

	memset(&vinnode, 0, sizeof(struct camsys_thread_entity));
	vinnode.hw_nums = VIN_NODE_MAX_NUM;
	vinnode.func_driver_probe = hobot_vin_node_thread;
	if (pthread_create(&vinnode.thread_id,
				NULL, common_probe_func, &vinnode) != 0) {
		vio_err("Create vin node thread error\n");
		return -1;
	}
	pthread_join(vinnode.thread_id, NULL);

	ret = hobot_vin_vcon_module_init();
	if (ret < 0) {
		vio_err("vin_vcon probe err\n");
		return -1;
	}

	memset(&cim, 0, sizeof(struct camsys_thread_entity));
	cim.hw_nums = CIM_MAX_NUM;
	cim.stl_init_symbol = "hobot_cim_stl_init";
	cim.stl_exit_symbol = "hobot_cim_stl_exit";
	qnx_vio_register_thread_entity(&cim);
	cim.func_driver_probe = cim_thread;
	if (pthread_create(&cim.thread_id,
				NULL, common_probe_func, &cim) != 0) {
		vio_err("Create cim thread error\n");
		return -1;
	}

	memset(&isp, 0, sizeof(struct camsys_thread_entity));
	isp.hw_nums = ISP_MAX_NUM;
	qnx_vio_register_thread_entity(&isp);
	isp.func_driver_probe = isp_thread;
	if (pthread_create(&isp.thread_id,
				NULL, common_probe_func, &isp) != 0) {
		vio_err("Create pym thread error\n");
		return -1;
	}

	memset(&pym, 0, sizeof(struct camsys_thread_entity));
	pym.hw_nums = PYM_MAX_NUM;
	pym.stl_init_symbol = "hobot_pym_stl_init";
	pym.stl_exit_symbol = "hobot_pym_stl_exit";
	qnx_vio_register_thread_entity(&pym);
	pym.func_driver_probe = pym_thread;
	if (pthread_create(&pym.thread_id,
				NULL, common_probe_func, &pym) != 0) {
		vio_err("Create pym thread error\n");
		return -1;
	}

	memset(&gdc, 0, sizeof(struct camsys_thread_entity));
	gdc.hw_nums = GDC_MAX_NUM;
	gdc.stl_init_symbol = "hobot_gdc_stl_init";
	gdc.stl_exit_symbol = "hobot_gdc_stl_exit";
	gdc.func_driver_probe = gdc_thread;
	qnx_vio_register_thread_entity(&gdc);
	if (pthread_create(&gdc.thread_id,
				NULL, common_probe_func, &gdc) != 0) {
		vio_err("Create gdc thread error\n");
		return -1;
	}

	memset(&ynr, 0, sizeof(struct camsys_thread_entity));
	ynr.hw_nums = YNR_MAX_NUM;
	ynr.stl_init_symbol = "hobot_ynr_stl_init";
	ynr.stl_exit_symbol = "hobot_ynr_stl_exit";
	ynr.func_driver_probe = ynr_thread;
	qnx_vio_register_thread_entity(&ynr);
	if (pthread_create(&ynr.thread_id,
				NULL, common_probe_func, &ynr) != 0) {
		vio_err("Create ynr thread error\n");
		return -1;
	}

	memset(&stitch, 0, sizeof(struct camsys_thread_entity));
	stitch.hw_nums = STITCH_MAX_NUM;
	stitch.stl_init_symbol = "hobot_stitch_stl_init";
	stitch.stl_exit_symbol = "hobot_stitch_stl_exit";
	stitch.func_driver_probe = stitch_thread;
	qnx_vio_register_thread_entity(&stitch);
	if (pthread_create(&stitch.thread_id,
				NULL, common_probe_func, &stitch) != 0) {
		vio_err("Create stitch thread error\n");
		return -1;
	}

	memset(&lpwm, 0, sizeof(struct camsys_thread_entity));
	lpwm.hw_nums = LPWM_MAX_NUM;
	lpwm.stl_init_symbol = "hobot_lpwm_stl_init";
	lpwm.stl_exit_symbol = "hobot_lpwm_stl_exit";
	lpwm.func_driver_init = hobot_lpwm_init;
	lpwm.func_driver_exit = hobot_lpwm_exit;
	if (pthread_create(&lpwm.thread_id,
				NULL, common_probe_func, &lpwm) != 0) {
		vio_err("Create lpwm thread error\n");
		return -1;
	}

	memset(&mipihost, 0, sizeof(struct camsys_thread_entity));
	mipihost.hw_nums = 1;
	mipihost.stl_init_symbol = "hobot_mipi_stl_module_init";
	mipihost.stl_exit_symbol = "hobot_mipi_stl_module_exit";
	mipihost.func_driver_probe = hobot_mipi_phy_thread;
	if (pthread_create(&mipihost.thread_id,
				NULL, common_probe_func, &mipihost) != 0) {
		vio_err("Create mipi thread error\n");
		return -1;
	}

	memset(&sensor, 0, sizeof(struct camsys_thread_entity));
	sensor.func_driver_init = hobot_sensor_init;
	sensor.func_driver_exit = hobot_sensor_exit;
	if (pthread_create(&sensor.thread_id,
				NULL, common_probe_func, &sensor) != 0) {
		vio_err("Create sensor thread error\n");
		return -1;
	}

	memset(&deserial, 0, sizeof(struct camsys_thread_entity));
	deserial.func_driver_init = hobot_deserial_init;
	deserial.func_driver_exit = hobot_deserial_exit;
	if (pthread_create(&deserial.thread_id,
				NULL, common_probe_func, &deserial) != 0) {
		vio_err("Create deserial thread error\n");
		return -1;
	}

	pthread_create(&txdphy.thread_id, NULL, mipidphy_thread, NULL);
	pthread_create(&ide_wrapper_th.thread_id, NULL, ide_thread, NULL);
	pthread_join(ide_wrapper_th.thread_id, NULL);
	pthread_join(txdphy.thread_id, NULL);

	memset(&mipidev, 0, sizeof(struct camsys_thread_entity));
	mipidev.hw_nums = MIPIDEV_MAX_NUM;
	mipidev.stl_init_symbol = "hobot_mipi_csi_tx_stl_init";
	mipidev.stl_exit_symbol = "hobot_mipi_csi_tx_stl_exit";
	mipidev.func_driver_probe = mipidev_thread;
	if (pthread_create(&mipidev.thread_id,
				NULL, common_probe_func, &mipidev) != 0) {
		vio_err("Create mipidev thread error\n");
		return -1;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	memset(&mipidsi, 0, sizeof(struct camsys_thread_entity));
	mipidsi.hw_nums = MIPIDEV_MAX_NUM;
	mipidsi.stl_init_symbol = "hobot_mipi_dsi_stl_init";
	mipidsi.stl_exit_symbol = "hobot_mipi_dsi_stl_exit";
	mipidsi.func_driver_probe = mipidsi_thread;
	if (pthread_create(&mipidsi.thread_id,
				NULL, common_probe_func, &mipidsi) != 0) {
		vio_err("Create mipidsi thread error\n");
		return -1;
	}
#endif
	memset(&idu, 0, sizeof(struct camsys_thread_entity));
	idu.hw_nums = IDU_MAX_NUM;
	idu.stl_init_symbol = "hobot_idu_stl_drv_init";
	idu.stl_exit_symbol = "hobot_idu_stl_drv_exit";
	idu.func_driver_probe = idu_thread;
	qnx_vio_register_thread_entity(&idu);
	if (pthread_create(&idu.thread_id,
				NULL, common_probe_func, &idu) != 0) {
		vio_err("Create idu thread error\n");
		return -1;
	}

	pthread_join(cim.thread_id, NULL);
	pthread_join(isp.thread_id, NULL);
	pthread_join(stitch.thread_id, NULL);
	pthread_join(pym.thread_id, NULL);
	pthread_join(gdc.thread_id, NULL);
	pthread_join(ynr.thread_id, NULL);
	pthread_join(mipihost.thread_id, NULL);
	pthread_join(sensor.thread_id, NULL);
	pthread_join(deserial.thread_id, NULL);
	pthread_join(idu.thread_id, NULL);
	pthread_join(mipidev.thread_id, NULL);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	pthread_join(mipidsi.thread_id, NULL);
#endif
	if (g_stl_handle != NULL) {
		stl_init_func("hobot_vio_stl_init");
	}

	memset(&mipidebug, 0, sizeof(struct camsys_thread_entity));
	mipidebug.func_driver_init = hobot_mipi_csi_debug_init;
	mipidebug.func_driver_exit = hobot_mipi_csi_debug_exit;
	if (pthread_create(&mipidebug.thread_id,
				NULL, common_probe_func, &mipidebug) != 0) {
		vio_err("Create mipidebug thread error\n");
		return -1;
	}
	pthread_join(mipidebug.thread_id, NULL);
	struct device *dev;
	struct sigaction sa;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	dev = (struct device *)osal_malloc(sizeof(struct device));
	if (dev == NULL) {
		vio_err("malloc device failed\n");
		return -ENOMEM;
	}
	powman = hb_powman_register(dev, "camsys", (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 100, &camsys_pm_ops);
	if (powman == NULL)
		vio_err("hb_powman_register fail\n");
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = common_remove_func;
	sa.sa_flags = 0;
	if(sigaction(SIGTERM, &sa, NULL) < 0) {
		perror("sigaction SIGTERM failed");
		osal_free(dev);
		return -1;
	}
	while(1) {
		osal_msleep(1000);
	}
	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
