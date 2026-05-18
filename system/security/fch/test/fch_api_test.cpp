/*
 * fch_api_test.cpp
 * FCH Security Component -- Integration test executable
 *
 * Exercises active FCH modules (BUILD_FCH_TEST=ON):
 *   - fch_cert_verify: fch_verify_sensor_certificate_from_buffer (hex DER from argv[1])
 *   - fch_uid:         SA_FCH_SetSensorUID / SA_FCH_GetStoredUID
 *
 * Usage:
 *   ./fch_api_test <cert_der_hex>
 *
 *   <cert_der_hex>  Sensor DER certificate from sensor OTP, encoded as a
 *                   hex string (no spaces/delimiters, lower- or upper-case).
 *   Example:
 *   ./fch_api_test 308201273081cea003...ac3ae8
 *
 * Build-enable:  export BUILD_FCH_TEST=ON  before cmake configure
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#include "fch_cert_verify.hpp"
#include "fch_uid.hpp"
#include "sa_fch_api.hpp"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "hb_st_key_manager.h"

/* ----------------------------------------------------------------------- */
/* Print helpers                                                            */
/* ----------------------------------------------------------------------- */

static void print_hex(const char *label, const uint8_t *buf, size_t len)
{
    fprintf(stdout, "  %-14s [%zu bytes]: ", label, len);
    for (size_t i = 0U; i < len; i++) {
        fprintf(stdout, "%02X%s", buf[i], (i < len - 1U) ? " " : "\n");
    }
    fflush(stdout);
}

static void print_separator(const char *title)
{
    fprintf(stdout, "\n=== %s ===\n", title);
    fflush(stdout);
}

/* ----------------------------------------------------------------------- */
/* hex_decode: hex string -> malloc'd byte buffer                          */
/* Returns nullptr and sets *out_len = 0 on any error.                     */
/* ----------------------------------------------------------------------- */
static uint8_t *hex_decode(const char *hex_str, size_t *out_len)
{
    *out_len = 0U;
    if (hex_str == nullptr) {
        fprintf(stderr, "[FCH ERROR] hex_decode: null input\n");
        return nullptr;
    }

    const size_t hex_len = std::strlen(hex_str);
    if ((hex_len == 0U) || ((hex_len & 1U) != 0U)) {
        fprintf(stderr, "[FCH ERROR] hex_decode: invalid length %zu\n", hex_len);
        return nullptr;
    }

    const size_t byte_len = hex_len / 2U;
    uint8_t *buf = static_cast<uint8_t *>(std::malloc(byte_len));
    if (buf == nullptr) {
        fprintf(stderr, "[FCH ERROR] hex_decode: malloc failed\n");
        return nullptr;
    }

    for (size_t i = 0U; i < byte_len; ++i) {
        const char hi = hex_str[i * 2U];
        const char lo = hex_str[i * 2U + 1U];
        if (std::isxdigit(static_cast<unsigned char>(hi)) == 0 ||
            std::isxdigit(static_cast<unsigned char>(lo)) == 0) {
            fprintf(stderr, "[FCH ERROR] hex_decode: non-hex char at position %zu\n", i * 2U);
            std::free(buf);
            *out_len = 0U;
            return nullptr;
        }
        const uint8_t high_nibble = static_cast<uint8_t>(
            (hi >= '0' && hi <= '9') ? (hi - '0') :
            (std::toupper(static_cast<unsigned char>(hi)) - 'A' + 10));
        const uint8_t low_nibble = static_cast<uint8_t>(
            (lo >= '0' && lo <= '9') ? (lo - '0') :
            (std::toupper(static_cast<unsigned char>(lo)) - 'A' + 10));
        buf[i] = static_cast<uint8_t>((high_nibble << 4U) | low_nibble);
    }

    *out_len = byte_len;
    return buf;
}

/* ----------------------------------------------------------------------- */
/* Test 1: fch_verify_sensor_certificate_from_buffer                       */
/* ----------------------------------------------------------------------- */
static int test_cert_verify(const uint8_t *der, size_t der_len)
{
    print_separator("fch_verify_sensor_certificate_from_buffer");
    fprintf(stdout, "  DER length: %zu bytes\n", der_len);

    const int32_t ret = fch_verify_sensor_certificate_from_buffer(der, der_len);

    if (ret == SA_FCH_SUCCESS) {
        fprintf(stdout, "[TEST PASS] fch_verify_sensor_certificate_from_buffer returned %d (SUCCESS)\n", ret);
        return 0;
    }
    else {
        fprintf(stderr, "[TEST FAIL] fch_verify_sensor_certificate_from_buffer returned %d\n", ret);
        return 1;
    }
}

/* ----------------------------------------------------------------------- */
/* Test 2: SA_FCH_SetSensorUID / SA_FCH_GetStoredUID                       */
/* ----------------------------------------------------------------------- */
static int test_set_sensor_uid(void)
{
    print_separator("SA_FCH_SetSensorUID / SA_FCH_GetStoredUID");

    /* Example UID -- in production the camera app reads this from sensor OTP */
    uint8_t test_uid[SA_FCH_UID_SIZE] = {0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U};

    int32_t ret = SA_FCH_SetSensorUID(test_uid, SA_FCH_UID_SIZE);
    if (ret != SA_FCH_SUCCESS) {
        fprintf(stderr, "[TEST FAIL] SA_FCH_SetSensorUID returned %d\n", ret);
        return 1;
    }
    fprintf(stdout, "[TEST PASS] SA_FCH_SetSensorUID succeeded\n");

    uint8_t uid_readback[SA_FCH_UID_SIZE] = {0U};
    if (SA_FCH_GetStoredUID(uid_readback) == SA_FCH_SUCCESS) {
        print_hex("UID(stored)", uid_readback, SA_FCH_UID_SIZE);
    }

    if (memcmp(test_uid, uid_readback, SA_FCH_UID_SIZE) != 0) {
        fprintf(stderr, "[TEST FAIL] UID readback mismatch\n");
        return 1;
    }
    fprintf(stdout, "[TEST PASS] UID readback matches input\n");

    /* Negative: NULL pointer must be rejected */
    if (SA_FCH_SetSensorUID(nullptr, SA_FCH_UID_SIZE) == SA_FCH_SUCCESS) {
        fprintf(stderr, "[TEST FAIL] SA_FCH_SetSensorUID accepted NULL uid pointer\n");
        return 1;
    }
    fprintf(stdout, "  NULL uid correctly rejected -- PASS\n");

    /* Negative: wrong size must be rejected */
    if (SA_FCH_SetSensorUID(test_uid, SA_FCH_UID_SIZE - 1U) == SA_FCH_SUCCESS) {
        fprintf(stderr, "[TEST FAIL] SA_FCH_SetSensorUID accepted wrong uid_size\n");
        return 1;
    }
    fprintf(stdout, "  Wrong uid_size correctly rejected -- PASS\n");

    return 0;
}

/* ----------------------------------------------------------------------- */
/* main                                                                     */
/* ----------------------------------------------------------------------- */
int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <cert_der_hex>\n", argv[0]);
        fprintf(stderr, "  <cert_der_hex>  sensor DER certificate as a hex string\n");
        fprintf(stderr, "  Example: ./fch_api_test 308201273081ce...\n");
        return 1;
    }

    /* hb_st_key_init is also called by the library constructor (fch_lib_init).
     * Calling it here is safe -- the function is idempotent for this process. */
    const int32_t ks_ret = hb_st_key_init(nullptr, nullptr);
    if (ks_ret != SA_FCH_SUCCESS) {
        fprintf(stderr, "[FCH WARNING] main: hb_st_key_init returned %d\n", ks_ret);
    }

    size_t der_len = 0U;
    uint8_t *der = hex_decode(argv[1], &der_len);
    if (der == nullptr) {
        fprintf(stderr, "[FCH ERROR] Failed to decode hex cert DER from argv[1]\n");
        hb_st_key_deinit();
        return 1;
    }

    fprintf(stdout, "[FCH TEST] Decoded %zu bytes from hex input\n", der_len);

    int failures = 0;
    failures += test_cert_verify(der, der_len);
    failures += test_set_sensor_uid();

    std::free(der);
    hb_st_key_deinit();

    if (failures == 0) {
        fprintf(stdout, "\n[FCH TEST SUITE] ALL TESTS PASSED\n");
        return 0;
    }
    else {
        fprintf(stderr, "\n[FCH TEST SUITE] %d TEST(S) FAILED\n", failures);
        return 1;
    }
}