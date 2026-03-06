// fch_cert_verify.cpp
// Signature verification of X.509 certificate using HSM
// Requirements: Verify sensor certificate signature using OmniVision global public key
//
// Input: HEX buffer from sensor OTP (e.g., "308201A2...") - only supported method
//
// Usage:
//   fch_verify_sensor_certificate_from_buffer(hex_buffer, buffer_len);
//
// Returns: 0 on success, non-zero on failure

#include "fch_cert_verify.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <openssl/x509.h>
#include <openssl/pem.h>
#include <openssl/evp.h>
#include <openssl/bio.h>
#include <openssl/err.h>

#include <hb_st_key_manager.h>
#ifdef __QNX__
#include <hsm_crypto_interface.h>
#endif

// OmniVision Global Certificate (Hardcoded as per requirements)
// Note: Per security_fch.rst - "OmniVision global public key is hardcoded in the ECU software"
// Source: x8d_ovt_global_cert.cer (OmniVision Technologies Inc. Global CA)
static const char* OMNIVISION_GLOBAL_CERT_PEM = 
"-----BEGIN CERTIFICATE-----\n"
"MIIBYjCCAQigAwIBAgIBATAKBggqhkjOPQQDAjAnMSUwIwYDVQQKDBxPbW5pdmlz\n"
"aW9uIFRlY2hub2xvZ2llcyBJbmMuMCAXDTI0MDQyMzAyMzUyOFoYDzIwNjQwNDIz\n"
"MDIzNTI4WjAnMSUwIwYDVQQKDBxPbW5pdmlzaW9uIFRlY2hub2xvZ2llcyBJbmMu\n"
"MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEGlFmNyzoDi/X7Lr5BKRx0QScBkEV\n"
"iSIa2aJlZfHmAM/IILvYaCXu/c1F+vmxa4U3QUA8SDzoW7tYcuAD+gDpK6MjMCEw\n"
"DwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMCAcYwCgYIKoZIzj0EAwIDSAAw\n"
"RQIhAIc1PRu+eq+R7rzqRf7LAdnjoecY7AYgYBwvhqGUiSOMAiB+jWSCKPtZmQXw\n"
"5SJg2wxV5TrTI/QqTXyyzJGT4HcX4g==\n";

static int read_pem_pubkey_from_cert(X509 *cert, char **pem_pubkey, int *pem_len) {
    BIO *bio = BIO_new(BIO_s_mem());
    if (!bio) {
        fprintf(stderr, "[FCH ERROR] Failed to create BIO for public key export\n");
        return -1;
    }
    if (!PEM_write_bio_PUBKEY(bio, X509_get_pubkey(cert))) {
        fprintf(stderr, "[FCH ERROR] Failed to write public key to PEM\n");
        BIO_free(bio);
        return -1;
    }
    char *data = NULL;
    long len = BIO_get_mem_data(bio, &data);
    *pem_pubkey = (char *)malloc(len + 1);
    if (!*pem_pubkey) {
        fprintf(stderr, "[FCH ERROR] Failed to allocate memory for PEM public key\n");
        BIO_free(bio);
        return -1;
    }
    memcpy(*pem_pubkey, data, len);
    (*pem_pubkey)[len] = '\0';
    *pem_len = (int)len + 1;
    BIO_free(bio);
    return 0;
}

static int invalidate_hsm_key(key_serial_t keyid) {
#ifdef __QNX__
    // No key deletion API for QNX, or not needed
    (void)keyid;
    return 0;
#else
    if (keyid >= 0) {
        hb_st_key_delete(NULL, keyid);
        return 0;
    }
    return -1;
#endif
}

static int ecdsa_verify_hsm_crypto(uint32_t algo, const uint8_t *msg, size_t msg_len, const uint8_t *key, size_t key_len, const uint8_t *sig, size_t sig_len) {
#ifdef __QNX__
    #ifdef HAVE_HSM_ECDSA_VERIFY
    /* All parameters forwarded to the HSM ECDSA verify call */
    return hsm_ecdsa_verify(algo, msg, msg_len, key, key_len, sig, sig_len);
    #else
    /* HSM ECDSA verify not available in this QNX configuration */
    (void)algo; (void)msg; (void)msg_len;
    (void)key;  (void)key_len;
    (void)sig;  (void)sig_len;
    fprintf(stderr, "[FCH ERROR] hsm_ecdsa_verify not available on this QNX build\n");
    return -1;
    #endif
#else
    /* Non-QNX platform: function is not implemented */
    (void)algo; (void)msg; (void)msg_len;
    (void)key;  (void)key_len;
    (void)sig;  (void)sig_len;
    fprintf(stderr, "[FCH ERROR] ecdsa_verify_hsm_crypto not implemented for this platform\n");
    return -1;
#endif
}

// Helper function to convert hex string to binary DER
static unsigned char* hex_to_der(const char *hex_string, size_t *out_len) {
    size_t hex_len = strlen(hex_string);
    size_t der_len = hex_len / 2;
    
    unsigned char *der_data = (unsigned char*)malloc(der_len);
    if (!der_data) {
        fprintf(stderr, "Failed to allocate memory for DER conversion\n");
        return NULL;
    }
    
    size_t j = 0;
    for (size_t i = 0; i < hex_len; i++) {
        char c = hex_string[i];
        // Skip whitespace
        if (isspace(c)) continue;
        
        // Convert hex pairs to bytes
        if (i + 1 < hex_len && isxdigit(c) && isxdigit(hex_string[i+1])) {
            char hex_pair[3] = {c, hex_string[i+1], '\0'};
            der_data[j++] = (unsigned char)strtol(hex_pair, NULL, 16);
            i++;  // Skip next character
        }
    }
    
    *out_len = j;
    return der_data;
}

// Helper function to load X.509 certificate from hex buffer
static X509* load_x509_certificate_from_hex_buffer(const char *hex_string, size_t hex_len) {
    X509 *cert = NULL;
    
    if (!hex_string || hex_len == 0) {
        fprintf(stderr, "[FCH ERROR] Invalid hex buffer (NULL or zero length)\n");
        return NULL;
    }
    
    // Convert hex to DER
    size_t der_len = 0;
    unsigned char *der_data = hex_to_der(hex_string, &der_len);
    
    if (!der_data) {
        fprintf(stderr, "[FCH ERROR] Failed to convert hex buffer to DER\n");
        return NULL;
    }
    
    printf("[FCH] Converted %zu bytes from hex to DER\n", der_len);
    
    // Validate certificate size
    if (der_len > 344) {
        printf("[FCH WARNING] Certificate size (%zu bytes) exceeds 344 bytes!\n", der_len);
    }
    
    // Parse DER data
    const unsigned char *p = der_data;
    cert = d2i_X509(NULL, &p, der_len);
    free(der_data);
    
    if (!cert) {
        fprintf(stderr, "[FCH ERROR] Failed to parse DER certificate from buffer\n");
        ERR_print_errors_fp(stderr);
    }
    
    return cert;
}

// Helper function to load X.509 certificate from PEM string
static X509* load_x509_certificate_from_pem_string(const char *pem_string) {
    BIO *bio = NULL;
    X509 *cert = NULL;
    
    bio = BIO_new_mem_buf(pem_string, -1);
    if (!bio) {
        fprintf(stderr, "Failed to create BIO for hardcoded certificate\n");
        return NULL;
    }
    
    cert = PEM_read_bio_X509(bio, NULL, NULL, NULL);
    if (!cert) {
        fprintf(stderr, "Failed to parse hardcoded PEM certificate\n");
        ERR_print_errors_fp(stderr);
    }
    
    BIO_free(bio);
    return cert;
}

// HSM-based certificate signature verification
static int verify_cert_signature_with_hsm(X509 *sensor_cert, X509 *ca_cert) {
    int ret;
    char *pubkey_pem_buffer = NULL;
    int pubkey_pem_len;
    key_serial_t keyid = -1;
    hb_key_meta_data *key_meta_data = NULL;
    EVP_PKEY *ca_pubkey = NULL;
    unsigned char *sig = NULL;
    size_t sig_len = 0;
    unsigned char *tbs_cert = NULL;
    int tbs_len;
    hb_key_type key_type;
    int keysize;
    uint32_t hsm_algo;

    printf("[FCH] Extracting public key from OmniVision CA certificate...\n");
    // Get CA public key to determine ECDSA curve
    ca_pubkey = X509_get_pubkey(ca_cert);
    if (!ca_pubkey) {
        fprintf(stderr, "[FCH ERROR] Failed to extract CA public key\n");
        return -1;
    }
    // OmniVision certificates use ECDSA P-256 only
    int pkey_type = EVP_PKEY_base_id(ca_pubkey);
    if (pkey_type != EVP_PKEY_EC) {
        fprintf(stderr, "[FCH ERROR] Certificate must be ECDSA (found type %d)\n", pkey_type);
        EVP_PKEY_free(ca_pubkey);
        return -1;
    }
    keysize = EVP_PKEY_bits(ca_pubkey);
    if (keysize != 256) {
        fprintf(stderr, "[FCH ERROR] Certificate must be ECDSA P-256 (found %d bits)\n", keysize);
        EVP_PKEY_free(ca_pubkey);
        return -1;
    }
    key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
    hsm_algo = TA_ALGO_ECDSA_P256;
    printf("[FCH] OmniVision ECDSA P-256 certificate\n");
    // Extract PEM public key from CA certificate
    ret = read_pem_pubkey_from_cert(ca_cert, &pubkey_pem_buffer, &pubkey_pem_len);
    EVP_PKEY_free(ca_pubkey);
    if (ret) {
        fprintf(stderr, "[FCH ERROR] Failed to extract public key from CA cert\n");
        return -1;
    }
    printf("[FCH] Importing OmniVision public key to HSM...\n");
    // Import PEM public key to HSM
    key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + pubkey_pem_len);
    if (!key_meta_data) {
        fprintf(stderr, "[FCH ERROR] Memory allocation failed\n");
        free(pubkey_pem_buffer);
        return -1;
    }
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + pubkey_pem_len);
    key_meta_data->version     = 0xbadbeef;
    key_meta_data->key_src     = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;  // Plaintext key
    key_meta_data->key_type    = key_type;
    key_meta_data->keysize     = keysize;
    key_meta_data->keydata_len = pubkey_pem_len;
    key_meta_data->digest_len  = 0;
    memcpy(key_meta_data->payload, pubkey_pem_buffer, pubkey_pem_len);
    keyid = hb_st_key_import(NULL, key_meta_data);
    if (keyid < 0) {
        fprintf(stderr, "[FCH ERROR] Failed to import public key to HSM\n");
        free(pubkey_pem_buffer);
        free(key_meta_data);
        return -1;
    }
    printf("[FCH] Imported key to HSM with key ID: %ld\n", keyid);
    free(pubkey_pem_buffer);
    free(key_meta_data);
    // Get sensor certificate signature
    const ASN1_BIT_STRING *sig_asn1;
    const X509_ALGOR *sig_alg;
    X509_get0_signature(&sig_asn1, &sig_alg, sensor_cert);
    if (!sig_asn1 || !sig_asn1->data) {
        fprintf(stderr, "[FCH ERROR] Failed to extract signature from sensor certificate\n");
        invalidate_hsm_key(keyid);
        return -1;
    }
    sig = sig_asn1->data;
    sig_len = sig_asn1->length;
    // Get TBS (To Be Signed) certificate data
    tbs_cert = NULL;
    tbs_len = i2d_re_X509_tbs(sensor_cert, &tbs_cert);
    if (tbs_len < 0 || !tbs_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to extract TBS certificate\n");
        invalidate_hsm_key(keyid);
        return -1;
    }
    printf("[FCH] Verifying signature using HSM...\n");
    ret = ecdsa_verify_hsm_crypto(hsm_algo,
                                   tbs_cert, tbs_len,
                                   (uint8_t *)&keyid, sizeof(keyid),
                                   sig, sig_len);
    if (ret) {
        fprintf(stderr, "[FCH ERROR] HSM ECDSA verification FAILED\n");
        OPENSSL_free(tbs_cert);
        invalidate_hsm_key(keyid);
        return -1;
    }
    printf("[FCH SUCCESS] HSM signature verification PASSED\n");
    OPENSSL_free(tbs_cert);
    invalidate_hsm_key(keyid);
    return 0;
}

/**
 * @brief PRIMARY FUNCTION - Verifies sensor certificate from hex buffer using hardcoded OmniVision global certificate
 * 
 * This is the PRIMARY function for production use with sensor OTP data.
 * Uses the hardcoded OmniVision global certificate as per security_fch.rst requirement:
 * "OmniVision global public key is hardcoded in the ECU software"
 * 
 * @param sensor_cert_hex   Hex string buffer containing sensor certificate (from sensor OTP)
 *                          Format: "308201A2..." (hex digits only)
 * @param cert_hex_len      Length of hex string (number of characters)
 * 
 * @return 0 on success (signature valid), non-zero on failure
 */
extern "C" int fch_verify_sensor_certificate_from_buffer(const char *sensor_cert_hex, size_t cert_hex_len) {
    int ret = 1;
    X509 *sensor_cert = NULL;
    X509 *omnivision_ca_cert = NULL;

    printf("[FCH] Loading sensor certificate from hex buffer (%zu chars)\n", cert_hex_len);
    sensor_cert = load_x509_certificate_from_hex_buffer(sensor_cert_hex, cert_hex_len);
    if (!sensor_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load sensor certificate from hex buffer\n");
        goto cleanup;
    }

    printf("[FCH] Loading hardcoded OmniVision global CA certificate\n");
    omnivision_ca_cert = load_x509_certificate_from_pem_string(OMNIVISION_GLOBAL_CERT_PEM);
    if (!omnivision_ca_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load hardcoded OmniVision CA certificate\n");
        goto cleanup;
    }

    // Verify sensor certificate signature using HSM
    printf("[FCH] Verifying sensor certificate signature with hardcoded OmniVision global key (HSM)...\n");
    ret = verify_cert_signature_with_hsm(sensor_cert, omnivision_ca_cert);
    if (ret == 0) {
        printf("[FCH SUCCESS] Sensor certificate verified using HSM\n");
    } else {
        fprintf(stderr, "[FCH ERROR] HSM certificate verification failed\n");
    }

cleanup:
    if (sensor_cert) X509_free(sensor_cert);
    if (omnivision_ca_cert) X509_free(omnivision_ca_cert);
    return ret;
}

// Example usage and test program
#ifdef TEST_FCH_CERT_VERIFY
int main(int argc, char *argv[]) {
    int ret;
    
    // Initialize HSM key manager
    ret = hb_st_key_init(NULL, NULL);
    if (ret != 0) {
        fprintf(stderr, "[FCH ERROR] Failed to initialize HSM key manager\n");
        return -1;
    }

    if (argc == 2) {
        const char *hex_cert = argv[1];
        size_t hex_len = strlen(hex_cert);
        printf("=== FCH Certificate Verification ===\n");
        printf("Sensor cert hex buffer: %zu characters\n", hex_len);
        printf("OmniVision global cert: HARDCODED in firmware\n");
        printf("Verification method: HSM\n\n");
        ret = fch_verify_sensor_certificate_from_buffer(hex_cert, hex_len);
        hb_st_key_deinit();
        return ret;
    } else {
        printf("Usage: %s <hex_cert_string>\n", argv[0]);
        printf("  <hex_cert_string>  Hex-encoded sensor X.509 certificate from OTP (e.g., '308201A2...')\n");
        return 1;
    }
}
#endif
