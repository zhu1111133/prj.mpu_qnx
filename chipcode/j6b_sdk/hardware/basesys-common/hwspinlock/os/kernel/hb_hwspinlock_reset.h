/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_hwspinlock_reset.h
 *
 * @NO{S17E09C04I}
 * @ASIL{B}
 */
#ifndef HB_HWSPINLOCK_RESET_H
#define HB_HWSPINLOCK_RESET_H

/**
 * @ASIL{B}
 * @brief reset specific lock before free lock, multithreading is not supported.
 *
 * @param[in] hwlock: lock pointer
 * @param[out] None
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_hwspinlock_reset(struct hwspinlock *hwlock);

#endif /*HB_HWSPINLOCK_RESET_H*/
