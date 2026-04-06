/*
 * fch_uid.cpp
 * Sensor UID Receive — Store 48-bit sensor UID for SSK key derivation
 *
 * The camera application reads the sensor UID from the sensor OTP and
 * delivers it to the Security Component via SA_FCH_SetSensorUID().
 * The UID is kept in process-local storage and consumed by
 * SA_FCH_TriggerSSKGeneration() when deriving AKEY and RSKEY.
 *
 * Security note: the UID is NOT a secret — it is a public device identifier.
 * It is used as a diversifier in the SHA-256 KDF to bind derived keys to a
 * specific sensor instance.  It must therefore be authentic (i.e., read after
 * a successful certificate verification).
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#include "fch_uid.hpp"
#include <sa_fch_api.hpp>

#include <stdio.h>
#include <string.h>

/* -----------------------------------------------------------------------
 * Module-internal state
 * ----------------------------------------------------------------------- */

/** Stored sensor UID (6 bytes / 48-bit) */
static uint8_t g_sensor_uid[SA_FCH_UID_SIZE] = {0U};

/** True once SA_FCH_SetSensorUID() has been called successfully */
static bool g_uid_valid = false;

/* -----------------------------------------------------------------------
 * Public API
 * ----------------------------------------------------------------------- */

/**
 * @brief Receive and store the 48-bit sensor UID from the camera application.
 *
 * The camera application reads the UID from the sensor OTP and passes it here.
 * The UID is held internally and consumed by SA_FCH_TriggerSSKGeneration()
 * as input to the SHA-256 key-derivation function for AKEY and RSKEY.
 *
 * @param[in] uid       Pointer to the SA_FCH_UID_SIZE (6) byte UID buffer.
 * @param[in] uid_size  Must equal SA_FCH_UID_SIZE (6).
 *
 * @return SA_FCH_SUCCESS           on success.
 * @return SA_FCH_ERR_INVALID_PARAM if uid is NULL or uid_size != SA_FCH_UID_SIZE.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_02
 */
extern "C" int32_t SA_FCH_SetSensorUID(const uint8_t *uid, size_t uid_size)
{
    int32_t ret = SA_FCH_ERR_INVALID_PARAM;

    if ((uid == nullptr) || (uid_size != SA_FCH_UID_SIZE)) {
        fprintf(stderr,
                "[FCH ERROR] SA_FCH_SetSensorUID: invalid param "
                "(uid=%p, uid_size=%zu, expected=%u)\n",
                static_cast<const void *>(uid),
                uid_size,
                SA_FCH_UID_SIZE);
        goto done;
    }

    memcpy(g_sensor_uid, uid, SA_FCH_UID_SIZE);
    g_uid_valid = true;

    fprintf(stdout, "[FCH] SA_FCH_SetSensorUID: stored sensor UID = "
            "%02X %02X %02X %02X %02X %02X\n",
            g_sensor_uid[0], g_sensor_uid[1], g_sensor_uid[2],
            g_sensor_uid[3], g_sensor_uid[4], g_sensor_uid[5]);

    ret = SA_FCH_SUCCESS;
done:
    return ret;
}

/**
 * @brief Retrieve the sensor UID stored by SA_FCH_SetSensorUID().
 *
 * Intended for diagnostic / test use. In production the stored UID is
 * consumed transparently by SA_FCH_TriggerSSKGeneration().
 *
 * @param[out] uid_out  Caller-allocated buffer of >= SA_FCH_UID_SIZE (6) bytes.
 *
 * @return SA_FCH_SUCCESS           if UID is available and copied to uid_out.
 * @return SA_FCH_ERR_INVALID_PARAM if uid_out is NULL or UID not yet set.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_02
 */
extern "C" int32_t SA_FCH_GetStoredUID(uint8_t *uid_out)
{
    int32_t ret = SA_FCH_ERR_INVALID_PARAM;

    if (uid_out == nullptr) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GetStoredUID: NULL output pointer\n");
        goto done;
    }

    if (!g_uid_valid) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GetStoredUID: UID not yet set — "
                "call SA_FCH_SetSensorUID() first\n");
        goto done;
    }

    memcpy(uid_out, g_sensor_uid, SA_FCH_UID_SIZE);
    ret = SA_FCH_SUCCESS;
done:
    return ret;
}
