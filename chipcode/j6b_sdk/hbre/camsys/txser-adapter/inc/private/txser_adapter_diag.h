//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef TXSER_ADAPTER_DIAG_H
#define TXSER_ADAPTER_DIAG_H
#include <pthread.h>
#include "cam_diag.h"

typedef struct txser_diag_node_pool_s {
	diag_node_info_t dnode_array[TXS_SUBTYPE_MAX * CAM_CONFIG_TX_MAX + 10];
	uint32_t dnode_array_index;
	pthread_mutex_t lock;
} txser_diag_node_pool_t;

typedef struct txser_adapter_diag_mgr_s {
        struct cam_diag_mon mon_egpio[2];
        struct cam_report cam_diag_report;
        txser_diag_node_pool_t node_pool;
        volatile int32_t diag_run;
	volatile int32_t port_mask;
	pthread_mutex_t lock;
	int32_t diag_polling_ms;
	void *event_mapping;
	int32_t disable_link_timeout;
}txser_adapter_diag_mgr_t;

int32_t txs_adapter_diag_create(void);
int32_t txs_adapter_diag_init(void);
int32_t txs_adapter_diag_deinit(void);
int32_t txs_adapter_diag_destroy(void);

#endif