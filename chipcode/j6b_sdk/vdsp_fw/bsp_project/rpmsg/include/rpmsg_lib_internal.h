/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_RPMSG_LIB_INTERNAL_H
#define HB_RPMSG_LIB_INTERNAL_H

#include <stddef.h>
#include "hb_rpmsg_interface.h"

#ifdef __cplusplus
extern "C"
{
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define OPEN_INLINE_ECC
#endif

/**
 * @NO{S05E01C01I}
 * @ASIL{B}
 * @brief Init rpmsg lib.
 *
 * @retval RPMSG_OK: Success
 * @retval RPMSG_ERR_PATH_NOT_LINK: Path link error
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
int32_t rpmsg_lib_init(void);

/**
 * @NO{S05E01C01I}
 * @ASIL{B}
 * @brief Deinit rpmsg lib.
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
void rpmsg_lib_deinit(void);

/**
 * @NO{S05E01C01I}
 * @ASIL{B}
 * @brief Wait acore link up.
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
void wait_link_up(void);

#if defined OPEN_INLINE_ECC
/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief Memcpy 64bit.
 *
 * @param[in] dst: dst addr
 * @param[in] src: src addr
 * @param[in] len: length
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void memcpy_64bit_ivp(void *dst, const void *src, uint32_t len);
#endif

#ifdef __cplusplus
}
#endif
#endif
