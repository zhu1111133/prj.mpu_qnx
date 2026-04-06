/*
 * fch_uid.hpp
 * Sensor UID Receive API for FCH Security Component
 *
 * Provides SA_FCH_SetSensorUID() — called by the camera application after
 * reading the 48-bit sensor UID from sensor OTP. The Security Component
 * stores the UID internally so it can be used as input material when deriving
 * AKEY and RSKEY during SA_FCH_TriggerSSKGeneration().
 *
 * Data flow:
 *   Sensor OTP  →  Camera application  →  SA_FCH_SetSensorUID()
 *                                            ↓ (stored in SecComp)
 *                                        SA_FCH_TriggerSSKGeneration()
 *                                            uses UID as KDF input
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_UID_HPP
#define FCH_UID_HPP

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Receive and store the sensor UID read by the camera application from sensor OTP.
 *
 * The camera application reads the 6-byte (48-bit) sensor UID from the sensor
 * OTP and passes it to the Security Component via this API. The value is held in
 * internal storage and consumed by SA_FCH_TriggerSSKGeneration() as part of
 * the AKEY / RSKEY key-derivation function:
 *
 *   AKEY  = SHA-256( SSK[32] || UID[6] || NONCE[16] || 0x01 )
 *   RSKEY = SHA-256( SSK[32] || UID[6] || NONCE[16] || 0x02 )
 *
 * The function overwrites any previously stored UID.  It must be called
 * after SA_FCH_VerifyCertificate() succeeds and before
 * SA_FCH_TriggerSSKGeneration() is called.
 *
 * @param[in] uid       Pointer to the SA_FCH_UID_SIZE (6) byte UID buffer
 *                      read from sensor OTP by the camera application.
 * @param[in] uid_size  Must equal SA_FCH_UID_SIZE (6).  Any other value
 *                      causes SA_FCH_ERR_INVALID_PARAM to be returned.
 *
 * @return SA_FCH_SUCCESS           (0)  UID stored successfully.
 * @return SA_FCH_ERR_INVALID_PARAM (-1) uid is NULL or uid_size != SA_FCH_UID_SIZE.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_02
 */
int32_t SA_FCH_SetSensorUID(const uint8_t *uid, size_t uid_size);

/**
 * @brief Retrieve the sensor UID currently stored in the Security Component.
 *
 * Intended for diagnostic / test use only.  In production the stored UID is
 * consumed transparently by SA_FCH_TriggerSSKGeneration().
 *
 * @param[out] uid_out  Caller-allocated buffer of >= SA_FCH_UID_SIZE (6) bytes.
 *
 * @return SA_FCH_SUCCESS           (0)  UID copied to uid_out.
 * @return SA_FCH_ERR_INVALID_PARAM (-1) uid_out is NULL or UID not yet set.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_02
 */
int32_t SA_FCH_GetStoredUID(uint8_t *uid_out);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* FCH_UID_HPP */
