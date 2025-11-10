#ifndef BL31_LOG_H
#define BL31_LOG_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>

struct hobot_log_handle {
	volatile uint32_t rp;
	volatile uint32_t wp;
	volatile uint32_t used_rp;
	volatile uint32_t reserved;
	char log_buf[];
} __attribute__((aligned(4)));

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_LOG_CONTROL             0x8200000a

/**
 * Get log config.
 * @retval a1: log buf base.
 * @retval a2: log buf size.
 * @retval a3: log sync flags.
 */
#define HB_SIP_CMD_LOG_CONFIG          0x01

/**
 * Log debug
 * @param[in] x2: count value
 */
#define HB_SIP_CMD_LOG_DEBUG           0x02

/**
 * Sync log time
 * @param[in] x2: current time value 's.
 */
#define HB_SIP_CMD_LOG_SYNC_TIME       0x03

/**
 * Test and set g_log_handle status
 */
#define HB_SIP_CMD_LOG_HANDLE_FREEZE     0x04

/**
 * clear g_log_handle status
 */
#define HB_SIP_CMD_LOG_HANDLE_UNFREEZE   0x05

/**
 * Set rp pointer
 * @param[in] x2: rp value
 */
#define HB_SIP_CMD_LOG_RP_SET            0x06

/**
 * Get rp pointer
 * @param[in] x2: rp value
 */
#define HB_SIP_CMD_LOG_RP_GET            0x07

/**
 * Get uesd_rp pointer
 * @param[in] x2: rp value
 */
#define HB_SIP_CMD_LOG_USED_RP_GET       0x08

/**
 * Get wp pointer
 * @param[in] x2: rp value
 */
#define HB_SIP_CMD_LOG_WP_GET            0x09

#endif /* BL31_LOG_H */
