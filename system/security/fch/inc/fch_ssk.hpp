/*
 * fch_ssk.hpp
 * SSK (Shared Session Key) Generation and AKEY / RSKEY Derivation
 *
 * Provides SA_FCH_TriggerSSKGeneration() — triggers ECDH shared secret
 * computation and key derivation after all prerequisites are met:
 *
 *   Prerequisites (must be called in order before SA_FCH_TriggerSSKGeneration):
 *     1. SA_FCH_GenerateNonceAndIV()   — NONCE stored internally
 *     2. SA_FCH_GenerateECDHKeypair()  — host private key in HSM
 *     3. SA_FCH_SetSensorUID()         — UID stored internally
 *     4. SA_FCH_SetSensorECDHPubKey()  — sensor ECDH pubkey stored internally
 *
 *   Computation:
 *     SSK   = ECDH( host_priv_key_HSM × sensor_ecdh_pubkey )        [32 bytes]
 *     AKEY  = SHA-256( SSK[32] || UID[6] || NONCE[16] || 0x01 )     [32 bytes]
 *     RSKEY = SHA-256( SSK[32] || UID[6] || NONCE[16] || 0x02 )     [32 bytes]
 *
 *   All derived keys are stored in Horizon HSM SRAM — they are never returned
 *   to the caller.
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_SSK_HPP
#define FCH_SSK_HPP

/* FCH_FUTURE_MODULE: Reserved for future use. Excluded from active build -- see lib/CMakeLists.txt. */
#if 0

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Trigger SSK generation and derive AKEY / RSKEY.
 *
 * All inputs are consumed from internal SecComp state set by the prerequisite
 * APIs.  AKEY and RSKEY are stored in HSM SRAM and never exposed externally.
 *
 * @return SA_FCH_SUCCESS              (0)  AKEY + RSKEY ready in HSM SRAM.
 * @return SA_FCH_ERR_INVALID_PARAM   (-1)  prerequisites not met.
 * @return SA_FCH_ERR_SSK_COMPUTE_FAILED (-7)  ECDH compute failed.
 * @return SA_FCH_ERR_HSM_FAILED      (-3)  HSM key storage failed.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_07
 */
int32_t SA_FCH_TriggerSSKGeneration(void);

/**
 * @brief Return true if AKEY and RSKEY have been successfully derived and are
 *        available in HSM SRAM.  Used by the camera application as a readiness
 *        gate before triggering sensor streaming.
 */
bool SA_FCH_IsSessionKeyReady(void);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* FCH_FUTURE_MODULE */

#endif /* FCH_SSK_HPP */
