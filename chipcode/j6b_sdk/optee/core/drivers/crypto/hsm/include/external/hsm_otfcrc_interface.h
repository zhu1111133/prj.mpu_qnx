#ifndef _HSM_OTFCRC_INTERFACE_H_
#define _HSM_OTFCRC_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*
 * @def HSM OTFCRC CMD
 * otfcrc ipc command
 */
#define HSM_OTFCRC_CMD_INIT			0 /**< hsm otfcrc init command */
#define HSM_OTFCRC_CMD_GETCRC		1 /**< hsm otfcrc get crc command */
#define HSM_OTFCRC_CMD_CHECKCRC		2  /**< hsm otfcrc check crc command mask */
#define HSM_OTFCRC_CMD_REPLY_MASK	0xff  /**< hsm otfcrc reply command mask */

/**
 * @struct hsmOtfcrcState_t
 * Define the descriptor of hsm otfcrc info.
 * @NO{S06E08C08}
 */
typedef struct {
	uint32_t InputReflect;
	uint32_t ResultReflect;
	uint32_t PolyMode;
	uint32_t IniVal;
	uint32_t XorOutVal;
	uint32_t Val;
} OtfcrcProc_t;

/**
 * @struct HsmOtfCrcSrv_t
 * Define the descriptor of hsm otfcrc ipc info.
 * @NO{S06E08C08}
 */
typedef struct {
	uint32_t Cmd; /**< otfcrc Cmd */
	OtfcrcProc_t OtfcrcProc;
} HsmOtfCrcSrv_t;


#endif  // _HSM_EFUSE_INTERFACE_H_