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
struct thread_entity {
	pthread_t thread_id;
	int index;
};

int pym_en = 0;
int cim_en = 0;
int camsys_en = 0;
int idu_en = 0;
int gdc_en = 1;

void* g_stl_handle = NULL;
struct workqueue_struct *system_wq;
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
void parse_options(int argc, char *argv[])
{
	int c;
	static const char short_options[] = "t:s:m:c:i:g:S:";

	while ((c = getopt(argc, argv, short_options)) != -1) {
		switch (c) {
			case 'm':
				pym_en = atoi(optarg);
				break;
			case 's':
				cim_en = atoi(optarg);
				break;
			case 'c':
				camsys_en = atoi(optarg);
				break;
			case 'i':
				idu_en = atoi(optarg);
				break;
			case 'g':
				gdc_en = atoi(optarg);
				break;
			case 'S':
				g_stl_handle = dlopen(optarg, RTLD_NOW);
				vio_info("dlopen and dlsym start, so_file = %s, g_stl_handle = %p\n", optarg, g_stl_handle);
				break;
			default:
				vio_err("Not valid para! %c\n", c);
				break;
		}
	}
}
typedef int32_t __init (*stl_init_t)(void);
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
void *stl_init_thread(void *arg){
	stl_init_t stl_init;

	stl_init = (stl_init_t)dlsym(g_stl_handle, arg);
	if(stl_init == NULL) {
		vio_err("stl_init NULL, func_name = %s\n", (char*)arg);
		return NULL;
	}
	if (stl_init() <0) {
		vio_err("%s faild\n", (char*)arg);
	}
	return NULL;
}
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
int main(int argc, char **argv)
{
	struct rlimit64 rlim;
	struct thread_entity cim[CIM_MAX_NUM], isp[ISP_MAX_NUM], pym[PYM_MAX_NUM], gdc[GDC_MAX_NUM];
	struct thread_entity mipihost, deserial, sensor, ynr[YNR_MAX_NUM], stitch[STITCH_MAX_NUM];
	struct thread_entity idu[IDU_MAX_NUM], mipidev[MIPIDEV_MAX_NUM], mipidsi[MIPIDEV_MAX_NUM], ide_wrapper, txdphy;
	int i = 0;
	int ret = 0;

	rlim.rlim_cur = 512;
	rlim.rlim_max = 512;
	setrlimit64(RLIMIT_CHANNELS_NP, &rlim);

	parse_options(argc, argv);
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
	if(!alloc_system_wq())
		return	-1;

	ret = j6_camsys_init();
	if (ret < 0) {
		vio_err("j6 camsys init err\n");
		return ret;
	}

	vpf_thread(0);

	for (i = 0; i< VIN_NODE_MAX_NUM; i++) {
		ret = hobot_vin_node_init(i);
		if(ret) {
			vio_err("vin node init error\n");
			return ret;
		}
	}

	ret = hobot_vin_vcon_module_init();
	if (ret < 0) {
		vio_err("vin_vcon probe err\n");
		return 0;
	}


	for (i = 0; i < CIM_MAX_NUM; i++) {
		cim[i].index = i;
		if (pthread_create(&cim[i].thread_id,
					NULL, cim_thread, &cim[i].index) != 0) {
			vio_err("Create cim thread error\n");
			return -1;
		}
	}

	for (i = 0; i < ISP_MAX_NUM; i++) {
		isp[i].index = i;
		if (pthread_create(&isp[i].thread_id,
					NULL, isp_thread, &isp[i].index) != 0) {
			vio_err("Create pym thread error\n");
			return -1;
		}
	}

	for (i = 0; i < PYM_MAX_NUM; i++) {
		pym[i].index = i;
		if (pthread_create(&pym[i].thread_id,
					NULL, pym_thread, &pym[i].index) != 0) {
			vio_err("Create pym thread error\n");
			return -1;
		}
	}

	for (i = 0; i < GDC_MAX_NUM; i++) {
		gdc[i].index = i;
		if (pthread_create(&gdc[i].thread_id,
					NULL, gdc_thread, &gdc[i].index) != 0) {
			vio_err("Create gdc thread error\n");
			return -1;
		}
	}

	for (i = 0; i < YNR_MAX_NUM; i++) {
		ynr[i].index = i;
		if (pthread_create(&ynr[i].thread_id,
					NULL, ynr_thread, &ynr[i].index) != 0) {
			vio_err("Create ynr thread error\n");
			return -1;
		}
	}

	ret = hobot_lpwm_init();
	if (ret < 0) {
		vio_err("Hobot lpwm_init fail\n");
		return -1;
	}
	pthread_create(&mipihost.thread_id, NULL, hobot_mipi_phy_thread, NULL);
	pthread_create(&sensor.thread_id, NULL, hobot_sensor_thread, NULL);
	pthread_create(&deserial.thread_id, NULL, hobot_deserial_thread, NULL);



	for (i = 0; i < STITCH_MAX_NUM; i++) {
		stitch[i].index = i;
		if (pthread_create(&stitch[i].thread_id,
					NULL, stitch_thread, &stitch[i].index) != 0) {
			vio_err("Create stitch thread error\n");
			return -1;
		}
	}

	pthread_create(&txdphy.thread_id, NULL, mipidphy_thread, NULL);
	pthread_create(&ide_wrapper.thread_id, NULL, ide_thread, NULL);

	for (i = 0; i < MIPIDEV_MAX_NUM; i++) {
		mipidev[i].index = i;
		if (pthread_create(&mipidev[i].thread_id,
					NULL, mipidev_thread, &mipidev[i].index) != 0) {
			vio_err("Create mipidev thread error\n");
			return -1;
		}
	}

	for (i = 0; i < MIPIDEV_MAX_NUM; i++) {
		mipidsi[i].index = i;
		if (pthread_create(&mipidsi[i].thread_id,
					NULL, mipidsi_thread, &mipidsi[i].index) != 0) {
			vio_err("Create mipidsi thread error\n");
			return -1;
		}
	}

	for (i = 0; i < IDU_MAX_NUM; i++) {
		idu[i].index = i;
		if (pthread_create(&idu[i].thread_id,
					NULL, idu_thread, &idu[i].index) != 0) {
			vio_err("Create idu thread error\n");
			return -1;
		}
	}

#ifdef CAMSYS_STL
	for (i = 0; i < STITCH_MAX_NUM; i++) {
		pthread_join(stitch[i].thread_id, NULL);
	}
	for (i = 0; i < PYM_MAX_NUM; i++) {
		pthread_join(pym[i].thread_id, NULL);
	}
	for (i = 0; i < GDC_MAX_NUM; i++) {
		pthread_join(gdc[i].thread_id, NULL);
	}
	for (i = 0; i < YNR_MAX_NUM; i++) {
		pthread_join(ynr[i].thread_id, NULL);
	}
	pthread_join(mipihost.thread_id, NULL);
	pthread_join(sensor.thread_id, NULL);
	pthread_join(deserial.thread_id, NULL);
	pthread_join(ide_wrapper.thread_id, NULL);
	pthread_join(txdphy.thread_id, NULL);
	for (i = 0; i < IDU_MAX_NUM; i++) {
		pthread_join(idu[i].thread_id, NULL);
	}
	for (i = 0; i < MIPIDEV_MAX_NUM; i++) {
		pthread_join(mipidev[i].thread_id, NULL);
	}

	struct thread_entity pym_stl, cim_stl, gdc_stl, ynr_stl, stitch_stl, vio_stl,idu_stl, mipi_csi_stl, mipi_dsi_stl, lpwm_stl, mipi_rx_stl;
	if (g_stl_handle != NULL) {
		if (pthread_create(&cim_stl.thread_id, NULL, stl_init_thread, "hobot_cim_stl_init") != 0) {
			printf("Create cim_stl error\n");
			return -1;
		}
		if (pthread_create(&pym_stl.thread_id, NULL, stl_init_thread, "hobot_pym_stl_init") != 0) {
			printf("Create pym_stl error\n");
			return -1;
		}
		if (pthread_create(&gdc_stl.thread_id, NULL, stl_init_thread, "hobot_gdc_stl_init") != 0) {
			printf("Create gdc_stl error\n");
			return -1;
		}
		if (pthread_create(&stitch_stl.thread_id, NULL, stl_init_thread, "hobot_stitch_stl_init") != 0) {
			printf("Create stitch_stl error\n");
			return -1;
		}
		if (pthread_create(&ynr_stl.thread_id, NULL, stl_init_thread, "hobot_ynr_stl_init") != 0) {
			printf("Create ynr_stl error\n");
			return -1;
		}
		if (pthread_create(&vio_stl.thread_id, NULL, stl_init_thread, "hobot_vio_stl_init") != 0) {
			printf("Create vio_stl error\n");
			return -1;
		}
		if (pthread_create(&idu_stl.thread_id, NULL, stl_init_thread, "hobot_idu_stl_drv_init") != 0) {
			printf("Create idu_stl thread error\n");
			return -1;
		}
		if (pthread_create(&mipi_csi_stl.thread_id, NULL, stl_init_thread, "hobot_mipi_csi_tx_stl_init") != 0) {
			printf("Create mipi_csi_stl thread error\n");
			return -1;
		}
		if (pthread_create(&mipi_dsi_stl.thread_id, NULL, stl_init_thread, "hobot_mipi_dsi_stl_init") != 0) {
			printf("Create mipi_dsi_stl thread error\n");
			return -1;
		}
		if (pthread_create(&lpwm_stl.thread_id, NULL, stl_init_thread, "hobot_lpwm_stl_init") != 0) {
			printf("Create lpwm_stl_init thread error\n");
			return -1;
		}
		if (pthread_create(&mipi_rx_stl.thread_id, NULL, stl_init_thread, "hobot_mipi_stl_module_init") != 0) {
			printf("Create mipi_rx_stl thread error\n");
			return -1;
		}
	}
#endif

	ret = hobot_mipi_csi_debug_init();
	if (ret < 0) {
		vio_err("mipi csi debug init fail\n");
		return -1;
	}

	while(1) {
		osal_msleep(1000);
	}
	return 0;
}
