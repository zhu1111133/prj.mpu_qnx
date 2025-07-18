/**
 * @file hsm_lifecycle_interface.h
 *
 * @NO{S06E08C08}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _HSM_LIFECYCLE_INTERFACE_H_
#define _HSM_LIFECYCLE_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*
 * @def HSM LIFECYCLE CMD
 * lifecycle ipc command
 */
#define HSM_LIFECYCLE_CMD_READ			(0U) /**< hsm lifecycle read command */
#define HSM_LIFECYCLE_CMD_WRITE			(1U) /**< hsm lifecycle write command */
#define HSM_LIFECYCLE_CMD_AUTH_WRITE	(2U) /**< hsm lifecycle write command */
#define HSM_LIFECYCLE_CMD_REPLY_MASK	(0xffU)  /**< hsm lifecycle reply command mask */
#define LIFECYCLE_NOUCE_SIZE		(32U)
#define LIFECYCLE_GMAC_SIZE			(16U)
#define LIFECYCLE_IV_SIZE			(12U)

/**
 * @struct HsmLifecycleState_t
 * Define the descriptor of hsm lifecycle info.
 * @NO{S06E08C08}
 */
typedef struct {
    uint32_t  State; /**< lifecycle state info */
	uint8_t   Nouce[LIFECYCLE_NOUCE_SIZE];
	uint8_t   Iv[LIFECYCLE_IV_SIZE];
	uint8_t   Gmac[LIFECYCLE_GMAC_SIZE];
} HsmLifecycleState_t;

/**
 * @struct HsmLifecycleSrv_t
 * Define the descriptor of hsm lifecycle ipc info.
 * @NO{S06E08C08}
 */
typedef struct {
	uint32_t Cmd; /**< lifecycle cmd */
	HsmLifecycleState_t HsmLifecycleState; /**< lifecycle state info */
} HsmLifecycleSrv_t;


#endif  // _HSM_EFUSE_INTERFACE_H_
