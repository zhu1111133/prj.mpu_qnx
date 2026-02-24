#include <string>
#include <iostream>
#include <iomanip>
#include <cstring>
#include <vector>
#include <fstream>
#include <openssl/evp.h>
#include <hsm_crypto_interface.h>
#include <hb_st_key_manager.h>
#include "security_otacontainer_decrypt.hpp"

#define FILE_BUFFER_SIZE 9437184 /* 1024*1024*9 */

uint8_t aes_ctr_key[32] = {0xF5, 0x3B, 0x91, 0x77, 0xD5, 0x14, 0x79, 0xC9, 0x52, 0x3D, 0xAE, 0x46, 0x17, 0xAA, 0x41, 0x27,
    0xEF, 0xB5, 0x63, 0x5E, 0x50, 0xA2, 0xFE, 0x21, 0x17, 0xD8, 0x4E, 0xDA, 0xE1, 0x01, 0x4B, 0xC6};

AesDecryptResult Otacontainer_Decrypt(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef,
                                     const std::string& encrypted_file_path,
                                     const std::string& decrypted_file_path,
                                     const uint8_t* aes_iv,
                                     const uint8_t* expected_hash) {
    Log_Debug(m_paraRef.log) << "Starting AES CTR decryption for file: " << encrypted_file_path << std::endl;
    
    // Use hardcoded key and passed IV
    const uint8_t* aes_key = aes_ctr_key;
    const size_t keylen = sizeof(aes_ctr_key);
    const size_t ivlen = 16;  // IV is always 16 bytes for AES
    
    Log_Debug(m_paraRef.log) << "Using hardcoded key (" << keylen << " bytes) and passed IV (" << ivlen << " bytes)" << std::endl;
    
    // Validate input parameters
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
    
    // Import the AES key into HSM and get key ID
    int64_t key_id = -1;
    int64_t hb_res = HBST_OK;
    hb_key_meta_data *key_meta_data = nullptr;
    char key_path[] = "/storage/secure/temp_aes_decrypt_file_key";
    char key_name[] = "temp_aes_decrypt_file_key";
    int dig_len = 0;
    
    Log_Debug(m_paraRef.log) << "Initializing secure storage for key management" << std::endl;
    // Initialize secure storage
    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != 0) {
        Log_Debug(m_paraRef.log) << "Failed to initialize secure storage, error code: 0x" << std::hex << hb_res << std::endl;
        return AesDecryptResult::E_KEY_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Secure storage initialized successfully" << std::endl;
    
    // Store the AES key first
    Log_Debug(m_paraRef.log) << "Allocating memory for key metadata (" << (sizeof(hb_key_meta_data) + keylen + dig_len) << " bytes)" << std::endl;
    key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylen + dig_len);
    if (key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to allocate memory for key metadata" << std::endl;
        hb_st_key_deinit();
        return AesDecryptResult::E_KEY_INIT_FAIL;
    }
    
    // Setup key metadata for AES key storage
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;  // Plain key
    key_meta_data->key_type = TEE_TYPE_AES;
    key_meta_data->keysize = 256;  // 256-bit AES key
    key_meta_data->keydata_len = keylen;
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = 0;  // RPMB
    
    // Copy key data to metadata
    memcpy(key_meta_data->payload, aes_key, keylen);
    
    // Store the key
    Log_Debug(m_paraRef.log) << "Storing AES key to secure storage at path: " << key_path << std::endl;
    hb_res = hb_st_key_store(key_path, key_meta_data);
    if (hb_res < 0) {
        Log_Debug(m_paraRef.log) << "Failed to store AES key, error code: 0x" << std::hex << hb_res << std::endl;
        // Clear sensitive data before freeing
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
        free(key_meta_data);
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
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
        free(key_meta_data);
        hb_st_key_deinit();
        return AesDecryptResult::E_KEY_IMPORT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Successfully imported AES key with ID: " << std::dec << key_id << std::endl;
    
    struct hb_crypto_st context;
    hb_skcipher_config cipher_config;
    
    memset(&context, 0, sizeof(context));
    memset(&cipher_config, 0, sizeof(cipher_config));
    
    // Configure for AES CTR 256 decryption using key ID
    cipher_config.algo = TA_ALGO_AES_CTR;
    cipher_config.mode = EN_MODE_DECRYPT;
    cipher_config.key = (uint8_t *)&key_id;
    cipher_config.keylen = (uint32_t)sizeof(key_id);
    cipher_config.iv = aes_iv;
    cipher_config.ivlen = ivlen;
    
    // Initialize HSM crypto context
    Log_Debug(m_paraRef.log) << "Initializing HSM crypto context for AES CTR decryption" << std::endl;
    TEEC_Result ret = hb_skcipher_init(&context, &cipher_config);
    if (ret != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Failed to initialize HSM crypto context, error code: 0x" << std::hex << ret << std::endl;
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(key_path, key_meta_data);
        // Clear sensitive data before freeing
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
        free(key_meta_data);
        hb_st_key_deinit();
        return AesDecryptResult::E_SKCIPHER_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "HSM crypto context initialized successfully" << std::endl;

    // Initialize OpenSSL hash context for decrypted data
    EVP_MD_CTX *hash_context = EVP_MD_CTX_new();
    if (hash_context == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to create EVP MD context" << std::endl;
        hb_skcipher_destroy(&context);
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(key_path, key_meta_data);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
        free(key_meta_data);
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
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
        free(key_meta_data);
        hb_st_key_deinit();
        return AesDecryptResult::E_HASH_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Hash context initialized successfully" << std::endl;
    
    // Open input and output files
    Log_Debug(m_paraRef.log) << "Opening input file: " << encrypted_file_path << std::endl;
    Log_Debug(m_paraRef.log) << "Opening output file: " << decrypted_file_path << std::endl;
    std::ifstream input_file(encrypted_file_path, std::ios::binary);
    std::ofstream output_file(decrypted_file_path, std::ios::binary);
    
    if (!input_file.is_open() || !output_file.is_open()) {
        Log_Debug(m_paraRef.log) << "Failed to open files - input: " << (input_file.is_open() ? "OK" : "FAIL") 
                  << ", output: " << (output_file.is_open() ? "OK" : "FAIL") << std::endl;
        if (input_file.is_open()) input_file.close();
        if (output_file.is_open()) output_file.close();
        
        EVP_MD_CTX_free(hash_context);
        hb_skcipher_destroy(&context);
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(key_path, key_meta_data);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
        free(key_meta_data);
        hb_st_key_deinit();
        return AesDecryptResult::E_INVALID_PARAMETERS;
    }
    Log_Debug(m_paraRef.log) << "Files opened successfully" << std::endl;
    
    // Process file in chunks using same buffer size as ota_verify.cpp
    const size_t bufferSize = FILE_BUFFER_SIZE;
    std::vector<uint8_t> input_buffer(bufferSize);
    std::vector<uint8_t> output_buffer(bufferSize);
    
    Log_Debug(m_paraRef.log) << "Starting decryption process with buffer size: " << bufferSize << " bytes" << std::endl;
    
    AesDecryptResult final_result = AesDecryptResult::E_SUCCESS;
    size_t total_bytes_processed = 0;
    
    // Process file in chunks, handling both full buffers and final partial read
    while (input_file.read(reinterpret_cast<char*>(input_buffer.data()), bufferSize) || input_file.gcount() > 0) {
        std::streamsize bytes_read = input_file.gcount();
        if (bytes_read == 0) {
            break;
        }
        
        size_t output_length = output_buffer.size();
        
        // Decrypt chunk
        ret = hb_skcipher_update(&context, input_buffer.data(), static_cast<size_t>(bytes_read),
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
        output_file.write(reinterpret_cast<const char*>(output_buffer.data()), output_length);
        if (!output_file.good()) {
            Log_Debug(m_paraRef.log) << "Failed to write decrypted data to output file" << std::endl;
            final_result = AesDecryptResult::E_FILE_WRITE_FAIL;
            break;
        }
        
        total_bytes_processed += bytes_read;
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
        ret = hb_skcipher_final(&context, NULL, 0, output_buffer.data(), &final_len);
        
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
                    output_file.write(reinterpret_cast<const char*>(output_buffer.data()), final_len);
                    if (!output_file.good()) {
                        Log_Debug(m_paraRef.log) << "Failed to write final decrypted data" << std::endl;
                        final_result = AesDecryptResult::E_FILE_WRITE_FAIL;
                    }
                }
            }
        }
    }
    
    // Finalize hash computation
    uint8_t computed_hash[32];
    unsigned int hash_len = 0;
    if (final_result == AesDecryptResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Finalizing hash computation" << std::endl;
        if (EVP_DigestFinal_ex(hash_context, computed_hash, &hash_len) != 1) {
            Log_Debug(m_paraRef.log) << "Failed to finalize hash computation" << std::endl;
            final_result = AesDecryptResult::E_HASH_FINAL_FAIL;
        } else {
            Log_Debug(m_paraRef.log) << "Hash computation completed successfully, hash length: " << hash_len << " bytes" << std::endl;
        }
    }

    //Compare the calculated hash with the expected container hash
    if (final_result == AesDecryptResult::E_SUCCESS) {
        if (hash_len != 32 || memcmp(computed_hash, expected_hash, 32) != 0) {
            Log_Debug(m_paraRef.log) << "Decrypted file hash does not match expected container hash" << std::endl;
            final_result = AesDecryptResult::E_HASH_MISMATCH;
        } else {
            Log_Debug(m_paraRef.log) << "Decrypted file hash matches expected container hash" << std::endl;
        }
    }
    
    // Close files
    input_file.close();
    output_file.close();
    
    // Clear buffers containing potentially sensitive data
    memset(input_buffer.data(), 0, bufferSize);
    memset(output_buffer.data(), 0, bufferSize);
    
    // Always cleanup resources
    Log_Debug(m_paraRef.log) << "Starting cleanup operations" << std::endl;
    
    // Clear computed hash before cleanup
    memset(computed_hash, 0, sizeof(computed_hash));
    
    EVP_MD_CTX_free(hash_context);
    hb_skcipher_destroy(&context);
    
    // Cleanup key like in ota_verify.cpp
    hb_st_key_invalidate(key_id);
    hb_st_key_delete(key_path, key_meta_data);
    
    // Clear sensitive data before freeing
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
    free(key_meta_data);
    hb_st_key_deinit();
    
    // Clear cipher config that contained key ID reference
    memset(&cipher_config, 0, sizeof(cipher_config));
    
    if (final_result == AesDecryptResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log) << "AES CTR decryption completed successfully for: " << decrypted_file_path << std::endl;
    } else {
        Log_Debug(m_paraRef.log) << "AES CTR decryption failed with result code: " << static_cast<int>(final_result) << std::endl;
    }
    
    return final_result;
}