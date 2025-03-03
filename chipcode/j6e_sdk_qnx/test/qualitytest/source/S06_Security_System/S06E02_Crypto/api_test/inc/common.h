/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef KEY_MANAGER_H
#define KEY_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

#include <hb_st_key_manager.h>

int32_t get_random(void *buf, size_t len);

key_serial_t crypto_generate_key(uint32_t keytype, uint32_t key_bitlen);

int crypto_invalidate_key(key_serial_t keyid);

key_serial_t sm9_generate_tmp_key(key_serial_t masterkey_id, uint8_t *id, uint32_t id_len);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* KEY_MANAGER_H */
