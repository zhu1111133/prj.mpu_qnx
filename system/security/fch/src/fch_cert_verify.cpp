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
static const char* const OMNIVISION_GLOBAL_CERT_PEM = 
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
    if (bio == nullptr) {
        fprintf(stderr, "[FCH ERROR] Failed to create BIO for public key export\n");
        return -1;
    }
    /* X509_get_pubkey increments refcount — caller must free via EVP_PKEY_free */
    EVP_PKEY *pub = X509_get_pubkey(cert);
    if (PEM_write_bio_PUBKEY(bio, pub) == 0) {
        fprintf(stderr, "[FCH ERROR] Failed to write public key to PEM\n");
        EVP_PKEY_free(pub);
        BIO_free(bio);
        return -1;
    }
    EVP_PKEY_free(pub);
    char *data = nullptr;
    long len = BIO_get_mem_data(bio, &data);
    *pem_pubkey = static_cast<char *>(malloc(static_cast<size_t>(len) + 1U));
    if (*pem_pubkey == nullptr) {
        fprintf(stderr, "[FCH ERROR] Failed to allocate memory for PEM public key\n");
        BIO_free(bio);
        return -1;
    }
    memcpy(*pem_pubkey, data, static_cast<size_t>(len));
    (*pem_pubkey)[len] = '\0';
    *pem_len = static_cast<int>(len) + 1;
    BIO_free(bio);
    return 0;
}

static int invalidate_hsm_key(key_serial_t keyid) {
    /* On QNX there is no in-library key-deletion API.
     * On non-QNX (test/development) builds the kernel keyring entry expires
     * with the process; hb_st_key_delete() takes a key_name string, not a
     * serial, so it cannot be used here.  Mark unused on both paths. */
    (void)keyid;
    return 0;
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
    size_t der_len = hex_len / 2U;

    unsigned char *der_data = static_cast<unsigned char *>(malloc(der_len));
    if (der_data == nullptr) {
        fprintf(stderr, "Failed to allocate memory for DER conversion\n");
        return nullptr;
    }

    size_t j = 0U;
    for (size_t i = 0U; i < hex_len; i++) {
        /* Cast to unsigned char before isspace/isxdigit — required by CERT INT07-CPP
         * to avoid undefined behaviour when char is signed and value is negative */
        unsigned char uc = static_cast<unsigned char>(hex_string[i]);
        // Skip whitespace
        if (isspace(uc) != 0) { continue; }

        // Convert hex pairs to bytes
        if ((i + 1U) < hex_len
            && (isxdigit(uc) != 0)
            && (isxdigit(static_cast<unsigned char>(hex_string[i + 1U])) != 0)) {
            char hex_pair[3] = {hex_string[i], hex_string[i + 1U], '\0'};
            der_data[j++] = static_cast<unsigned char>(strtol(hex_pair, nullptr, 16));
            i++;  // Skip next character
        }
    }

    *out_len = j;
    return der_data;
}

// Helper function to load X.509 certificate from hex buffer
static X509* load_x509_certificate_from_hex_buffer(const char *hex_string, size_t hex_len) {
    if ((hex_string == nullptr) || (hex_len == 0U)) {
        fprintf(stderr, "[FCH ERROR] Invalid hex buffer (NULL or zero length)\n");
        return nullptr;
    }

    // Convert hex to DER
    size_t der_len = 0U;
    unsigned char *der_data = hex_to_der(hex_string, &der_len);

    if (der_data == nullptr) {
        fprintf(stderr, "[FCH ERROR] Failed to convert hex buffer to DER\n");
        return nullptr;
    }

    fprintf(stdout, "[FCH] Converted %zu bytes from hex to DER\n", der_len);

    // Validate certificate size — OmniVision X.509 certificates are ≤344 bytes
    static const size_t FCH_MAX_CERT_DER_BYTES = 344U;
    if (der_len > FCH_MAX_CERT_DER_BYTES) {
        fprintf(stdout, "[FCH WARNING] Certificate size (%zu bytes) exceeds %zu bytes!\n",
                der_len, FCH_MAX_CERT_DER_BYTES);
    }

    // Parse DER data — d2i_X509 length parameter is signed long (OpenSSL API)
    const unsigned char *p = der_data;
    X509 *cert = d2i_X509(nullptr, &p, static_cast<long>(der_len));
    free(der_data);

    if (cert == nullptr) {
        fprintf(stderr, "[FCH ERROR] Failed to parse DER certificate from buffer\n");
        ERR_print_errors_fp(stderr);
    }

    return cert;
}

// Helper function to load X.509 certificate from PEM string
static X509* load_x509_certificate_from_pem_string(const char *pem_string) {
    BIO *bio = BIO_new_mem_buf(pem_string, -1);
    if (bio == nullptr) {
        fprintf(stderr, "Failed to create BIO for hardcoded certificate\n");
        return nullptr;
    }

    X509 *cert = PEM_read_bio_X509(bio, nullptr, nullptr, nullptr);
    if (cert == nullptr) {
        fprintf(stderr, "Failed to parse hardcoded PEM certificate\n");
        ERR_print_errors_fp(stderr);
    }

    BIO_free(bio);
    return cert;
}

// HSM-based certificate signature verification
static int verify_cert_signature_with_hsm(X509 *sensor_cert, X509 *ca_cert) {
    int ret;
    char *pubkey_pem_buffer = nullptr;
    int pubkey_pem_len;
    key_serial_t keyid = -1;
    hb_key_meta_data *key_meta_data = nullptr;
    EVP_PKEY *ca_pubkey = nullptr;
    unsigned char *sig = nullptr;
    size_t sig_len = 0U;
    unsigned char *tbs_cert = nullptr;
    int tbs_len;
    hb_key_type key_type;
    int keysize;
    uint32_t hsm_algo;

    fprintf(stdout, "[FCH] Extracting public key from OmniVision CA certificate...\n");
    // Get CA public key to determine ECDSA curve
    ca_pubkey = X509_get_pubkey(ca_cert);
    if (ca_pubkey == nullptr) {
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
    fprintf(stdout, "[FCH] OmniVision ECDSA P-256 certificate\n");
    // Extract PEM public key from CA certificate
    ret = read_pem_pubkey_from_cert(ca_cert, &pubkey_pem_buffer, &pubkey_pem_len);
    EVP_PKEY_free(ca_pubkey);
    if (ret) {
        fprintf(stderr, "[FCH ERROR] Failed to extract public key from CA cert\n");
        return -1;
    }
    fprintf(stdout, "[FCH] Importing OmniVision public key to HSM...\n");
    // Import PEM public key to HSM
    key_meta_data = static_cast<hb_key_meta_data *>(
        malloc(sizeof(hb_key_meta_data) + static_cast<size_t>(pubkey_pem_len)));
    if (key_meta_data == nullptr) {
        fprintf(stderr, "[FCH ERROR] Memory allocation failed\n");
        free(pubkey_pem_buffer);
        return -1;
    }
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + static_cast<size_t>(pubkey_pem_len));
    key_meta_data->version     = 0xbadbeefU;
    key_meta_data->key_src     = 0U;
    key_meta_data->export_type = 0U;
    key_meta_data->key_st_type = 0U;  // Plaintext key
    key_meta_data->key_type    = key_type;
    key_meta_data->keysize     = keysize;
    key_meta_data->keydata_len = pubkey_pem_len;
    key_meta_data->digest_len  = 0U;
    memcpy(key_meta_data->payload, pubkey_pem_buffer, static_cast<size_t>(pubkey_pem_len));
    keyid = hb_st_key_import(nullptr, key_meta_data);
    if (keyid < 0) {
        fprintf(stderr, "[FCH ERROR] Failed to import public key to HSM\n");
        free(pubkey_pem_buffer);
        free(key_meta_data);
        return -1;
    }
    fprintf(stdout, "[FCH] Imported key to HSM with key ID: %ld\n", keyid);
    free(pubkey_pem_buffer);
    free(key_meta_data);
    // Get sensor certificate signature
    const ASN1_BIT_STRING *sig_asn1;
    /* sig_alg not needed — pass nullptr to avoid unused-variable warning */
    X509_get0_signature(&sig_asn1, nullptr, sensor_cert);
    if ((sig_asn1 == nullptr) || (sig_asn1->data == nullptr)) {
        fprintf(stderr, "[FCH ERROR] Failed to extract signature from sensor certificate\n");
        invalidate_hsm_key(keyid);
        return -1;
    }
    sig = sig_asn1->data;
    /* sig_asn1->length is int (OpenSSL API) — cast to size_t after range check above */
    sig_len = static_cast<size_t>(sig_asn1->length);
    // Get TBS (To Be Signed) certificate data
    tbs_cert = nullptr;
    tbs_len = i2d_re_X509_tbs(sensor_cert, &tbs_cert);
    if ((tbs_len < 0) || (tbs_cert == nullptr)) {
        fprintf(stderr, "[FCH ERROR] Failed to extract TBS certificate\n");
        invalidate_hsm_key(keyid);
        return -1;
    }
    fprintf(stdout, "[FCH] Verifying signature using HSM...\n");
    ret = ecdsa_verify_hsm_crypto(hsm_algo,
                                   tbs_cert, static_cast<size_t>(tbs_len),
                                   reinterpret_cast<uint8_t *>(&keyid), sizeof(keyid),
                                   sig, sig_len);
    if (ret != 0) {
        fprintf(stderr, "[FCH ERROR] HSM ECDSA verification FAILED\n");
        OPENSSL_free(tbs_cert);
        invalidate_hsm_key(keyid);
        return -1;
    }
    fprintf(stdout, "[FCH SUCCESS] HSM signature verification PASSED\n");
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
    fprintf(stdout, "[FCH] Loading sensor certificate from hex buffer (%zu chars)\n", cert_hex_len);
    X509 *sensor_cert = load_x509_certificate_from_hex_buffer(sensor_cert_hex, cert_hex_len);
    if (sensor_cert == nullptr) {
        fprintf(stderr, "[FCH ERROR] Failed to load sensor certificate from hex buffer\n");
        return 1;
    }

    fprintf(stdout, "[FCH] Loading hardcoded OmniVision global CA certificate\n");
    X509 *omnivision_ca_cert = load_x509_certificate_from_pem_string(OMNIVISION_GLOBAL_CERT_PEM);
    if (omnivision_ca_cert == nullptr) {
        fprintf(stderr, "[FCH ERROR] Failed to load hardcoded OmniVision CA certificate\n");
        X509_free(sensor_cert);
        return 1;
    }

    // Verify sensor certificate signature using HSM
    fprintf(stdout, "[FCH] Verifying sensor certificate signature with hardcoded OmniVision global key (HSM)...\n");
    int ret = verify_cert_signature_with_hsm(sensor_cert, omnivision_ca_cert);
    if (ret == 0) {
        fprintf(stdout, "[FCH SUCCESS] Sensor certificate verified using HSM\n");
    } else {
        fprintf(stderr, "[FCH ERROR] HSM certificate verification failed\n");
    }

    X509_free(sensor_cert);
    X509_free(omnivision_ca_cert);
    return ret;
}

// Example usage and test program
#ifdef TEST_FCH_CERT_VERIFY
int main(int argc, char *argv[]) {
    int ret;
    
    // Initialize HSM key manager
    ret = hb_st_key_init(nullptr, nullptr);
    if (ret != 0) {
        fprintf(stderr, "[FCH ERROR] Failed to initialize HSM key manager\n");
        return -1;
    }

    if (argc == 2) {
        const char *hex_cert = argv[1];
        size_t hex_len = strlen(hex_cert);
        fprintf(stdout, "=== FCH Certificate Verification ===\n");
        fprintf(stdout, "Sensor cert hex buffer: %zu characters\n", hex_len);
        fprintf(stdout, "OmniVision global cert: HARDCODED in firmware\n");
        fprintf(stdout, "Verification method: HSM\n\n");
        ret = fch_verify_sensor_certificate_from_buffer(hex_cert, hex_len);
        hb_st_key_deinit();
        return ret;
    } else {
        fprintf(stdout, "Usage: %s <hex_cert_string>\n", argv[0]);
        fprintf(stdout, "  <hex_cert_string>  Hex-encoded sensor X.509 certificate from OTP (e.g., '308201A2...')\n");
        return 1;
    }
}
#endif
