/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: huipeng.xu
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef __XGMAC_STL_H_
#define __XGMAC_STL_H_

#include "diag_lib.h"


/* for test stl inject */
/* Memory Errors */
#define HOBOT_GMAC_ERR_ECC_TSO_1BIT			1U
/* Parity Errors in DPP */
#define HOBOT_GMAC_ERR_DPP_MTFC				2U
/* Parity Errors in FSM */
#define HOBOT_GMAC_PARITY_ERR_FSM_RX			3U
/* Timeout Errors in FSM */
#define HOBOT_GMAC_TIMEOUT_ERR_FSM_RX			4U
/* Timeout Errors in interface */
#define HOBOT_GMAC_TIMEOUT_ERR_FSM_APP			5U
/* Timeout Errors in interface */
#define HOBOT_ERR_CSR_PARITY					6U

/* for RD */
/* Parity Errors in FSM */
#define HOBOT_GMAC_PARITY_ERR_FSM_PTP			6U
#define HOBOT_GMAC_PARITY_ERR_FSM_APP			7U
#define HOBOT_GMAC_PARITY_ERR_FSM_CSR			8U
#define HOBOT_GMAC_PARITY_ERR_FSM_TX			9U
/* Timeout Errors in FSM */
#define HOBOT_GMAC_TIMEOUT_ERR_FSM_PTP			10U
#define HOBOT_GMAC_TIMEOUT_ERR_FSM_CSR			11U
#define HOBOT_GMAC_TIMEOUT_ERR_FSM_TX			12U
/* Parity Errors in DPP */
#define HOBOT_GMAC_ERR_DPP_RWC				13U
#define HOBOT_GMAC_ERR_DPP_MTBU				14U
#define HOBOT_GMAC_ERR_DPP_RX_INTERFACE			15U
#define HOBOT_GMAC_ERR_DPP_TX_FIFO_STATUS		16U
#define HOBOT_GMAC_ERR_DPP_TX_FIFO_DATA			17U
#define HOBOT_GMAC_ERR_DPP_DMA_DESC			18U
#define HOBOT_GMAC_ERR_DPP_DMA_TSO			19U
#define HOBOT_GMAC_ERR_ECC_EST_1BIT			20U
#define HOBOT_GMAC_ERR_ECC_EST_2BIT			21U
#define HOBOT_GMAC_ERR_ECC_TSO_2BIT			22U




#define GMAC_SAFETY_ENABLE		1
#define GMAC_SAFETY_DISABLED		0


#define GMAC0_CE_ERRCODE		103
#define GMAC0_UCE_ERRCODE		104
#define GMAC1_CE_ERRCODE		105
#define GMAC1_UCE_ERRCODE		106
#define GMAC2_CE_ERRCODE		125
#define GMAC2_UCE_ERRCODE		126
#define XGMAC0_CE_ERRCODE		129
#define XGMAC0_UCE_ERRCODE		130
#define XGMAC1_CE_ERRCODE		131
#define XGMAC1_UCE_ERRCODE		132
#define XGMAC2_CE_ERRCODE		133
#define XGMAC2_UCE_ERRCODE		134


/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl init
 *
 * @param[in] stl_info: the gmac stl func info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t xgmac_stl_init(struct user_stl_func *stl_info);

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl handler
 *
 * @param[in] stl_info: the gmac stl func info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t xgmac_stl_handle(struct user_stl_func *stl_info);

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl deinit
 *
 * @param[in] stl_info: the gmac stl func info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t xgmac_stl_deinit(struct user_stl_func *stl_info);

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl inject callback
 *
 * @param[in] stl_info: the gmac stl func info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t xgmac_stl_inject(struct user_stl_func *stl_info);

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl selfcheck callback
 *
 * @param[in] stl_info: the gmac stl func info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t xgmac_stl_selfcheck(struct user_stl_func *stl_info);

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl clear callback
 *
 * @param[in] stl_info: the gmac stl func info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t xgmac_stl_clear(struct user_stl_func *stl_info);

#endif
