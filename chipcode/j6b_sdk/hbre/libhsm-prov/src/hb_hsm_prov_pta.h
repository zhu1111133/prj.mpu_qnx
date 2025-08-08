/**
 * @file hb_hsm_prov_pta.h
 *
 * @NO{S06E11C09}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef HB_HSM_PROV_PTA_H
#define HB_HSM_PROV_PTA_H

/**
 * @def HSM_FW_UPDATE_UUID
 * hsm firmware prov pta uuid
 */
#define HSM_PROV_UUID { 0xe43e800f, 0x5f0a, 0x4b7e, \
		{ 0x87, 0xb7, 0x25, 0x53, 0xdc, 0xe9, 0xc8, 0x33} }

/**
 * @def HSM_PROV_PTA_NAME
 * hsm firmware prov pta name
 */
#define HSM_PROV_PTA_NAME "hsm_prov.pta"

/**
 * @def HSM_PROV_CMD_PROV_KEY
 * hsm firmware prov key cmd
 */
#define HSM_PROV_CMD_PROV_KEY	0

/**
 * @def HSM_PROV_CMD_PROV_FW_FINISH
 * hsm firmware prov fw finish cmd
 */
#define HSM_PROV_CMD_PROV_FW_FINISH	1

/**
 * @def HSM_PROV_CMD_SET_MODE
 * hsm firmware prov set mode cmd
 */
#define HSM_PROV_CMD_SET_MODE	2

/*
 * @def HSM_PROV_CMD_DIS_FAKEMODE
 * fwupdate ipc command
 */
#define HSM_PROV_CMD_DIS_FAKEMODE 3 /**< disable fake efuse */


#endif
