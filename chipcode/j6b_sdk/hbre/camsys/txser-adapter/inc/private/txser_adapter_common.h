//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef TXSER_ADAPTER_COMMON_H
#define TXSER_ADAPTER_COMMON_H

#include "cam_runtime.h"
#include "txser_adapter_diag.h"
#include "vpf_cfg_parse.h"

#define TXSER_RESET_DELAY_DEFAULT	(20)

typedef struct txser_adapter_global_s{
        txser_info_t txs_info[CAM_CONFIG_TX_MAX];
        txser_config_t txs_cfg[CAM_CONFIG_TX_MAX];
        camera_module_lib_t txs_mod[CAM_CONFIG_TX_MAX];
        camera_global_config_t gcfg;
	txser_adapter_diag_mgr_t txs_adapter_diag_mgr;
}txser_adapter_global_t;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern txser_adapter_global_t *txser_adapter_global(void);
#define txs_adapter_global()    (txser_adapter_global())
#define txs_adapter_g_info(p)    (&((txs_adapter_global())->txs_info[p]))
#define txs_adapter_g_cfg(p)    (&((txs_adapter_global())->txs_cfg[p]))
#define txs_adapter_g_mod(p)    (&((txs_adapter_global())->txs_mod[p]))
#define txs_adapter_g_diag()    (&((txs_adapter_global())->txs_adapter_diag_mgr))
#define txs_adapter_g_gcfg()    (&((txs_adapter_global())->gcfg))

txser_adapter_global_t *txser_adapter_global(void);
int32_t txser_adapter_cfg_init(uint32_t port, const cJSON *board_node);
int32_t txser_adapter_init(uint32_t port);
int32_t txser_adapter_deinit(uint32_t port);

#endif
