/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

#ifndef WWDT_H
#define WWDT_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <xtensa/core-macros.h>
#include <xtensa/xtruntime.h>
#include <xtensa/config/key.h>

#if XCHAL_HAVE_WWDT == 0
#error "WWDT configuration required for this application"
#endif

/* Status register flags */
#define WWDT_STATUS_INFO_DERR_INJ_DIS           0x0200UL
#define WWDT_STATUS_INFO_TVF_ERR                0x0100UL
#define WWDT_STATUS_INFO_ERR_INJ                0x0080UL
#define WWDT_STATUS_INFO_OOR_EXP                0x0040UL
#define WWDT_STATUS_INFO_OOR_KICK               0x0020UL
#define WWDT_STATUS_INFO_ILL_KICK               0x0010UL
#define WWDT_STATUS_INFO_CNT_EXP                0x0008UL
#define WWDT_STATUS_DISABLE                     0x0004UL
#define WWDT_STATUS_DEBUG_MODE                  0x0002UL
#define WWDT_STATUS_WWDT_STATUS_FAULT_ASSERTED  0x0001UL

/* Custom status values */
#define WWDT_STATUS_NORMAL_EXPIRY               (WWDT_STATUS_WWDT_STATUS_FAULT_ASSERTED|WWDT_STATUS_INFO_CNT_EXP)
#define WWDT_STATUS_INJECTED_ERROR              (WWDT_STATUS_WWDT_STATUS_FAULT_ASSERTED|WWDT_STATUS_INFO_ERR_INJ)
#define WWDT_STATUS_TIMEOUT                     0xffffffffUL

/* Register access */
#define WWDT_READ_STATUS()                      (XT_RER(XTHAL_WWDT_STATUS))
#define WWDT_READ_COUNTDOWN()                   (XT_RER(XTHAL_WWDT_WD_COUNTDOWN))
#define WWDT_READ_RESET_COUNTDOWN()             (XT_RER(XTHAL_WWDT_RESET_COUNTDOWN_COUNT))
#define WWDT_READ_INITIAL()                     (XT_RER(XTHAL_WWDT_INITIAL))
#define WWDT_READ_BOUND()                       (XT_RER(XTHAL_WWDT_BOUND))

/* Test error codes */
#define WWDT_TEST_OK                            (0)
#define WWDT_TEST_FAULT                         -1
#define WWDT_TEST_OUTOFWINDOW                   -2
#define WWDT_TEST_INITFAIL                      -3
#define WWDT_TEST_INJECTFAIL                    -4

/* Timeout values */
#define HB_WWDT_INITIAL                         UINT32_C(0x3B9AE000)
// 1.000001536 under 1G freq
#define HB_WWDT_BOUND                           UINT32_C(0x3B9AD000)
#define HB_WWDT_RESET                           UINT16_C(0xFFFF)

/* wwdt state */
#define WWDT_STATE_ENABLE                       (0U)
#define WWDT_STATE_DISABLE                      (1U)

#ifndef XCHAL_WWDT_T1KEY
#define XCHAL_WWDT_T1KEY 0xeff //ensure it matches the KEY of register in your core.
#define XCHAL_WWDT_T2KEY 0xcff
#endif

/**
 * @NO{S05E04C04I}
 * @ASIL{B}
 * @brief get wwdt status.
 *
 * @retval "0": successful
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
int32_t hb_wwdt_get_status(void);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief init wwdt.
 *
 * @param[in] initial: initial value
 * @param[in] bound: bound value
 * @param[in] reset: reset value
 *
 * @retval "0": successful
 * @retval WWDT_TEST_INITFAIL: init failed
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
int32_t hb_wwdt_init(uint32_t initial, uint32_t bound, uint16_t reset);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief kick wwdt.
 *
 * @param[in] bound: bound value
 *
 * @retval "0": successful
 * @retval "!0": failed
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
int32_t hb_wwdt_kick(uint32_t bound);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief inject wwdt error.
 *
 * @retval "0": successful
 * @retval "!0": failed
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
int32_t hb_wwdt_inject_error(void);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief clear wwdt error.
 *
 * @retval "0": successful
 * @retval "!0": failed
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
int32_t hb_wwdt_clear_error(void);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief check wwdt is disable or not.
 *
 * @retval "0": enabled
 * @retval "!0": disabled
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
uint32_t hb_wwdt_is_disable(void);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief enable wwdt test mode.
 *
 * @retval "0": successful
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
int32_t hb_wwdt_test_mode(void);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief wwdt reg read back test.
 *
 * @retval "0": successful
 * @retval "!0": failed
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
int32_t hb_wwdt_readback_check(uint32_t initial, uint32_t bound, uint32_t reset);

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief wwdt key reg check.
 *
 * @retval "0": successful
 * @retval "!0": failed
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
int32_t hb_wwdt_keyreg_check(void);

#endif /* WWDT_H */
