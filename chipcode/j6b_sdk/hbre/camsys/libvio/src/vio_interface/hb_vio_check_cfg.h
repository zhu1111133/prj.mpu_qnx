//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef HB_VIO_CHECK_H
#define HB_VIO_CHECK_H

#include "cJSON.h"
#include "hb_vio_log.h"
#include "hb_vpm_buffer_mgr.h"
#include "hb_camera_data_info.h"
#include "hb_vin_data_info.h"
#include "isp.h"
#include "pym.h"
#include "hb_gdc_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vcs_common.h"

/**
 * @struct vpm_cfg_s
 * @brief Define the descriptor of vpm cfg.
 * @NO{S09E06C01U}
 */

typedef struct vpm_cfg_s {
	int32_t pipe_en;/**< pipeline enable flag */
	int32_t isp_en;/**< isp enable flag */
	isp_cfg_t isp_cfg;/**< isp config */
	int32_t pym_en;/**< pym enable flag */
	pym_cfg_t pym_cfg; /**< pym config struct */
	int32_t gdc_en;/**< gdc enable flag */
	gdc_cfg_t gdc_cfg;/**< gdc config struct */
} vpm_cfg_t;

/**
 * @struct vin_cfg_s
 * @brief Define the descriptor of vin cfg.
 * @NO{S09E06C01U}
 */

typedef struct vin_cfg_s {
	int32_t port_en;/**< port enable flag */
	//board_info_t board_cfg;/**< board config information struct */
	int32_t cim_en;/**< cim enable flag */
	//cim_cfg_t cim_cfg;/**< cim config struct */
	int32_t cim_dma_en;/**< cim dma enable flag */
	//cim_dma_cfg_t cim_dma_cfg;/**< cim dma config struct */
} vin_cfg_t;

#endif //HB_VIO_CHECK_H
