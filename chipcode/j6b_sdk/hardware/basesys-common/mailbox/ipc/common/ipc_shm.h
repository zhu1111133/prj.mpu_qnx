/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_shm.h
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#ifndef IPC_SHM_H
#define IPC_SHM_H

#include "hb_ipc_interface.h"

#if defined(IPC_LINUX_KERNEL) || defined(IPC_XOS) || defined(__QNX__)
#include "osal_mutex.h"
#endif

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
#include "osal_spinlock.h"
#endif

int32_t ipc_shm_init_instance(const int32_t instance, const struct ipc_instance_cfg *cfg);
int32_t ipc_shm_free_instance(int32_t instance);
void *ipc_shm_acquire_buf(const int32_t instance, int32_t chan_id, size_t size);
int32_t ipc_shm_release_buf(const int32_t instance, int32_t chan_id, const void *buf);
int32_t ipc_shm_tx(const int32_t instance, int32_t chan_id, void *buf, size_t size);
int32_t ipc_shm_is_remote_ready(const int32_t instance);
int32_t ipc_shm_poll_channels(const int32_t instance);
#if defined(IPC_LINUX_KERNEL) || defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
void ipc_shm_mutex_init(void);
#endif
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
int32_t ipc_shm_resume_element(int32_t instance);
#endif

#endif /* IPC_SHM_H */
