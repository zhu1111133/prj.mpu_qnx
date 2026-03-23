/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        drv_hsm_msg.h
 * @brief       header file template
 * @details     header file to reference
 * @todo
 * @author      yan.xiu@horizon.ai
 * @date        2022-11-15
 * @version     v1.0.0
 */

#ifndef _HSM_TRNG_INTERFACE_H_
#define _HSM_TRNG_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*
 * @brief   .
 * @details .
 *
 * @implements hsm_msg_km_desc_struct
 */
typedef struct {
    /** @brief   INPUT: The RNG class. default 0;PTG.2 (AIS 31/SP800-90C)*/
    uint8_t                 rngClass;
    uint8_t                 reserved[3];
    /** @brief   INPUT: Length on the random number in bytes. It should not be more than 2048
     *                  bytes, otherwise an error will be returned by HSE FW.
     */

    uint32_t                length_trng;
    /** @brief   OUTPUT: The address where the random number will be stored. */
    uint32_t                addr_trng;
} Hsm_TrngSrv;



#endif  // _HSM_TRNG_INTERFACE_H_
