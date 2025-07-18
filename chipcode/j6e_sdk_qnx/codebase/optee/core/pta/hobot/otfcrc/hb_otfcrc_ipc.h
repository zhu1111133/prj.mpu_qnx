/**
 * @file hb_otfcrc_ipc.h
 *
 * @NO{S06E08C08}
 *
 * @ASIL{B}
 *
 */
#ifndef HOBOT_OTFCRC_IPC_H
#define HOBOT_OTFCRC_IPC_H

#include <stdint.h>
#include <tee_api_types.h>

TEE_Result hb_ipc_otfcrc_init(uint32_t input_reflect, uint32_t result_reflect,
                                uint32_t poly_mode, uint32_t ini_val,
                                uint32_t xor_outval, uint32_t data_len);
TEE_Result hb_ipc_otfcrc_fini_getcrc(uint32_t *otfcrc);
TEE_Result hb_ipc_otfcrc_fini_checkcrc(uint32_t otfcrc);

#endif
