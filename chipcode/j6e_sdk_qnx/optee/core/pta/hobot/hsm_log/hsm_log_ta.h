/**
 * @file hsm_log_ta.h
 *
 * @NO{S06E05C10}
 * @ASIL{B}
 */
#ifndef __HSM_LOG_TA_H__
#define __HSM_LOG_TA_H__
/* UUID of the secure storage trusted application */
#define PTA_HSMLOG_UUID \
	{ 0x92b87c34, 0x2f19, 0x45a8, \
		{ 0xa8, 0x7b, 0xbe, 0x04, 0x82, 0x5b, 0x48, 0x22 } }

#define HSM_HSM_LOG_PTA_NAME "hsm_log.pta"

/**
 * @def TA_SECSTOR_CMD_CREATE
 * out	params[0].memref buf to store hsm log
 */

#define TA_HSMLOG_READ				0x1

void hsm_log_suspend(void);
void hsm_log_resume(void);
#endif
