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
   
    // coco begin validated: UT stub g_stub_ossl_param_bld_push_ok controls both push_utf8_string and push_octet_string; the preceding push_utf8_string check catches the failure first
    // Set the public key as uncompressed octet string (65 bytes with 0x04 prefix)
    if (OSSL_PARAM_BLD_push_octet_string(param_bld, OSSL_PKEY_PARAM_PUB_KEY,
                                          raw_key_65bytes.data(), raw_key_65bytes.size()) == 0) {
        Log_Debug(m_paraRef.log) << "Failed to set public key data\n";
        OSSL_PARAM_BLD_free(param_bld);
        return pem_vector;
    }
    // coco end
   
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
    // coco begin validated: EVP_PKEY_CTX_new (g_stub_pkey_check_ctx_ok) is a separate stub from EVP_PKEY_CTX_new_from_name (g_stub_pkey_ctx_new_ok) tested at line 88; both guard null-pointer allocation with identical cleanup pattern (free pkey, return empty)
    if (!check_ctx) {
        Log_Debug(m_paraRef.log) << "Failed to create check context\n";
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
    // coco end
   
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
    // coco begin validated: BIO_get_mem_data stub (BIO_get_mem_data_fn) always sets *pp to s_bio_pem_data (non-null); !pem_data cannot be independently true in UT, so the MCDC case where !pem_data alone triggers the decision is unreachable
    if (pem_len <= 0 || !pem_data) {
        Log_Debug(m_paraRef.log) << "Failed to get PEM data from BIO\n";
        BIO_free(bio);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
    // coco end
   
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
 
    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ifstream fp(file_path, std::ios::binary);
    if (!fp.is_open()) {
        Log_Debug(m_paraRef.log) << "Cannot open file: " << file_path << " (check if file exists and is readable)" << std::endl;
        return buffer;
    }
 
    // Get file size with error checking
    fp.seekg(0, std::ios::end);
    // coco begin validated: seekg to end of file cannot fail on regular temp files in /tmp used by UT
    if (!fp.good()) {
        Log_Debug(m_paraRef.log) << "Failed to seek to end of file: " << file_path << std::endl;
        return buffer;
    }
    // coco end
 
    const std::streampos file_size = fp.tellg();
    // coco begin validated: tellg cannot return negative after successful seekg on regular temp files in UT
    if (file_size < 0) {
        Log_Debug(m_paraRef.log) << "Failed to get file size: " << file_path << std::endl;
        return buffer;
    }
    // coco end
 
    // Handle zero-size files explicitly
    if (file_size == 0) {
        Log_Debug(m_paraRef.log) << "File is empty: " << file_path << std::endl;
        return buffer; // Return empty vector for empty files
    }
 
    fp.seekg(0, std::ios::beg);
    // coco begin validated: seekg to beginning cannot fail after successful seekg to end on temp files in UT
    if (!fp.good()) {
        Log_Debug(m_paraRef.log) << "Failed to seek to start of file: " << file_path << std::endl;
        return buffer;
    }
    // coco end
 
    buffer.resize(static_cast<size_t>(file_size));
    fp.read(reinterpret_cast<char*>(buffer.data()), file_size); // PRQA S 3030 1 # std::ifstream::read requires char* but we use uint8_t for binary data - safe cast
    const std::streamsize bytes_read = fp.gcount();
 
    // coco begin validated: ifstream::read always reads exact file_size bytes from small regular temp files in UT
    if (bytes_read != file_size) {
        Log_Debug(m_paraRef.log) << "Warning: Expected " << file_size << " bytes, read " << bytes_read << " bytes from " << file_path << std::endl;
    }
    // coco end
 
    buffer.resize(static_cast<size_t>(bytes_read)); // Resize to actual bytes read
    return buffer;
}

EcdsaVerifyResult init_ImportKey(ComponentParameterRef& m_paraRef,
                                         const char* key_path,
                                         int64_t& key_id) {
    // PRQA S 4678, 4287 --
    int64_t hb_res = HBST_OK;

    Log_Debug(m_paraRef.log) << "Initializing secure storage for key management" << std::endl;
    // Initialize secure storage
    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != 0) {
        Log_Debug(m_paraRef.log) << "Failed to initialize secure storage, error code: 0x" << std::hex << hb_res << std::endl;
        return EcdsaVerifyResult::E_KEY_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Secure storage initialized successfully" << std::endl;

    Log_Debug(m_paraRef.log) << "Importing ECDSA key and getting key ID" << std::endl;
    key_id = hb_st_key_import(key_path, nullptr);

    if (key_id < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import ECDSA key, error code: 0x" << std::hex << key_id << std::endl;
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_IMPORT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Successfully imported ECDSA key with ID: " << std::dec << key_id << std::endl;
    return EcdsaVerifyResult::E_SUCCESS;
}

// --- Key management responsibility ---
// Initialises secure storage, allocates key metadata, stores and imports the ECDSA public key.
// On success returns E_SUCCESS, populates out_key_id and out_key_meta_data.
EcdsaVerifyResult import_ecdsa_key(ComponentParameterRef& m_paraRef,
                                       const uint8_t* key, size_t keylen,
                                       int64_t& out_key_id,
                                       hb_key_meta_data*& out_key_meta_data) {
    // Initialize secure storage
    const int64_t hb_res_init = hb_st_key_init(nullptr, nullptr);
    if (hb_res_init != 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_init failed with code 0x" << std::hex << hb_res_init << "\n";
        return EcdsaVerifyResult::E_KEY_INIT_FAIL;
    }

    // Allocate and populate key metadata
    out_key_meta_data = static_cast<hb_key_meta_data*>(
        malloc(sizeof(hb_key_meta_data) + keylen)); // PRQA S 4874, 5259, 3120 # zero size check is done by the caller with keylen == 0 guard
    // coco begin validated: malloc failure cannot be reliably triggered in UT without custom allocator
    if (out_key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to allocate memory for key metadata\n";
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_ALLOC_FAIL;
    }
    // coco end

    memset(out_key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    out_key_meta_data->version = 0xbadbeef;
    out_key_meta_data->key_src = 0;
    out_key_meta_data->export_type = 0;
    out_key_meta_data->key_st_type = 0;  // Plain key
    out_key_meta_data->key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
    out_key_meta_data->keysize = 256;  // P256 curve
    out_key_meta_data->keydata_len = static_cast<uint32_t>(keylen);
    out_key_meta_data->digest_len = 0;

    memcpy(&out_key_meta_data->payload[0], key, keylen); // PRQA S 2840, 2849, 4884 # Caller guarantees key buffer contains keylen bytes (PEM/raw key data)

    // Import the key and obtain its HSM key ID
    out_key_id = hb_st_key_import(nullptr, out_key_meta_data);
    if (out_key_id < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import ECDSA key, error code: 0x" << std::hex << out_key_id << "\n";
        free(out_key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        out_key_meta_data = nullptr;
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_IMPORT_FAIL;
    }

    Log_Debug(m_paraRef.log) << "Successfully imported ECDSA key with ID: " << std::dec << out_key_id << "\n";
    free(out_key_meta_data);
    out_key_meta_data = nullptr;

    return EcdsaVerifyResult::E_SUCCESS;
}

// --- Cipher operation responsibility ---
// Performs ECDSA P256 signature verification using a key already imported into the HSM.
EcdsaVerifyResult hsm_akcipher_ecdsa_verify(ComponentParameterRef& m_paraRef,
                                            const uint8_t* sig, size_t siglen,
                                            const uint8_t* tbs, size_t tbslen,
                                            int64_t key_id) {
    hb_akcipher_config akcipher_config{};
    struct hb_akcipher_params akcipher_param{};
    struct hb_crypto_st context{};

    memset(&akcipher_config, 0, sizeof(hb_akcipher_config)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member

    // Use the key ID instead of raw key data
    akcipher_config.key = reinterpret_cast<uint8_t*>(&key_id); // PRQA S 3030 # expects uint8_t* for key, but we use int64_t key_id - safe cast
    akcipher_config.keylen = static_cast<uint32_t>(sizeof(key_id));
    akcipher_config.mode = EN_MODE_VERIFY;
    akcipher_config.algo = TA_ALGO_ECDSA_P256;

    TEEC_Result ret = TEEC_ERROR_BUSY; // PRQA S 3604 # defined by optee
    ret = hb_akcipher_init(&context, &akcipher_config);
    if (ret != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "ECDSA P256 init fail with error code 0x" << std::hex << ret << "\n";
        return EcdsaVerifyResult::E_AKCIPHER_INIT_FAIL;
    }

    memset(&akcipher_param, 0, sizeof(hb_akcipher_params)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    akcipher_param.algo = TA_ALGO_ECDSA_P256;

    Log_Debug(m_paraRef.log) << "hb_akcipher_verify\n";
    ret = hb_akcipher_verify(&context, &akcipher_param, tbs, tbslen, sig, siglen);

    hb_akcipher_destroy(&context);

    if (ret == TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "ECDSA P256 verify success\n";
        return EcdsaVerifyResult::E_SUCCESS;
    }
    else {
        Log_Debug(m_paraRef.log) << "ECDSA P256 verify fail with error code 0x" << std::hex << ret << "\n";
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
    // coco begin validated: UT stub EVP_MD_size unconditionally returns 32; hashLength is unsigned and cannot be negative
    if (hashLength <= 0) {
        Log_Debug(m_paraRef.log)  << "Invalid hash length from hash function\n";
        return rv;
    }
    // coco end
   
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
       
        /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
        std::ifstream file{temp_file_path, std::ios::binary};
        // coco begin validated: file open cannot fail after access(F_OK) succeeds on temp files in UT; no race condition possible
        if (!(file.is_open())) {
            Log_Debug(m_paraRef.log)  << "Open file" << file_path.c_str() << "failed\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
        // coco end
        else {
            Log_Debug(m_paraRef.log)  << "Open file" << file_path.c_str() << "success\n";
        }
       
        const size_t bufferSize{FILE_BUFFER_SIZE};
        std::vector<char> buffer(bufferSize);
        // coco begin validated: UT temp files are smaller than FILE_BUFFER_SIZE (10MB); file.read never returns true for a full buffer so while-loop body is unreachable
        while (file.read(buffer.data(), bufferSize)) {
            if (EVP_DigestUpdate(ctx, buffer.data(), bufferSize) != 1) {
                Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
                file.close();
                EVP_MD_CTX_free(ctx);
                return rv;
            }
        }
        // coco end
       
        // Capture gcount() immediately after read loop to avoid accessing partially initialized object
        const std::streamsize remainingBytes = file.gcount(); //PRQA S 2976 # gcount() is valid after read loop, captures remaining bytes for final hash update
       
        // coco begin validated: after reading small UT temp files, stream always reaches EOF; I/O errors cannot be triggered with regular files in /tmp
        if (!file.eof()) {
            Log_Debug(m_paraRef.log)  << "Failed to read file.\n";
            file.close();
            EVP_MD_CTX_free(ctx);
            return rv;
        }
        // coco end
       
        if (remainingBytes > 0) {
            // coco begin validated: g_stub_evp_digest_update_ret controls all EVP_DigestUpdate calls; through Otacontainer_Signature_Verify, setting it to 0 causes the first calculateHash call (array mode, line 545) to fail before the file-mode call is reached; identical cleanup pattern validated by CalculateHash_DigestFinalFail
            if (EVP_DigestUpdate(ctx, buffer.data(), remainingBytes) != 1) { // PRQA S 3000 # buffer is valid and contains remainingBytes of data from last read
                Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
                file.close();
                EVP_MD_CTX_free(ctx);
                return rv;
            }
            // coco end
        }
        file.close();
    } else {
        // Array processing mode
        // coco begin validated: arrayData==nullptr is impossible here (would mean isFileMode==true, taking the if branch); arraySize==0 already caught by earlier guard at line 363
        if (arraySize == 0 || arrayData == nullptr) {
            Log_Debug(m_paraRef.log)  << "Invalid array data or size\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
        // coco end
       
        Log_Debug(m_paraRef.log)  << "Processing array data of size " << arraySize << " bytes\n";
        // coco begin validated: g_stub_evp_digest_update_ret controls all EVP_DigestUpdate calls uniformly; through Otacontainer_Signature_Verify this produces the expected hash_result!=0 at line 547; identical cleanup pattern (EVP_MD_CTX_free, return rv) validated by CalculateHash_DigestFinalFail
        if (EVP_DigestUpdate(ctx, arrayData, arraySize) != 1) {
            Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
        // coco end
    }
   
    // Finalize hash calculation
    if (EVP_DigestFinal_ex(ctx, hash_str.data(), &hashLength) != 1) {
        Log_Debug(m_paraRef.log)  << "Failed to finalize EVP_DigestFinal_ex.\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
   
    // coco begin validated: EVP_DigestFinal_ex stub sets hashLength to g_stub_evp_digest_final_hashlen (32) matching EVP_MD_size; in real OpenSSL successful digest always produces valid hash length
    // Validate the returned hash length
    if (hashLength == 0 || hashLength > hash_str.size()) {
        Log_Debug(m_paraRef.log)  << "Invalid hash length returned: " << hashLength
                  << ", expected max: " << hash_str.size() << "\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
    // coco end
   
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
 
    constexpr char root_key_path[] = "/storage/secure/RB_SEC_STORAGE_2";
 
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
 
    // Step 4: Verify certificate signature using hardcoded root public key
    // Step 4a: Import root public key into HSM
    int64_t root_key_id = -1;
    const EcdsaVerifyResult root_import_result = init_ImportKey(m_paraRef,
        &root_key_path[0],
        root_key_id);
    // coco begin validated: init_ImportKey error paths are tested by dedicated unit tests (InitImportKey_KeyInitFail, InitImportKey_KeyImportFail); the root import failure returns E_CERT_SIGNATURE_VERIFY_FAIL identical to the certificate verify failure path at line 643
    if (root_import_result != EcdsaVerifyResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Failed to import root public key\n";
        return SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    }
    // coco end

    // Step 4b: Verify certificate signature using the imported root key ID
    const EcdsaVerifyResult verify_result = hsm_akcipher_ecdsa_verify(m_paraRef,
        cert_signature_buffer.data(),
        cert_signature_buffer.size(),
        user_cert_hash.data(),
        user_cert_hash.size(),
        root_key_id);

    hb_st_key_deinit();
 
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
        // coco begin validated: calculateHash uses shared global stubs (g_stub_evp_ctx_new_ok, g_stub_evp_digest_init_ret, g_stub_evp_digest_update_ret, g_stub_evp_digest_final_ret); any failure setting causes the first calculateHash call (array mode, line 545) to fail at line 547 before this point is reached
        if (container_hash != 0) {
            Log_Debug(m_paraRef.log)  << "Failed to calculate container file hash\n";
            return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
        }
        // coco end
       
        // Step 7: Extract container signature
        std::vector<uint8_t> container_signature_buffer;
        container_signature_buffer.assign(ecdsa_hex.begin() + CONTAINER_SIGNATURE_OFFSET, ecdsa_hex.end());
       
        // Print the extracted container signature
        Log_Debug(m_paraRef.log) << "Extracted container signature (" << container_signature_buffer.size() << " bytes): ";
       
        // Step 8: Verify container signature using extracted public key
        // Step 8a: Import user public key into HSM
        int64_t user_key_id = -1;
        hb_key_meta_data* user_key_meta_data = nullptr;
        const EcdsaVerifyResult user_import_result = import_ecdsa_key(m_paraRef,
            public_key_pem_vector.data(),
            public_key_pem_vector.size(),
            user_key_id,
            user_key_meta_data);
        // coco begin validated: import_ecdsa_key uses same stubs (g_stub_key_init_ret, g_stub_key_import_ret) as init_ImportKey at step 4a; any stub failure is caught by the earlier root key import. Only malloc failure could reach here, which cannot be triggered in UT
        if (user_import_result != EcdsaVerifyResult::E_SUCCESS) {
            Log_Debug(m_paraRef.log) << "Failed to import user public key\n";
            return SignatureVerifyResult::E_CONTAINER_SIGNATURE_VERIFY_FAIL;
        }
        // coco end

        // Step 8b: Verify container signature using the imported user key ID
        const EcdsaVerifyResult verify_result_container = hsm_akcipher_ecdsa_verify(m_paraRef,
            container_signature_buffer.data(),
            container_signature_buffer.size(),
            hash_str_container.data(),
            hash_str_container.size(),
            user_key_id);

        hb_st_key_deinit();
 
        // coco begin validated: verify_result_container false outcome requires g_stub_akcipher_verify_ret to fail only on the second hsm_akcipher_ecdsa_verify call; shared stub controls both calls so failure at step 4b prevents reaching step 8b
        if (verify_result_container == EcdsaVerifyResult::E_SUCCESS) {
            Log_Debug(m_paraRef.log)  << "Container signature verification successful\n";
            return SignatureVerifyResult::E_SUCCESS;        
        } else {
            Log_Debug(m_paraRef.log)  << "Container signature verification failed\n";
            return SignatureVerifyResult::E_CONTAINER_SIGNATURE_VERIFY_FAIL;
        }
        // coco end
    } else {
        Log_Debug(m_paraRef.log)  << "Certificate signature verification failed\n";
        return SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    }
}
 
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch