/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file ion_dma.h
 *
 * @NO{S21E04C01I}
 * @ASIL{B}
 */
#ifndef _ION_DMA_H
#define _ION_DMA_H

#define DMA_INIT_ATTACH_BUF_SIZE    100

int32_t hobot_ion_dma_init(void);
void hobot_ion_dma_deinit(void);
int32_t hobot_ion_dma_transfer(uint64_t dst, uint64_t src, size_t len);

#endif /* _ION_H */