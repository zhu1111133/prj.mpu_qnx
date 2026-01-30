/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        smmu_v3.h
 * @brief       header file template
 * @details     header file to reference
 * @todo
 * @author      yan.xiu@horizon.ai
 * @date        2022-11-15
 * @version     v1.0.0
 */

#ifndef KEY_MANAGER_H_
#define KEY_MANAGER_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <kernel/mutex.h>
/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define HSM_KM_KEK_SIZE 16
#define HSM_KM_KEK_IV_SIZE 16

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
struct hsm_km_kek {
	bool is_init;
	uint8_t key[HSM_KM_KEK_SIZE];
	uint8_t iv[HSM_KM_KEK_IV_SIZE];
};

/* km session */
struct hsm_km_ctx {
	struct hsm_km_kek kek;
	//struct hobot_km_ctx_head key_ctxes;
	struct mutex key_mutex;
};

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

int32_t hsm_km_permit_check(uint32_t key_id);
#if 0
int32_t hsm_km_init(void);

int32_t hsm_km_deinit(void);
#endif

int32_t hsm_km_handler(void *pdata);


/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/

#endif  // KEY_MANAGER_H_
