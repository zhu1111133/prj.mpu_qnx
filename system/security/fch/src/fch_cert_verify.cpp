// fch_cert_verify.cpp
// Signature verification of X.509 certificate using HSM
// Requirements: Verify sensor certificate signature using OmniVision global public key
//
// Input formats supported:
//   - HEX buffer: Hex string from sensor OTP (e.g., "308201A2...") - PRIMARY production method
//   - HEX text format (.txt): Hex string (e.g., "308201A2...") - automatically converted
//   - PEM format (.pem, .crt): Base64-encoded with BEGIN/END markers
//   - DER format (.der, .cer): Binary ASN.1 encoded
//
// Usage Example 1 (Production - buffer-based):
//   fch_verify_sensor_certificate_from_buffer(hex_buffer, buffer_len);
//
// Usage Example 2 (Production - hex text format):
//   fch_verify_sensor_certificate("sensor_cert.txt");
//
// Usage Example 3 (Production - DER format):
//   fch_verify_sensor_certificate("sensor_cert.der");
//
// Usage Example 4 (Test - with file-based CA cert):
//   fch_verify_x509_signature("sensor_cert.txt", "x8d_ovt_global_cert.cer");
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
#include <hb_st_key_manager.h>
#ifdef __QNX__
#include <hsm_crypto_interface.h>
#endif
#ifdef __linux__
#include <hsm_engine.h>
#include <openssl/engine.h>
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
#ifdef __linux__
static ENGINE *hsm_engine = NULL;
#endif

// Only needed for Linux/OpenSSL HSM engine
#ifdef __linux__
static int load_hsm_engine(ENGINE **e) {
    int ret = 0;
    ENGINE *engine = NULL;
    const char *engine_hsm_id = "hsm";

    engine = ENGINE_by_id(engine_hsm_id);
    if (engine == NULL) {
        ENGINE_load_dynamic();
        engine = ENGINE_by_id(engine_hsm_id);
        if (engine == NULL) {
            ERR_print_errors_fp(stderr);
            fprintf(stderr, "[FCH ERROR] Failed to find HSM engine\n");
            return -1;
        }
    }
    ret = ENGINE_init(engine);
    if (ret != 1) {
        ERR_print_errors_fp(stderr);
        fprintf(stderr, "[FCH ERROR] Failed to init HSM engine\n");
        ENGINE_free(engine);
        return -1;
    }
    *e = engine;
    return ret;
}
#endif

int read_pem_pubkey_from_cert(X509 *cert, char **pem_pubkey, int *pem_len) {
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

int invalidate_hsm_key(key_serial_t keyid) {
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

int ecdsa_verify_hsm_crypto(uint32_t algo, const uint8_t *msg, size_t msg_len, const uint8_t *key, size_t key_len, const uint8_t *sig, size_t sig_len) {
#ifdef __QNX__
    // hsm_ecdsa_verify should be available from <hsm_crypto_interface.h>
    #ifdef HAVE_HSM_ECDSA_VERIFY
    return hsm_ecdsa_verify(algo, msg, msg_len, key, key_len, sig, sig_len);
    #else
    fprintf(stderr, "[FCH ERROR] hsm_ecdsa_verify not available on this QNX build\n");
    return -1;
    #endif
#else
    fprintf(stderr, "[FCH ERROR] ecdsa_verify_hsm_crypto not implemented for this platform\n");
    return -1;
#endif
}

// Helper function to check if file contains hex text format
static int is_hex_text_file(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0;
    
    unsigned char buf[16];
    size_t n = fread(buf, 1, sizeof(buf), fp);
    fclose(fp);
    
    if (n == 0) return 0;
    
    // Check if first bytes are all hex characters (0-9, A-F, a-f, whitespace)
    for (size_t i = 0; i < n; i++) {
        if (!isxdigit(buf[i]) && !isspace(buf[i])) {
            return 0;  // Not hex text
        }
    }
    return 1;  // Likely hex text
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

// Helper function to load X.509 certificate from file (supports PEM, DER, and HEX formats)
static X509* load_x509_certificate_from_file(const char *cert_path) {
    FILE *fp = NULL;
    X509 *cert = NULL;
    
    // Check if file is hex text format
    if (is_hex_text_file(cert_path)) {
        printf("[FCH] Detected hex text format, converting to DER...\n");
        
        // Read hex string from file
        fp = fopen(cert_path, "r");
        if (!fp) {
            fprintf(stderr, "Failed to open certificate: %s\n", cert_path);
            return NULL;
        }
        
        // Read entire file into string
        fseek(fp, 0, SEEK_END);
        long file_size = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        
        char *hex_string = (char*)malloc(file_size + 1);
        if (!hex_string) {
            fclose(fp);
            fprintf(stderr, "Failed to allocate memory for hex string\n");
            return NULL;
        }
        
        fread(hex_string, 1, file_size, fp);
        hex_string[file_size] = '\0';
        fclose(fp);
        
        // Convert hex to DER
        size_t der_len = 0;
        unsigned char *der_data = hex_to_der(hex_string, &der_len);
        free(hex_string);
        
        if (!der_data) {
            fprintf(stderr, "Failed to convert hex to DER\n");
            return NULL;
        }
        
        printf("[FCH] Converted %zu bytes from hex to DER\n", der_len);
        
        // Validate certificate size (max 344 bytes per OX08D10-1D spec)
        if (der_len > 344) {
            printf("[FCH WARNING] Certificate size (%zu bytes) exceeds 344 bytes!\n", der_len);
        }
        
        // Parse DER data
        const unsigned char *p = der_data;
        cert = d2i_X509(NULL, &p, der_len);
        free(der_data);
        
        if (!cert) {
            fprintf(stderr, "Failed to parse converted DER certificate\n");
            ERR_print_errors_fp(stderr);
        }
        
        return cert;
    }
    
    // Not hex format, try PEM or DER binary
    fp = fopen(cert_path, "rb");  // Open in binary mode
    if (!fp) {
        fprintf(stderr, "Failed to open certificate: %s\n", cert_path);
        return NULL;
    }
    
    // Try PEM format first
    cert = PEM_read_X509(fp, NULL, NULL, NULL);
    if (!cert) {
        // Clear error and try DER format
        ERR_clear_error();
        rewind(fp);
        cert = d2i_X509_fp(fp, NULL);
    }
    
    fclose(fp);
    
    if (!cert) {
        fprintf(stderr, "Failed to parse certificate (tried PEM and DER): %s\n", cert_path);
        ERR_print_errors_fp(stderr);
    }
    
    return cert;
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

// Helper function to convert EVP_PKEY public key to PEM format
static char* convert_pkey_public_key_to_pem(EVP_PKEY *pkey_key, int *buffer_len) {
    char *buffer = NULL;
    long bio_len;
    char *pem_key = NULL;
    BIO *bio = NULL;
    bio = BIO_new(BIO_s_mem());
    if (bio == NULL) {
        ERR_print_errors_fp(stderr);
        fprintf(stderr, "[FCH ERROR] Error creating BIO\n");
        return NULL;
    }
    if (!PEM_write_bio_PUBKEY(bio, pkey_key)) {
        ERR_print_errors_fp(stderr);
        fprintf(stderr, "[FCH ERROR] Error writing pkey to PEM\n");
        BIO_free(bio);
        return NULL;
    }
    bio_len = BIO_get_mem_data(bio, &buffer);
    pem_key = (char *)malloc(bio_len + 1);
    if (pem_key == NULL) {
        fprintf(stderr, "[FCH ERROR] Error allocating memory for PEM key\n");
        BIO_free(bio);
        return NULL;
    }
    memcpy(pem_key, buffer, bio_len);
    pem_key[bio_len] = '\0';
    *buffer_len = bio_len + 1;
    BIO_free(bio);
    return pem_key;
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
    int key_type;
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
    printf("[FCH] Verifying signature using HSM (hardware-accelerated)...\n");
#ifdef __QNX__
    // QNX: Use HSM crypto interface for ECDSA verification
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
#endif
#ifdef __linux__
    // Linux: Use HSM engine
    if (!hsm_engine) {
        ret = load_hsm_engine(&hsm_engine);
        if (ret != 1) {
            fprintf(stderr, "[FCH ERROR] Failed to load HSM engine\n");
            OPENSSL_free(tbs_cert);
            invalidate_hsm_key(keyid);
            return -1;
        }
    }
    const EVP_MD *md = EVP_sha256();
    int pad_mode = RSA_PKCS1_PADDING;
    // Use external rsa_digest_verify function (must be linked)
    extern int rsa_digest_verify(ENGINE *e, EVP_PKEY *pkey, const EVP_MD *md,
                                 key_serial_t keyid, const unsigned char *message,
                                 size_t message_len, unsigned char *signature,
                                 size_t signature_len, int pad_mode);
    ret = rsa_digest_verify(hsm_engine, NULL, md, keyid, tbs_cert, tbs_len,
                           sig, sig_len, pad_mode);
    if (ret) {
        fprintf(stderr, "[FCH ERROR] HSM signature verification FAILED\n");
        OPENSSL_free(tbs_cert);
        invalidate_hsm_key(keyid);
        return -1;
    }
#endif
    printf("[FCH SUCCESS] HSM signature verification PASSED\n");
    OPENSSL_free(tbs_cert);
    invalidate_hsm_key(keyid);
    return 0;
}

/**
 * @brief Verifies sensor certificate signature using OmniVision global CA certificate (from file)
 * 
 * This is a legacy function for testing. Production code should use fch_verify_sensor_certificate()
 * which uses the hardcoded OmniVision global certificate.
 * 
 * @param cert_path      Path to sensor certificate file (from sensor OTP) 
 *                       - Format: DER or PEM
 *                       - Example: "sensor_cert.der" or "/path/to/sensor_cert.der"
 * 
 * @param ca_cert_path   Path to OmniVision global CA certificate file
 *                       - Format: DER or PEM
 *                       - Example: "x8d_ovt_global_cert.cer"
 * 
 * @return 0 on success (signature valid), non-zero on failure
 */
int fch_verify_x509_signature(const char *cert_path, const char *ca_cert_path) {
    int ret = 1;
    X509 *cert = NULL;
    X509 *ca_cert = NULL;
    EVP_PKEY *ca_pubkey = NULL;

    printf("[FCH] Loading sensor certificate: %s\n", cert_path);
    cert = load_x509_certificate_from_file(cert_path);
    if (!cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load sensor certificate\n");
        goto cleanup;
    }

    printf("[FCH] Loading OmniVision global CA certificate: %s\n", ca_cert_path);
    ca_cert = load_x509_certificate_from_file(ca_cert_path);
    if (!ca_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load CA certificate\n");
        goto cleanup;
    }

    // Verify certificate signature using HSM hardware
    printf("[FCH] Verifying sensor certificate signature with HSM...\n");
    ret = verify_cert_signature_with_hsm(cert, ca_cert);
    if (ret == 0) {
        printf("[FCH SUCCESS] Sensor certificate verified using HSM\n");
    } else {
        fprintf(stderr, "[FCH ERROR] HSM certificate verification failed\n");
    }

cleanup:
    if (cert) X509_free(cert);
    if (ca_cert) X509_free(ca_cert);
    return ret;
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
int fch_verify_sensor_certificate_from_buffer(const char *sensor_cert_hex, size_t cert_hex_len) {
    int ret = 1;
    X509 *sensor_cert = NULL;
    X509 *omnivision_ca_cert = NULL;
    EVP_PKEY *ca_pubkey = NULL;

    printf("[FCH] Loading sensor certificate from hex buffer (%zu chars)\\n", cert_hex_len);
    sensor_cert = load_x509_certificate_from_hex_buffer(sensor_cert_hex, cert_hex_len);
    if (!sensor_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load sensor certificate from hex buffer\\n");
        goto cleanup;
    }

    printf("[FCH] Loading hardcoded OmniVision global CA certificate\\n");
    omnivision_ca_cert = load_x509_certificate_from_pem_string(OMNIVISION_GLOBAL_CERT_PEM);
    if (!omnivision_ca_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load hardcoded OmniVision CA certificate\\n");
        goto cleanup;
    }

    // Verify sensor certificate signature using HSM hardware
    printf("[FCH] Verifying sensor certificate signature with hardcoded OmniVision global key (HSM)...\\n");
    ret = verify_cert_signature_with_hsm(sensor_cert, omnivision_ca_cert);
    if (ret == 0) {
        printf("[FCH SUCCESS] Sensor certificate verified using HSM\\n");
    } else {
        fprintf(stderr, "[FCH ERROR] HSM certificate verification failed\\n");
    }

cleanup:
    if (sensor_cert) X509_free(sensor_cert);
    if (omnivision_ca_cert) X509_free(omnivision_ca_cert);
    return ret;
}

/**
 * @brief LEGACY FUNCTION - Verifies sensor certificate from file using hardcoded OmniVision global certificate
 * 
 * This function is provided for file-based testing. Production code should use
 * fch_verify_sensor_certificate_from_buffer() which accepts the hex buffer directly.
 * 
 * Uses the hardcoded OmniVision global certificate as per security_fch.rst requirement:
 * "OmniVision global public key is hardcoded in the ECU software"
 * 
 * @param sensor_cert_path   Path to sensor certificate file (from sensor)
 *                           - Format: DER or PEM
 *                           - Example: "sensor_cert.der"
 * 
 * @return 0 on success (signature valid), non-zero on failure
 */
int fch_verify_sensor_certificate(const char *sensor_cert_path) {
    int ret = 1;
    X509 *sensor_cert = NULL;
    X509 *omnivision_ca_cert = NULL;
    EVP_PKEY *ca_pubkey = NULL;

    printf("[FCH] Loading sensor certificate: %s\n", sensor_cert_path);
    sensor_cert = load_x509_certificate_from_file(sensor_cert_path);
    if (!sensor_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load sensor certificate\n");
        goto cleanup;
    }

    printf("[FCH] Loading hardcoded OmniVision global CA certificate\n");
    omnivision_ca_cert = load_x509_certificate_from_pem_string(OMNIVISION_GLOBAL_CERT_PEM);
    if (!omnivision_ca_cert) {
        fprintf(stderr, "[FCH ERROR] Failed to load hardcoded OmniVision CA certificate\n");
        goto cleanup;
    }

    // Verify sensor certificate signature using HSM hardware (only)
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
        // PRODUCTION MODE: Uses hardcoded OmniVision global certificate
        printf("=== FCH Certificate Verification (Production Mode - File-based) ===\\n");
        printf("Sensor cert: %s\\n", argv[1]);
        printf("OmniVision global cert: HARDCODED in firmware\\n");
        printf("Verification method: HSM Hardware-Accelerated\\n\\n");
        ret = fch_verify_sensor_certificate(argv[1]);
        
        // Cleanup HSM
        hb_st_key_deinit();
#ifdef __linux__
        if (hsm_engine) free_hsm_engine(hsm_engine);
#endif
        return ret;
    } 
    else if (argc == 3 && strcmp(argv[1], "-buffer") == 0) {
        // PRODUCTION MODE (BUFFER): Uses hex buffer from sensor OTP
        printf("=== FCH Certificate Verification (Production Mode - Buffer-based) ===\\n");
        const char *hex_cert = argv[2];
        size_t hex_len = strlen(hex_cert);
        printf("Sensor cert hex buffer: %zu characters\\n", hex_len);
        printf("OmniVision global cert: HARDCODED in firmware\\n");
        printf("Verification method: HSM Hardware-Accelerated\\n\\n");
        ret = fch_verify_sensor_certificate_from_buffer(hex_cert, hex_len);
        
        // Cleanup HSM
        hb_st_key_deinit();
#ifdef __linux__
        if (hsm_engine) free_hsm_engine(hsm_engine);
#endif
        return ret;
    }
    else if (argc == 3) {
        // TEST MODE: Both cert paths explicitly provided (for testing only)
        printf("=== FCH Certificate Verification (Test Mode - File-based) ===\\n");
        printf("Sensor cert: %s\\n", argv[1]);
        printf("OmniVision global cert: %s (from file)\\n", argv[2]);
        printf("Verification method: HSM Hardware-Accelerated\\n\\n");
        ret = fch_verify_x509_signature(argv[1], argv[2]);
        
        // Cleanup HSM
        hb_st_key_deinit();
#ifdef __linux__
        if (hsm_engine) free_hsm_engine(hsm_engine);
#endif
        return ret;
    } 
    else {
        printf("Usage:\\n");
        printf("  %s <sensor_cert.txt|.der>                      (PRODUCTION: uses hardcoded OmniVision cert)\\n", argv[0]);
        printf("  %s -buffer <hex_string>                        (PRODUCTION: buffer-based, hex cert from OTP)\\n", argv[0]);
        printf("  %s <sensor_cert.txt|.der> <x8d_ovt_global.cer> (TEST: explicit file paths)\\n", argv[0]);
        printf("\\nSupported sensor certificate formats:\\n");
        printf("  - HEX buffer: Hex string like '308201A2...' (from sensor OTP memory)\\n");
        printf("  - HEX text (.txt): Hex string file (auto-converted)\\n");
        printf("  - DER binary (.der): Raw ASN.1 binary\\n");
        printf("  - PEM text (.pem): Base64 with BEGIN/END markers\\n");
        printf("\\nProduction mode uses hardcoded OmniVision global certificate as per security requirements.\\n");
        printf("\\nExample (buffer-based, recommended for production):\\n");
        printf("  %s -buffer 308201A2304D02010002204E...\\n", argv[0]);
        return 1;
    }
}
#endif
