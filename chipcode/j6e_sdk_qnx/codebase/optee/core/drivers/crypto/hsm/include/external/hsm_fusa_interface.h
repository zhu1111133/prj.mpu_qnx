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

#ifndef _HSM_FUSA_INTERFACE_H_
#define _HSM_FUSA_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*
 * @brief:[HSM][FUSA]CMD 
 */
#define HSM_FUSA_CMD_REGISGER      (0x01)

#define HSM_FUSA_CMD_UNREGISTER    (0x02)

#define HSM_FUSA_CMD_SEND_EVNENT   (0x03)

#define HSM_FUSA_CMD_INJECT_EVNENT (0x04) 


/** @brief Read a monotonic counter service. */

typedef struct
{
	/* @breif eventAddr:struct diag_event envent; */
	uint32_t eventAddr;
} hsmDiagRegisterSrv_t;

typedef struct
{
	/* @breif eventAddr:struct diag_event envent; */
	uint32_t eventAddr;
} hsmDiagUnRegisterSrv_t;

typedef struct
{
	/* @breif eventAddr:struct diag_event envent; */
	uint32_t eventAddr;
} hsmDiagSendEventSrv_t;

typedef struct
{
	/* @breif eventAddr:; */
	uint32_t eventAddr;	
} hsmDiagInjectEventSrv_t;

/*
 * @brief   Intercore communication key manager message.
 * @details Intercore communication key manager message.
 *
 * @implements hsm_msg_km_desc_struct
 */
typedef struct {
	/* @brief HSM_FUSA_CMD_REGISGER */
	uint32_t cmd;
	union 
	{		
		hsmDiagRegisterSrv_t             regisgerReq;
		hsmDiagUnRegisterSrv_t           unRegisterReq;
		hsmDiagSendEventSrv_t            sendEventReq;
		hsmDiagInjectEventSrv_t          injectEventReq;
	} fusa_srv;
} hsmFusaSrv_t;


#endif  // _HSM_FUSA_INTERFACE_H_