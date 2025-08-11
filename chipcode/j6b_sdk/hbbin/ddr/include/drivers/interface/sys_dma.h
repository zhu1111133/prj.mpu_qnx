/**
 * @file        sys_dma.h
 * @brief       header file for system dma
 * @details     include dma interface layer driver interface
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SYS_DMA_H_
#define SYS_DMA_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define DMA_REQUEST_FAILED -1
#define DMA_DONE           0
#define DMA_BUSY           1

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
int8_t i_dma_transfer(uintptr_t src, uintptr_t dst, size_t size);
int8_t i_dma_status(int8_t chn);

#endif  // SYS_DMA_H_
