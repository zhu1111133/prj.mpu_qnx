#include <string>
#include <iostream>
#include <sstream>
#include <memory>
#include <vector>
#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/pem.h>
#include <openssl/bio.h>
#include <openssl/param_build.h>
#include <openssl/core_names.h>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <hb_st_key_manager.h>
#include <hsm_crypto_interface.h>
#include "security_otacontainer_signatureverify.hpp"
 
#define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */
 
// PRQA S 2442, 5003, 5225, 4283, 4741, 3803, 5017 EOF
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 5225 # QNX can handle dynamic memory allocation
// 4283 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 4741 # OpenSSL APIs require explicit error handling and cleanup, which is implemented correctly in this code
// 3803 # Considered for deinitialization and cleanup
// 5017 # memcpy required for raw byte copy into flexible array member payload and memset for secure zeroing of sensitive data
namespace bosch {
namespace bsw {
namespace otaclient {
 
constexpr uint8_t rootPubKey[178] = {0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x50, 0x55, 0x42,
        0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A, 0x4D, 0x46, 0x6B, 0x77, 0x45,
        0x77, 0x59, 0x48, 0x4B, 0x6F, 0x5A, 0x49, 0x7A, 0x6A, 0x30, 0x43, 0x41, 0x51, 0x59, 0x49, 0x4B, 0x6F, 0x5A, 0x49,
         0x7A, 0x6A, 0x30, 0x44, 0x41, 0x51, 0x63, 0x44, 0x51, 0x67, 0x41, 0x45, 0x50, 0x67, 0x73, 0x31, 0x39, 0x5A, 0x71,
          0x6E, 0x2F, 0x35, 0x33, 0x66, 0x2B, 0x45, 0x78, 0x53, 0x37, 0x65, 0x64, 0x53, 0x31, 0x4E, 0x5A, 0x4B, 0x71, 0x67,
           0x59, 0x58, 0x0A, 0x7A, 0x4C, 0x74, 0x4E, 0x37, 0x59, 0x63, 0x2F, 0x6D, 0x2B, 0x6A, 0x4B, 0x73, 0x58, 0x6F, 0x35,
            0x77, 0x71, 0x57, 0x52, 0x72, 0x66, 0x4D, 0x42, 0x48, 0x32, 0x4B, 0x6F, 0x6A, 0x44, 0x45, 0x4D, 0x7A, 0x45, 0x57,
            0x55, 0x68, 0x74, 0x64, 0x67, 0x58, 0x2F, 0x34, 0x47, 0x2F, 0x66, 0x66, 0x4E, 0x56, 0x6D, 0x30, 0x38, 0x76, 0x6C,
            0x2F, 0x54, 0x63, 0x77, 0x3D, 0x3D, 0x0A, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x45, 0x4E, 0x44, 0x20, 0x50, 0x55, 0x42,
            0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A};
 
// Function to convert 65-byte raw ECDSA public key to PEM format
// PRQA S 6005 ++
// 6005 # High execution path count is inherent to the deterministic parsing logic of this function.
std::vector<uint8_t> convert_raw_ecdsa_to_pem(ComponentParameterRef& m_paraRef,
                                              const std::vector<uint8_t>& raw_key_65bytes) {
    // PRQA S 6005 --                                            
    std::vector<uint8_t> pem_vector;
   
    // Validate input
    if (raw_key_65bytes.size() != 65) {
        Log_Debug(m_paraRef.log) << "Invalid raw key size: " << raw_key_65bytes.size() << ", expected 65 bytes\n";
        return pem_vector;
    }
   
    // Verify it's uncompressed format (first byte should be 0x04)
    if (raw_key_65bytes[0] != 0x04) {
        Log_Debug(m_paraRef.log) << "Invalid public key format, expected uncompressed (0x04), got: 0x"
                  << std::hex << static_cast<uint8_t>(raw_key_65bytes[0]) << std::dec << "\n";
        return pem_vector;
    }
   
    // Build OSSL_PARAM array for EC public key using OpenSSL 3.0 API
    OSSL_PARAM_BLD * const param_bld = OSSL_PARAM_BLD_new();
    if (!param_bld) {
        Log_Debug(m_paraRef.log) << "Failed to create OSSL_PARAM_BLD\n";
        return pem_vector;
    }
   
    // Set the curve name (secp256r1 / prime256v1)
    if (OSSL_PARAM_BLD_push_utf8_string(param_bld, OSSL_PKEY_PARAM_GROUP_NAME,
                                         "prime256v1", 0) == 0) {
        Log_Debug(m_paraRef.log) << "Failed to set curve name\n";
        OSSL_PARAM_BLD_free(param_bld);
        return pem_vector;
    }
   
    // Set the public key as uncompressed octet string (65 bytes with 0x04 prefix)
    if (OSSL_PARAM_BLD_push_octet_string(param_bld, OSSL_PKEY_PARAM_PUB_KEY,
                                          raw_key_65bytes.data(), raw_key_65bytes.size()) == 0) {
        Log_Debug(m_paraRef.log) << "Failed to set public key data\n";
        OSSL_PARAM_BLD_free(param_bld);
        return pem_vector;
    }
   
    OSSL_PARAM * const params = OSSL_PARAM_BLD_to_param(param_bld);
    OSSL_PARAM_BLD_free(param_bld);
    if (!params) {
        Log_Debug(m_paraRef.log) << "Failed to build OSSL_PARAM\n";
        return pem_vector;
    }
   
    // Create EVP_PKEY from parameters using EVP_PKEY_fromdata
    EVP_PKEY_CTX * const pkey_ctx = EVP_PKEY_CTX_new_from_name(nullptr, "EC", nullptr);
    if (!pkey_ctx) {
        Log_Debug(m_paraRef.log) << "Failed to create EVP_PKEY_CTX\n";
        OSSL_PARAM_free(params);
        return pem_vector;
    }
   
    if (EVP_PKEY_fromdata_init(pkey_ctx) <= 0) {
        Log_Debug(m_paraRef.log) << "Failed to init EVP_PKEY_fromdata\n";
        EVP_PKEY_CTX_free(pkey_ctx);
        OSSL_PARAM_free(params);
        return pem_vector;
    }
   
    EVP_PKEY *pkey = nullptr;
    // PRQA S 3008 ++
    // 3008 # EVP_PKEY_PUBLIC_KEY is signed integer constant required by OpenSSL API, safe to use as is
    if (EVP_PKEY_fromdata(pkey_ctx, &pkey, EVP_PKEY_PUBLIC_KEY, params) <= 0) {
        // PRQA S 3008 --
        Log_Debug(m_paraRef.log) << "Failed to create EVP_PKEY from data\n";
        EVP_PKEY_CTX_free(pkey_ctx);
        OSSL_PARAM_free(params);
        return pem_vector;
    }
   
    EVP_PKEY_CTX_free(pkey_ctx);
    OSSL_PARAM_free(params);
   
    // Verify the key is valid by checking key parameters
    EVP_PKEY_CTX * const check_ctx = EVP_PKEY_CTX_new(pkey, nullptr);
    if (!check_ctx) {
        Log_Debug(m_paraRef.log) << "Failed to create check context\n";
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    if (EVP_PKEY_public_check(check_ctx) <= 0) {
        Log_Debug(m_paraRef.log) << "Invalid EC key\n";
        EVP_PKEY_CTX_free(check_ctx);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
    EVP_PKEY_CTX_free(check_ctx);
   
    // Convert EVP_PKEY to PEM format
    BIO * const bio = BIO_new(BIO_s_mem());
    if (!bio) {
        Log_Debug(m_paraRef.log) << "Error creating BIO\n";
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    if (PEM_write_bio_PUBKEY(bio, pkey) == 0) {
        Log_Debug(m_paraRef.log) << "Error writing pkey to PEM\n";
        BIO_free(bio);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    // Get PEM data from BIO
    char *pem_data = nullptr;
    const long pem_len = BIO_get_mem_data(bio, &pem_data); // PRQA S 3030, 2427, 3080 # safe usage as its freed by BIO_free and we don't modify it
    if (pem_len <= 0 || !pem_data) {
        Log_Debug(m_paraRef.log) << "Failed to get PEM data from BIO\n";
        BIO_free(bio);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    // Copy PEM data to vector
    pem_vector.assign(pem_data, pem_data + pem_len); // PRQA S 3705 # pem_data is valid and contains pem_len bytes, safe to copy into vector
   
    // Cleanup
    BIO_free(bio);
    EVP_PKEY_free(pkey);
   
    Log_Debug(m_paraRef.log) << "Successfully converted raw ECDSA key to PEM format ("
              << pem_vector.size() << " bytes)\n";
   
    return pem_vector;
}
 
std::vector<uint8_t> read_file_data(ComponentParameterRef &m_paraRef, const std::string &file_path)
{
    std::vector<uint8_t> buffer;
 
    std::ifstream fp(file_path, std::ios::binary);
    if (!fp.is_open()) {
        Log_Debug(m_paraRef.log) << "Cannot open file: " << file_path << " (check if file exists and is readable)" << std::endl;
        return buffer;
    }
 
    // Get file size with error checking
    fp.seekg(0, std::ios::end);
    if (!fp.good()) {
        Log_Debug(m_paraRef.log) << "Failed to seek to end of file: " << file_path << std::endl;
        return buffer;
    }
 
    const std::streampos file_size = fp.tellg();
    if (file_size < 0) {
        Log_Debug(m_paraRef.log) << "Failed to get file size: " << file_path << std::endl;
        return buffer;
    }
 
    // Handle zero-size files explicitly
    if (file_size == 0) {
        Log_Debug(m_paraRef.log) << "File is empty: " << file_path << std::endl;
        return buffer; // Return empty vector for empty files
    }
 
    fp.seekg(0, std::ios::beg);
    if (!fp.good()) {
        Log_Debug(m_paraRef.log) << "Failed to seek to start of file: " << file_path << std::endl;
        return buffer;
    }
 
    buffer.resize(static_cast<size_t>(file_size));
    fp.read(reinterpret_cast<char*>(buffer.data()), file_size); // PRQA S 3030 1 # std::ifstream::read requires char* but we use uint8_t for binary data - safe cast
    const std::streamsize bytes_read = fp.gcount();
 
    if (bytes_read != file_size) {
        Log_Debug(m_paraRef.log) << "Warning: Expected " << file_size << " bytes, read " << bytes_read << " bytes from " << file_path << std::endl;
    }
 
    buffer.resize(static_cast<size_t>(bytes_read)); // Resize to actual bytes read
    return buffer;
}
 
EcdsaVerifyResult hsm_engine_pkey_ecdsa_verify(ComponentParameterRef& m_paraRef, const uint8_t *sig, size_t siglen,
                                   const uint8_t *tbs, size_t tbslen,
                                   const uint8_t *key, size_t keylen,
                                   const char* key_path,
                                   const char* key_name) {
    // Validate input parameters
    if (!sig || !tbs || !key || siglen == 0 || tbslen == 0 || keylen == 0) {
        Log_Debug(m_paraRef.log)  << "ECDSA verify: Invalid parameters\n";
        return EcdsaVerifyResult::E_INVALID_PARAMETERS;
    }
   
    // Import the public key into HSM and get key ID
    int64_t key_id = -1;
    int64_t hb_res = HBST_OK;
    hb_key_meta_data *key_meta_data = nullptr;
   
    // Initialize secure storage
    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_init failed with code 0x" << std::hex << hb_res << "\n";
        return EcdsaVerifyResult::E_KEY_INIT_FAIL;
    }
   
    // Step 1: Store the key first
    key_meta_data = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + keylen)); // PRQA S 4874, 5259, 3120 # zero size check is done above with keylen == 0 guard
    if (key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to allocate memory for key metadata\n";
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_INIT_FAIL;
    }
   
    // Setup key metadata for ECDSA public key storage
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0;  // Plain key
    key_meta_data->key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
    key_meta_data->keysize = 256;  // P256 curve
    key_meta_data->keydata_len = static_cast<uint32_t>(keylen);
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = 0;  // RPMB
   
    // Copy key data to metadata
    memcpy(&key_meta_data->payload[0], key, keylen);// PRQA S 2840,2849, 4884  # Caller guarantees key buffer contains keylen bytes (PEM/raw key data)
   
    // Store the key
    hb_res = hb_st_key_store(&key_path[0], key_meta_data);
    if (hb_res < 0) {
        Log_Debug(m_paraRef.log) << "Failed to store ECDSA key, error code: 0x" << std::hex << hb_res << "\n";
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_STORE_FAIL;
    }
   
    // Step 2: Import the stored key using the same metadata structure
    // Import key and get key ID
    key_id = hb_st_keydesc_import(&key_path[0], key_meta_data, &key_name[0]);
   
    if (key_id < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import ECDSA key, error code: 0x" << std::hex << key_id << "\n";
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_IMPORT_FAIL;
    }
   
    Log_Debug(m_paraRef.log) << "Successfully imported ECDSA key with ID: " << std::dec << key_id << "\n";
   
    // Step 3: Use the key ID for verification
    hb_akcipher_config akcipher_config{};
    struct hb_akcipher_params akcipher_param{};
    struct hb_crypto_st context{};
    TEEC_Result ret = TEEC_ERROR_BUSY; // PRQA S 3604 # defined by optee
 
    memset(&akcipher_config, 0, sizeof(hb_akcipher_config)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
   
    // Use the key ID instead of raw key data
    akcipher_config.key = reinterpret_cast<uint8_t*>(&key_id); // PRQA S 3030 # expects uint8_t* for key, but we use int64_t key_id - safe cast
    akcipher_config.keylen = static_cast<uint32_t>(sizeof(key_id));
    akcipher_config.mode = EN_MODE_VERIFY;
    akcipher_config.algo = TA_ALGO_ECDSA_P256;
   
    ret = hb_akcipher_init(&context, &akcipher_config);
    if (ret != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log)  << "ECDSA P256 init fail with error code 0x" << std::hex << ret << "\n";
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(&key_path[0], key_meta_data);
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_AKCIPHER_INIT_FAIL;
    }
 
    memset(&akcipher_param, 0, sizeof(hb_akcipher_params)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    akcipher_param.algo = TA_ALGO_ECDSA_P256;
   
    Log_Debug(m_paraRef.log)  << "hb_akcipher_verify\n";
    ret = hb_akcipher_verify(&context, &akcipher_param, tbs, tbslen, sig, siglen);
   
    // Always cleanup resources
    hb_akcipher_destroy(&context);
   
    // Cleanup key like in test.cpp
    hb_st_key_invalidate(key_id);
    hb_st_key_delete(&key_path[0], key_meta_data);
   
    free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on success path as well
    hb_st_key_deinit();
   
    if (ret == TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log)  << "ECDSA P256 verify success\n";
        return EcdsaVerifyResult::E_SUCCESS;
    }
    else {
        Log_Debug(m_paraRef.log)  << "ECDSA P256 verify fail with error code 0x" << std::hex << ret << "\n";
        return EcdsaVerifyResult::E_VERIFY_FAIL;
    }
}
 
// Unified function that can handle both file path and array data
// For file: pass file_path, leave arrayData=nullptr (default)
// For array: pass empty string for file_path, set arrayData and arraySize
// PRQA S 2642, 6005 ++
// 2642, 6005 # Default parameters used for optional array processing mode
uint8_t calculateHash(ComponentParameterRef& m_paraRef, const std::string &file_path, const EVP_MD *hashFunction,
                      std::vector<uint8_t> &hash_str,
                      const uint8_t* arrayData = nullptr,
                      size_t arraySize = 0) {
    // PRQA S 2642, 6005 --
    uint8_t rv = 1;
   
    // Input validation
    if (hashFunction == nullptr) {
        Log_Debug(m_paraRef.log)  << "Invalid hash function parameter\n";
        return rv;
    }
   
    unsigned int hashLength = EVP_MD_size(hashFunction); // PRQA S 2427, 3000 # fundamental type is used as needed by openssl API
    if (hashLength <= 0) {
        Log_Debug(m_paraRef.log)  << "Invalid hash length from hash function\n";
        return rv;
    }
   
    hash_str.resize(hashLength);
   
    const bool isFileMode = (arrayData == nullptr);
   
    // Validate mode consistency
    if (!isFileMode && arraySize == 0) {
        Log_Debug(m_paraRef.log)  << "Array mode requires non-zero array size\n";
        return rv;
    }
    if (isFileMode && file_path.empty()) {
        Log_Debug(m_paraRef.log)  << "File mode requires non-empty file path\n";
        return rv;
    }
    const auto startTime = std::chrono::steady_clock::now();
   
    EVP_MD_CTX * const ctx = EVP_MD_CTX_new();
    if (ctx == nullptr) {
        Log_Debug(m_paraRef.log)  << "Create ctx failed\n";
        return rv;
    }
   
    if (EVP_DigestInit_ex(ctx, hashFunction, nullptr) != 1) {
        Log_Debug(m_paraRef.log)  << "Failed to do EVP_DigestInit_ex.\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
   
    if (isFileMode) {
        // File processing mode - retain all original logic
        const char *temp_file_path = file_path.c_str();
        if (access(temp_file_path, F_OK) == -1) {
            Log_Debug(m_paraRef.log)  << "File " << temp_file_path << "does not exist\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
       
        std::ifstream file{temp_file_path, std::ios::binary};
        if (!(file.is_open())) {
            Log_Debug(m_paraRef.log)  << "Open file" << file_path.c_str() << "failed\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        } else {
            Log_Debug(m_paraRef.log)  << "Open file" << file_path.c_str() << "success\n";
        }
       
        const size_t bufferSize{FILE_BUFFER_SIZE};
        std::vector<char> buffer(bufferSize);
        while (file.read(buffer.data(), bufferSize)) {
            if (EVP_DigestUpdate(ctx, buffer.data(), bufferSize) != 1) {
                Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
                file.close();
                EVP_MD_CTX_free(ctx);
                return rv;
            }
        }
       
        // Capture gcount() immediately after read loop to avoid accessing partially initialized object
        const std::streamsize remainingBytes = file.gcount(); //PRQA S 2976 # gcount() is valid after read loop, captures remaining bytes for final hash update
       
        if (!file.eof()) {
            Log_Debug(m_paraRef.log)  << "Failed to read file.\n";
            file.close();
            EVP_MD_CTX_free(ctx);
            return rv;
        }
       
        if (remainingBytes > 0) {
            if (EVP_DigestUpdate(ctx, buffer.data(), remainingBytes) != 1) { // PRQA S 3000 # buffer is valid and contains remainingBytes of data from last read
                Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
                file.close();
                EVP_MD_CTX_free(ctx);
                return rv;
            }
        }
        file.close();
    } else {
        // Array processing mode
        if (arraySize == 0 || arrayData == nullptr) {
            Log_Debug(m_paraRef.log)  << "Invalid array data or size\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
       
        Log_Debug(m_paraRef.log)  << "Processing array data of size " << arraySize << " bytes\n";
        if (EVP_DigestUpdate(ctx, arrayData, arraySize) != 1) {
            Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
    }
   
    // Finalize hash calculation
    if (EVP_DigestFinal_ex(ctx, hash_str.data(), &hashLength) != 1) {
        Log_Debug(m_paraRef.log)  << "Failed to finalize EVP_DigestFinal_ex.\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
   
    // Validate the returned hash length
    if (hashLength == 0 || hashLength > hash_str.size()) {
        Log_Debug(m_paraRef.log)  << "Invalid hash length returned: " << hashLength
                  << ", expected max: " << hash_str.size() << "\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
   
    const auto endTime = std::chrono::steady_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    Log_Debug(m_paraRef.log)  << "Time taken:" << std::dec << duration.count()
              << " milliseconds\n";
   
    EVP_MD_CTX_free(ctx);
    rv = 0;
    return rv;
}
 
 
SignatureVerifyResult Otacontainer_Signature_Verify(ComponentParameterRef & m_paraRef,
                         const std::string& package_file_path,
                         const std::string& ecdsa_file_path) {
   // m_paraRef =m_paraRef1;
    // Input validation
    if (package_file_path.empty() || ecdsa_file_path.empty()) {
        Log_Debug(m_paraRef.log)  << "Invalid file paths provided\n";
        return SignatureVerifyResult::E_INVALID_FILE_PATHS;
    }
 
    constexpr char root_key_path[] = "/storage/secure/temp_ecdsa_root_verify_key";
    constexpr char root_key_name[] = "temp_ecdsa_root_verify_key";
    constexpr char user_key_path[] = "/storage/secure/temp_ecdsa_user_verify_key";
    constexpr char user_key_name[] = "temp_ecdsa_user_verify_key";
 
    const std::vector<uint8_t> ecdsa_hex = read_file_data(m_paraRef, ecdsa_file_path);
   
    // Check if file reading failed
    if (ecdsa_hex.empty()) {
        Log_Debug(m_paraRef.log)  << "Failed to read ECDSA file or file is empty\n";
        return SignatureVerifyResult::E_ECDSA_FILE_READ_FAIL;
    }
   
   
    if (ecdsa_hex.size() != ECDSA_TOTAL_SIZE) {
        Log_Debug(m_paraRef.log)  << "ECDSA data size mismatch (" << ecdsa_hex.size()
                  << " bytes). Required: " << ECDSA_TOTAL_SIZE << " bytes\n";
        return SignatureVerifyResult::E_ECDSA_DATA_MISMATCH;
    }
   
    // Step 1: Extract certificate signature (bytes 223-286) 64 bytes
    std::vector<uint8_t> cert_signature_buffer;
    cert_signature_buffer.assign(ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET,
                               ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET + CERT_SIGNATURE_SIZE);
   
    // Print the extracted certificate signature
    Log_Debug(m_paraRef.log) << "Extracted certificate signature (" << cert_signature_buffer.size() << " bytes): ";
   
    // Step 2: Extract user certificate without signature (bytes 5-220)
    std::vector<uint8_t> user_cert_buffer;
    user_cert_buffer.assign(ecdsa_hex.begin() + E_CONST_VALUE_FIVE, ecdsa_hex.end() - CERT_SIGNATURE_SIZE - E_CONST_VALUE_THREE - CERT_SIGNATURE_SIZE);
   
    // Print the extracted user certificate buffer
    Log_Debug(m_paraRef.log) << "Extracted user certificate buffer (" << user_cert_buffer.size() << " bytes): ";
 
    // Step 3: Calculate hash of user certificate without signature
    std::vector<uint8_t> user_cert_hash;
    const uint8_t hash_result = calculateHash(m_paraRef,"", EVP_sha256(), user_cert_hash,
                                       user_cert_buffer.data(), user_cert_buffer.size());
    if (hash_result != 0) {
        Log_Debug(m_paraRef.log)  << "Failed to calculate user certificate hash\n";
        return SignatureVerifyResult::E_USER_CERT_HASH_FAIL;
    }
 
    // Step 4: Verify certificate signature using hardcodedroot public key
    const EcdsaVerifyResult verify_result = hsm_engine_pkey_ecdsa_verify(m_paraRef,
        cert_signature_buffer.data(),
        cert_signature_buffer.size(),
        user_cert_hash.data(),
        user_cert_hash.size(),
        &rootPubKey[0],
        sizeof(rootPubKey),
        &root_key_path[0],
        &root_key_name[0]);
 
    // Step 5: If certificate signature is verified, extract public key and verify container
    if (verify_result == EcdsaVerifyResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log)  << "Certificate signature verification successful, extracting public key\n";
       
        // Extract public key
        std::vector<uint8_t> public_key_buffer;
        public_key_buffer.assign(ecdsa_hex.begin() + PUBLIC_KEY_OFFSET,
                                ecdsa_hex.begin() + PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE);
               
        Log_Debug(m_paraRef.log)  << "Public key extracted successfully, size: " << public_key_buffer.size() << " bytes\n";
       
        // Convert raw 65-byte public key to PEM format
        std::vector<uint8_t> public_key_pem_vector = convert_raw_ecdsa_to_pem(m_paraRef, public_key_buffer);
        if (public_key_pem_vector.empty()) {
            Log_Debug(m_paraRef.log) << "Failed to convert raw public key to PEM format\n";
            return SignatureVerifyResult::E_PUBLIC_KEY_EXTRACTION_FAIL;
        }
       
        // Step 6: Calculate hash of the container/package file
        std::vector<uint8_t> hash_str_container;
        const uint8_t container_hash = calculateHash(m_paraRef,package_file_path, EVP_sha256(), hash_str_container);
        if (container_hash != 0) {
            Log_Debug(m_paraRef.log)  << "Failed to calculate container file hash\n";
            return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
        }
       
        // Step 7: Extract container signature
        std::vector<uint8_t> container_signature_buffer;
        container_signature_buffer.assign(ecdsa_hex.begin() + CONTAINER_SIGNATURE_OFFSET, ecdsa_hex.end());
       
        // Print the extracted container signature
        Log_Debug(m_paraRef.log) << "Extracted container signature (" << container_signature_buffer.size() << " bytes): ";
       
        // Step 8: Verify container signature using extracted public key
        const EcdsaVerifyResult verify_result_container = hsm_engine_pkey_ecdsa_verify(m_paraRef,
            container_signature_buffer.data(),
            container_signature_buffer.size(),
            hash_str_container.data(),
            hash_str_container.size(),
            public_key_pem_vector.data(),
            public_key_pem_vector.size(),
            &user_key_path[0],
            &user_key_name[0]);
 
        if (verify_result_container == EcdsaVerifyResult::E_SUCCESS) {
            Log_Debug(m_paraRef.log)  << "Container signature verification successful\n";
            return SignatureVerifyResult::E_SUCCESS;        
        } else {
            Log_Debug(m_paraRef.log)  << "Container signature verification failed\n";
            return SignatureVerifyResult::E_CONTAINER_SIGNATURE_VERIFY_FAIL;
        }
    } else {
        Log_Debug(m_paraRef.log)  << "Certificate signature verification failed\n";
        return SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    }
}
 
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch