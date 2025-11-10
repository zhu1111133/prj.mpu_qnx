/**
 * @file hsm_log_ta.h
 *
 * @NO{S06E05C10}
 * @ASIL{B}
 */
#ifndef __OPTEE_LOG_TA_H__
#define __OPTEE_LOG_TA_H__
/* UUID of the secure storage trusted application */
#define PTA_OPTEELOG_UUID \
	{ 0xd7917f4c, 0xd4f8, 0x4b1c, \
		{ 0x96, 0xe0, 0xcf, 0x3b, 0xb8, 0x04, 0x46, 0xbf } }

#define OPTEE_LOG_PTA_NAME "optee_log.pta"

#define TA_OPTEELOG_READ			0x1

#endif
