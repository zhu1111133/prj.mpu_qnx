/**
 * @file hb_autosense_ipc.h
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef HOBOT_AUTOSENSE_IPC_H
#define HOBOT_AUTOSENSE_IPC_H

#include <stdint.h>
#include <tee_api_types.h>

TEE_Result hsm_ipc_autosense_read(const uint32_t bank, uint32_t *value);
TEE_Result hsm_ipc_autosense_write(const uint32_t bank, const uint32_t value);
TEE_Result hsm_ipc_autosense_keep_reset(void);
TEE_Result hsm_ipc_autosense_flush_reset(void);
TEE_Result hsm_ipc_autosense_clear(void);

#endif