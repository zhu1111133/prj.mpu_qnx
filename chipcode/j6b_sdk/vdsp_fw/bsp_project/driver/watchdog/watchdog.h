/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

#ifndef WATCHDOG_H
#define WATCHDOG_H

#include "wwdt.h"

/**
 * @NO{S05E04C04I}
 * @ASIL{B}
 * @brief enable wwdt.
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
int32_t hb_wdt_on(void);

/**
 * @NO{S05E04C04I}
 * @ASIL{B}
 * @brief disable wwdt.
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
int32_t hb_wdt_off(void);

/**
 * @NO{S05E04C04I}
 * @ASIL{B}
 * @brief check wwdt whether inited.
 *
 * @retval "0": not init
 * @retval "!0": inited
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
int8_t hb_wwdt_is_inited(void);

/**
 * @NO{S05E04C04I}
 * @ASIL{B}
 * @brief check wwdt whether kicked.
 *
 * @retval "0": not kick
 * @retval "!0": kicked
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
int32_t hb_wwdt_is_kicked(void);

/**
 * @NO{S05E04C04I}
 * @ASIL{B}
 * @brief check wwdt whether injected.
 *
 * @retval "0": not inject
 * @retval "!0": injected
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
int32_t hb_wwdt_is_injected(void);


#endif /* WATCHDOG_H */
