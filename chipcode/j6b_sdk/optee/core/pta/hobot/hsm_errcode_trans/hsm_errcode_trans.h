/**
 * @file hb_efuse_ipc.h
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 */
#ifndef HOBOT_HSM_ERRCODE_TRANS_H
#define HOBOT_HSM_ERRCODE_TRANS_H

#include <stdint.h>
#include <tee_api_types.h>

TEE_Result hsm_errcode_trans(uint32_t errcode);

#endif