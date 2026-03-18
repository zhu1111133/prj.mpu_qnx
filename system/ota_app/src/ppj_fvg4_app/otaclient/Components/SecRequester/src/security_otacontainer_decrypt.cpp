#include <string>
#include <iostream>
#include <iomanip>
#include <cstring> // PRQA S 1014, 1060 # memset/memcpy/memcmp are used directly in this file; explicit include required for portability
#include <vector>
#include <fstream>
#include <openssl/evp.h>
#include <hsm_crypto_interface.h>
#include <hb_st_key_manager.h>
#include "security_otacontainer_decrypt.hpp"

#define FILE_BUFFER_SIZE 9437184 /* 1024*1024*9 */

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

constexpr uint8_t aes_ctr_key[32] = {0xF5, 0x3B, 0x91, 0x77, 0xD5, 0x14, 0x79, 0xC9, 0x52, 0x3D, 0xAE, 0x46, 0x17, 0xAA, 0x41, 0x27,
    0xEF, 0xB5, 0x63, 0x5E, 0x50, 0xA2, 0xFE, 0x21, 0x17, 0xD8, 0x4E, 0xDA, 0xE1, 0x01, 0x4B, 0xC6};

// ---------------------------------------------------------------------------
// validateInputs
//   Checks empty file paths, null pointers, and that the encrypted file is
//   readable.  Mirrors the original early-return guard block exactly.
// ---------------------------------------------------------------------------
AesDecryptResult validateInputs(ComponentParameterRef& m_paraRef,
                                       const std::string& encrypted_file_path,
                                       const std::string& decrypted_file_path,
                                       const uint8_t* aes_iv,
                                       const uint8_t* expected_hash) {
    if (encrypted_file_path.empty() || decrypted_file_path.empty() || aes_iv == nullptr || expected_hash == nullptr) {
        Log_Debug(m_paraRef.log) << "Invalid parameters: empty file paths or null pointers" << std::endl;
        return AesDecryptResult::E_INVALID_PARAMETERS;
    }

    // Check if input file exists
    std::ifstream test_file(encrypted_file_path, std::ios::binary);
    if (!test_file.good()) {
        Log_Debug(m_paraRef.log) << "Input file does not exist or is not readable: " << encrypted_file_path << std::endl;
        return AesDecryptResult::E_INVALID_PARAMETERS;
    }
    test_file.close();
    Log_Debug(m_paraRef.log) << "Input file exists and is readable" << std::endl;
    return AesDecryptResult::E_SUCCESS;
}

// ---------------------------------------------------------------------------
// initAndImportKey
//   Initialises secure storage, allocates + fills key metadata, stores the
//   key, and imports it to obtain a key_id.  All error paths clean up exactly
//   as the original code did at each failure point.
// ---------------------------------------------------------------------------

// PRQA S 4678, 4287 ++
// 4678 Size of all output parameters are clearly defined and validated.
// 4287 The function guarantees full initialization before return
AesDecryptResult initAndImportKey(ComponentParameterRef& m_paraRef,
                                         const size_t keylen,
                                         char* key_path,
                                         char* key_name,
                                         hb_key_meta_data*& key_meta_data,
                                         int64_t& key_id) {
    // PRQA S 4678, 4287 --
    int64_t hb_res = HBST_OK;

    Log_Debug(m_paraRef.log) << "Initializing secure storage for key management" << std::endl;
    // Initialize secure storage
    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != 0) {
        Log_Debug(m_paraRef.log) << "Failed to initialize secure storage, error code: 0x" << std::hex << hb_res << std::endl;
        return AesDecryptResult::E_KEY_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Secure storage initialized successfully" << std::endl;

    // Validate key length before allocation
    if (keylen == 0) {
        Log_Debug(m_paraRef.log) << "Invalid key length: keylen cannot be zero" << std::endl;
        hb_st_key_deinit();
        return AesDecryptResult::E_KEY_INIT_FAIL;
    }

    // Store the AES key first
    Log_Debug(m_paraRef.log) << "Allocating memory for key metadata (" << (sizeof(hb_key_meta_data) + keylen) << " bytes)" << std::endl;
    key_meta_data = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + keylen)); // PRQA S 4874, 5259, 3120 # zero size check is done above with keylen == 0 guard
    if (key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to allocate memory for key metadata" << std::endl;
        hb_st_key_deinit();
        return AesDecryptResult::E_KEY_INIT_FAIL;
    }

    // Setup key metadata for AES key storage
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0;  // Plain key
    key_meta_data->key_type = TEE_TYPE_AES;
    key_meta_data->keysize = 256;  // 256-bit AES key
    key_meta_data->keydata_len = static_cast<uint32_t>(keylen);
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = 0;  // RPMB

    // Copy key data to metadata with bounds check
    if (keylen > sizeof(aes_ctr_key) || keylen == 0) {
        Log_Debug(m_paraRef.log) << "Invalid key length: " << keylen << " > " << sizeof(aes_ctr_key) << std::endl;
        return AesDecryptResult::E_KEY_INIT_FAIL;
    }
    memcpy(&key_meta_data->payload[0], &aes_ctr_key[0], keylen); // PRQA S 2840, 5017 # 2840: key buffer bounds verified by preceding keylen guard; 5017: memcpy required for raw byte copy into flexible array member payload

    // Store the key
    Log_Debug(m_paraRef.log) << "Storing AES key to secure storage at path: " << key_path << std::endl;
    hb_res = hb_st_key_store(key_path, key_meta_data);
    if (hb_res < 0) {
        Log_Debug(m_paraRef.log) << "Failed to store AES key, error code: 0x" << std::hex << hb_res << std::endl;
        // Clear sensitive data before freeing
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return AesDecryptResult::E_KEY_STORE_FAIL;
    }
    Log_Debug(m_paraRef.log) << "AES key stored successfully" << std::endl;

    // Import key and get key ID
    Log_Debug(m_paraRef.log) << "Importing AES key and getting key ID" << std::endl;
    key_id = hb_st_keydesc_import(key_path, key_meta_data, key_name);

    if (key_id < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import AES key, error code: 0x" << std::hex << key_id << std::endl;
        // Clear sensitive data before freeing
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return AesDecryptResult::E_KEY_IMPORT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Successfully imported AES key with ID: " << std::dec << key_id << std::endl;
    return AesDecryptResult::E_SUCCESS;
}

// ---------------------------------------------------------------------------
// initCipher
//   Configures hb_skcipher_config and calls hb_skcipher_init.  On failure
//   the key is invalidated/deleted and metadata freed, matching the original.
// ---------------------------------------------------------------------------
AesDecryptResult initCipher(ComponentParameterRef& m_paraRef,
                                   const uint8_t* aes_iv,
                                   const size_t ivlen,
                                   int64_t& key_id,
                                   const size_t keylen,
                                   char* key_path,
                                   hb_key_meta_data* key_meta_data,
                                   struct hb_crypto_st& context,
                                   hb_skcipher_config& cipher_config) {
    // Guard against null pointer
    if (key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Invalid key_meta_data pointer" << std::endl;
        return AesDecryptResult::E_INVALID_PARAMETERS;
    }
    
    memset(&context, 0, sizeof(context)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    memset(&cipher_config, 0, sizeof(cipher_config)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member

    // Configure for AES CTR 256 decryption using key ID
    cipher_config.algo = TA_ALGO_AES_CTR;
    cipher_config.mode = EN_MODE_DECRYPT;
    cipher_config.key = reinterpret_cast<uint8_t*>(&key_id); // PRQA S 3030 # expects uint8_t* for key, but we use int64_t key_id - safe cast
    cipher_config.keylen = static_cast<uint32_t>(sizeof(key_id));
    cipher_config.iv = aes_iv;
    cipher_config.ivlen = static_cast<uint32_t>(ivlen);

    // Initialize HSM crypto context
    Log_Debug(m_paraRef.log) << "Initializing HSM crypto context for AES CTR decryption" << std::endl;
    TEEC_Result ret = hb_skcipher_init(&context, &cipher_config);
    if (ret != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Failed to initialize HSM crypto context, error code: 0x" << std::hex << ret << std::endl;
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(key_path, key_meta_data);
        // Clear sensitive data before freeing
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return AesDecryptResult::E_SKCIPHER_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "HSM crypto context initialized successfully" << std::endl;
    return AesDecryptResult::E_SUCCESS;
}

// ---------------------------------------------------------------------------
// initHashContext
//   Creates the EVP_MD_CTX and initialises a SHA-256 digest.  On failure the
//   cipher and key resources are cleaned up just as the original code did.
// ---------------------------------------------------------------------------
// PRQA S 4678, 4287 ++
// 4678 Size of all output parameters are clearly defined and validated.
// 4287 The function guarantees full initialization before return
AesDecryptResult initHashContext(ComponentParameterRef& m_paraRef,
                                        int64_t& key_id,
                                        const size_t keylen,
                                        char* key_path,
                                        hb_key_meta_data* key_meta_data,
                                        struct hb_crypto_st& context,
                                        EVP_MD_CTX*& hash_context) {
    // PRQA S 4678, 4287 --
    // Guard against null pointer
    if (key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Invalid key_meta_data pointer" << std::endl;
        return AesDecryptResult::E_INVALID_PARAMETERS;
    }
    
    // Initialize OpenSSL hash context for decrypted data
    hash_context = EVP_MD_CTX_new();
    if (hash_context == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to create EVP MD context" << std::endl;
        hb_skcipher_destroy(&context);
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(key_path, key_meta_data);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return AesDecryptResult::E_HASH_INIT_FAIL;
    }

    Log_Debug(m_paraRef.log) << "Initializing hash context for decrypted data verification" << std::endl;
    if (EVP_DigestInit_ex(hash_context, EVP_sha256(), nullptr) != 1) {
        Log_Debug(m_paraRef.log) << "Failed to initialize SHA256 digest" << std::endl;
        EVP_MD_CTX_free(hash_context);
        hb_skcipher_destroy(&context);
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(key_path, key_meta_data);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return AesDecryptResult::E_HASH_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Hash context initialized successfully" << std::endl;
    return AesDecryptResult::E_SUCCESS;
}

// ---------------------------------------------------------------------------
// processFileChunks
//   Reads the encrypted file in chunks, decrypts each chunk via
//   hb_skcipher_update, hashes and writes the decrypted output.  After the
//   loop, flushes any remaining cipher bytes with hb_skcipher_final.
//   All error codes and log messages are identical to the original.
// ---------------------------------------------------------------------------
// PRQA S 2755 ++
// 2755 # The container size is large so the time of function dataflow analysis takes time.
AesDecryptResult processFileChunks(ComponentParameterRef& m_paraRef,
                                          struct hb_crypto_st& context,
                                          EVP_MD_CTX* hash_context,
                                          std::ifstream& input_file,
                                          std::ofstream& output_file) {
    // PRQA S 2755 --
    // Process file in chunks using same buffer size as ota_verify.cpp
    const size_t bufferSize = FILE_BUFFER_SIZE;
    std::vector<uint8_t> input_buffer(bufferSize);
    std::vector<uint8_t> output_buffer(bufferSize);

    Log_Debug(m_paraRef.log) << "Starting decryption process with buffer size: " << bufferSize << " bytes" << std::endl;

    AesDecryptResult final_result = AesDecryptResult::E_SUCCESS;
    size_t total_bytes_processed = 0;

    // Process file in chunks, handling both full buffers and final partial read
    while (input_file.read(reinterpret_cast<char*>(input_buffer.data()), bufferSize) || input_file.gcount() > 0) { // PRQA S 3030 # requires char* but we use uint8_t for binary data so safe cast
        const std::streamsize bytes_read = input_file.gcount();
        if (bytes_read == 0) {
            break;
        }

        size_t output_length = output_buffer.size();

        // Decrypt chunk
        TEEC_Result ret = hb_skcipher_update(&context, input_buffer.data(), static_cast<size_t>(bytes_read),
                                             output_buffer.data(), &output_length);

        if (ret != TEEC_SUCCESS) {
            Log_Debug(m_paraRef.log) << "HSM cipher update failed, error code: 0x" << std::hex << ret << std::endl;
            final_result = AesDecryptResult::E_SKCIPHER_UPDATE_FAIL;
            break;
        }

        // Hash the decrypted data
        if (EVP_DigestUpdate(hash_context, output_buffer.data(), output_length) != 1) {
            Log_Debug(m_paraRef.log) << "Hash update failed" << std::endl;
            final_result = AesDecryptResult::E_HASH_UPDATE_FAIL;
            break;
        }

        // Write decrypted data to output file
        // PRQA S 3030, 3000 1 # std::ofstream::write requires const char* but we use uint8_t for binary data - safe cast
        output_file.write(reinterpret_cast<const char*>(output_buffer.data()), output_length);
        if (!output_file.good()) {
            Log_Debug(m_paraRef.log) << "Failed to write decrypted data to output file" << std::endl;
            final_result = AesDecryptResult::E_FILE_WRITE_FAIL;
            break;
        }

        total_bytes_processed += bytes_read; // PRQA S 3000 # bytes_read is non-negative due to loop condition, safe to accumulate in size_t
        if (total_bytes_processed % (bufferSize * 10) == 0) {
            Log_Debug(m_paraRef.log) << "Processed " << std::dec << total_bytes_processed << " bytes so far" << std::endl;
        }
    }

    Log_Debug(m_paraRef.log) << "Completed processing " << std::dec << total_bytes_processed << " bytes total" << std::endl;

    // Finalize the cipher operation to get any remaining buffered data
    if (final_result == AesDecryptResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Finalizing cipher operation" << std::endl;

        // Use existing output buffer for final output
        size_t final_len = output_buffer.size();

        // Flush remaining decrypted bytes
        TEEC_Result ret = hb_skcipher_final(&context, nullptr, 0, output_buffer.data(), &final_len);

        if (ret != TEEC_SUCCESS) {
            Log_Debug(m_paraRef.log) << "Failed to finalize cipher operation, error code: 0x" << std::hex << ret << std::endl;
            final_result = AesDecryptResult::E_SKCIPHER_FINAL_FAIL;
        } else {
            Log_Debug(m_paraRef.log) << "Cipher finalized successfully, produced " << final_len << " final bytes" << std::endl;

            // Process any remaining output from finalization
            if (final_len > 0) {
                // Hash the final decrypted data
                if (EVP_DigestUpdate(hash_context, output_buffer.data(), final_len) != 1) {
                    Log_Debug(m_paraRef.log) << "Failed to hash final decrypted data" << std::endl;
                    final_result = AesDecryptResult::E_HASH_UPDATE_FAIL;
                } else {
                    // Write final decrypted data
                    // PRQA S 3030, 3000 1 # std::ofstream::write requires const char* but we use uint8_t for binary data - safe cast
                    output_file.write(reinterpret_cast<const char*>(output_buffer.data()), final_len);
                    if (!output_file.good()) {
                        Log_Debug(m_paraRef.log) << "Failed to write final decrypted data" << std::endl;
                        final_result = AesDecryptResult::E_FILE_WRITE_FAIL;
                    }
                }
            }
        }
    }

    // Clear buffers containing potentially sensitive data
    memset(input_buffer.data(), 0, bufferSize); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    memset(output_buffer.data(), 0, bufferSize); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    return final_result;
}

// ---------------------------------------------------------------------------
// finalizeAndVerifyHash
//   Calls EVP_DigestFinal_ex and compares the result to expected_hash using
//   the same hash_len == 32 guard and memcmp as the original.
// ---------------------------------------------------------------------------
AesDecryptResult finalizeAndVerifyHash(ComponentParameterRef& m_paraRef,
                                              EVP_MD_CTX* hash_context,
                                              const uint8_t* expected_hash) {
    // Finalize hash computation
    uint8_t computed_hash[32] = {0};  // SHA-256 produces a 32-byte hash
    unsigned int hash_len = 0U; // PRQA S 4427, 2427 # EVP_DigestFinal_ex requires unsigned int* - cannot use fixed-width type alias here

    Log_Debug(m_paraRef.log) << "Finalizing hash computation" << std::endl;
    if (EVP_DigestFinal_ex(hash_context, &computed_hash[0], &hash_len) != 1) {
        Log_Debug(m_paraRef.log) << "Failed to finalize hash computation" << std::endl;
        memset(&computed_hash[0], 0, sizeof(computed_hash)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
        return AesDecryptResult::E_HASH_FINAL_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Hash computation completed successfully, hash length: " << hash_len << " bytes" << std::endl;

    //Compare the calculated hash with the expected container hash
    AesDecryptResult result = AesDecryptResult::E_HASH_FINAL_FAIL; //initializing with an error code
    if (hash_len != 32 || memcmp(&computed_hash[0], expected_hash, 32) != 0) {
        Log_Debug(m_paraRef.log) << "Decrypted file hash does not match expected container hash" << std::endl;
        result = AesDecryptResult::E_HASH_MISMATCH;
    } else {
        Log_Debug(m_paraRef.log) << "Decrypted file hash matches expected container hash" << std::endl;
        result = AesDecryptResult::E_SUCCESS;
    }

    // Clear computed hash before cleanup
    memset(&computed_hash[0], 0, sizeof(computed_hash)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    return result;
}

// ---------------------------------------------------------------------------
// Otacontainer_Decrypt  public entry point
//   Orchestrates all phases in the same order as the original monolithic
//   function.  All log messages, error codes, and cleanup sequences are
//   preserved identically.
// ---------------------------------------------------------------------------
AesDecryptResult Otacontainer_Decrypt(ComponentParameterRef& m_paraRef,
                                     const std::string& encrypted_file_path,
                                     const std::string& decrypted_file_path,
                                     const uint8_t* aes_iv,
                                     const uint8_t* expected_hash) {
    Log_Debug(m_paraRef.log) << "Starting AES CTR decryption for file: " << encrypted_file_path << std::endl;

    // Use hardcoded key and passed IV
    const size_t keylen = sizeof(aes_ctr_key);
    const size_t ivlen = 16;  // IV is always 16 bytes for AES

    Log_Debug(m_paraRef.log) << "Using hardcoded key (" << keylen << " bytes) and passed IV (" << ivlen << " bytes)" << std::endl;

    // Phase 1: Validate input parameters
    AesDecryptResult result = validateInputs(m_paraRef, encrypted_file_path, decrypted_file_path, aes_iv, expected_hash);
    if (result != AesDecryptResult::E_SUCCESS) {
        return result;
    }

    // Phase 2: Import the AES key into HSM and get key ID
    int64_t key_id = -1;
    hb_key_meta_data *key_meta_data = nullptr;
    char key_path[] = "/storage/secure/temp_aes_decrypt_file_key";
    char key_name[] = "temp_aes_decrypt_file_key";

    result = initAndImportKey(m_paraRef, keylen, &key_path[0], &key_name[0], key_meta_data, key_id);
    if (result != AesDecryptResult::E_SUCCESS) {
        return result;
    }

    // Phase 3: Initialize HSM cipher context
    struct hb_crypto_st context{};
    hb_skcipher_config cipher_config{};

    result = initCipher(m_paraRef, aes_iv, ivlen, key_id, keylen, &key_path[0], key_meta_data, context, cipher_config);
    if (result != AesDecryptResult::E_SUCCESS) {
        return result;
    }

    // Phase 4: Initialize OpenSSL hash context
    EVP_MD_CTX *hash_context = nullptr;
    result = initHashContext(m_paraRef, key_id, keylen, &key_path[0], key_meta_data, context, hash_context);
    if (result != AesDecryptResult::E_SUCCESS) {
        return result;
    }

    // Phase 5: Open files and process chunks
    Log_Debug(m_paraRef.log) << "Opening input file: " << encrypted_file_path << std::endl;
    Log_Debug(m_paraRef.log) << "Opening output file: " << decrypted_file_path << std::endl;
    std::ifstream input_file(encrypted_file_path, std::ios::binary);
    std::ofstream output_file(decrypted_file_path, std::ios::binary);

    if (!input_file.is_open() || !output_file.is_open()) {
        Log_Debug(m_paraRef.log) << "Failed to open files - input: " << (input_file.is_open() ? "OK" : "FAIL")
                  << ", output: " << (output_file.is_open() ? "OK" : "FAIL") << std::endl;
        if (input_file.is_open()){
            input_file.close();
        }
        if (output_file.is_open()){
            output_file.close();
        }
            
        EVP_MD_CTX_free(hash_context);
        hb_skcipher_destroy(&context);
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(&key_path[0], key_meta_data);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
        free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        hb_st_key_deinit();
        return AesDecryptResult::E_INVALID_PARAMETERS;
    }
    Log_Debug(m_paraRef.log) << "Files opened successfully" << std::endl;

    AesDecryptResult final_result = processFileChunks(m_paraRef, context, hash_context, input_file, output_file);

    // Close files
    input_file.close();
    output_file.close();

    // Phase 6: Finalize and verify hash (only when processing succeeded)
    if (final_result == AesDecryptResult::E_SUCCESS) {
        final_result = finalizeAndVerifyHash(m_paraRef, hash_context, expected_hash);
    }

    // Always cleanup resources
    Log_Debug(m_paraRef.log) << "Starting cleanup operations" << std::endl;

    EVP_MD_CTX_free(hash_context);
    hb_skcipher_destroy(&context);

    // Cleanup key like in ota_verify.cpp
    hb_st_key_invalidate(key_id);
    hb_st_key_delete(&key_path[0], key_meta_data);

    // Clear sensitive data before freeing
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    free(key_meta_data); // PRQA S 5259 # Freeing allocated memory on success path as well
    hb_st_key_deinit();

    // Clear cipher config that contained key ID reference
    memset(&cipher_config, 0, sizeof(cipher_config)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member

    if (final_result == AesDecryptResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log) << "AES CTR decryption completed successfully for: " << decrypted_file_path << std::endl;
    } else {
        Log_Debug(m_paraRef.log) << "AES CTR decryption failed with result code: " << static_cast<uint8_t>(final_result) << std::endl;
    }

    return final_result;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
