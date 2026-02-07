#include <string>
#include <iostream>
#include <sstream>
#include <memory>
#include <vector>
#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/pem.h>
#include <openssl/bio.h>
#include <unistd.h>
#include <fcntl.h>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <hb_st_key_manager.h>
#include <hsm_crypto_interface.h>
#include "ota_verify.hpp"


#define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */

uint8_t g_rootPubKey[178] = {0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x50, 0x55, 0x42,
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
std::vector<uint8_t> convert_raw_ecdsa_to_pem(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef, 
                                              const std::vector<uint8_t>& raw_key_65bytes) {
    std::vector<uint8_t> pem_vector;
    
    // Validate input
    if (raw_key_65bytes.size() != 65) {
        Log_Debug(m_paraRef.log) << "Invalid raw key size: " << raw_key_65bytes.size() << ", expected 65 bytes\n";
        return pem_vector;
    }
    
    // Verify it's uncompressed format (first byte should be 0x04)
    if (raw_key_65bytes[0] != 0x04) {
        Log_Debug(m_paraRef.log) << "Invalid public key format, expected uncompressed (0x04), got: 0x" 
                  << std::hex << static_cast<int>(raw_key_65bytes[0]) << std::dec << "\n";
        return pem_vector;
    }
    
    // Create EC_KEY with secp256r1 curve
    EC_KEY *ec_key = EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);
    if (!ec_key) {
        Log_Debug(m_paraRef.log) << "Failed to create EC_KEY\n";
        return pem_vector;
    }
    
    const EC_GROUP *group = EC_KEY_get0_group(ec_key);
    
    // Create EC_POINT from the 65-byte raw data
    EC_POINT *pub_point = EC_POINT_new(group);
    if (!pub_point) {
        Log_Debug(m_paraRef.log) << "Failed to create EC_POINT\n";
        EC_KEY_free(ec_key);
        return pem_vector;
    }
    
    // Set the point from the raw bytes (65 bytes including 0x04 prefix)
    if (!EC_POINT_oct2point(group, pub_point, raw_key_65bytes.data(), 65, NULL)) {
        Log_Debug(m_paraRef.log) << "Failed to set EC_POINT from raw data\n";
        EC_POINT_free(pub_point);
        EC_KEY_free(ec_key);
        return pem_vector;
    }
    
    // Set public key
    if (!EC_KEY_set_public_key(ec_key, pub_point)) {
        Log_Debug(m_paraRef.log) << "Failed to set public key\n";
        EC_POINT_free(pub_point);
        EC_KEY_free(ec_key);
        return pem_vector;
    }
    
    // Verify the key is valid
    if (!EC_KEY_check_key(ec_key)) {
        Log_Debug(m_paraRef.log) << "Invalid EC key\n";
        EC_POINT_free(pub_point);
        EC_KEY_free(ec_key);
        return pem_vector;
    }
    
    // Create EVP_PKEY
    EVP_PKEY *pkey = EVP_PKEY_new();
    if (!pkey || !EVP_PKEY_assign_EC_KEY(pkey, ec_key)) {
        Log_Debug(m_paraRef.log) << "Failed to create EVP_PKEY\n";
        if (pkey) EVP_PKEY_free(pkey);
        EC_POINT_free(pub_point);
        EC_KEY_free(ec_key);
        return pem_vector;
    }
    
    EC_POINT_free(pub_point);
    // ec_key is now owned by pkey, don't free it
    
    // Convert EVP_PKEY to PEM format
    BIO *bio = BIO_new(BIO_s_mem());
    if (!bio) {
        Log_Debug(m_paraRef.log) << "Error creating BIO\n";
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
    
    if (!PEM_write_bio_PUBKEY(bio, pkey)) {
        Log_Debug(m_paraRef.log) << "Error writing pkey to PEM\n";
        BIO_free(bio);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
    
    // Get PEM data from BIO
    char *pem_data = nullptr;
    long pem_len = BIO_get_mem_data(bio, &pem_data);
    if (pem_len <= 0 || !pem_data) {
        Log_Debug(m_paraRef.log) << "Failed to get PEM data from BIO\n";
        BIO_free(bio);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
    
    // Copy PEM data to vector
    pem_vector.assign(pem_data, pem_data + pem_len);
    
    // Cleanup
    BIO_free(bio);
    EVP_PKEY_free(pkey);
    
    Log_Debug(m_paraRef.log) << "Successfully converted raw ECDSA key to PEM format (" 
              << pem_vector.size() << " bytes)\n";
    
    return pem_vector;
}

// std::vector<uint8_t> get_ecdsa_hex( bosch::bsw::otaclient::ComponentParameterRef &m_paraRef ,const std::string &ecdsa_filePath) {
//     std::vector<uint8_t> ecdsa_hex{};
//     std::ifstream file(ecdsa_filePath);

//     if (file.is_open()) {
//         std::string line;
//         while (std::getline(file, line, ',')) {
//             // Trim whitespace
//             size_t start = line.find_first_not_of(" \t\n\r");
//             size_t end = line.find_last_not_of(" \t\n\r");
//             std::string token = (start == std::string::npos) ? "" : line.substr(start, end - start + 1);

//             // Remove 0x or 0X prefix if present
//             if (token.size() > 2 && (token[0] == '0') && (token[1] == 'x' || token[1] == 'X')) {
//                 token = token.substr(2);
//             }

//             uint32_t value;
//             std::stringstream ss(token);
//             ss >> std::hex >> value;

//             // Check for parsing errors and value range
//             if (ss.fail() || value > 0xFF) {
//                 Log_Debug(m_paraRef.log)  << "Invalid hex value in signature file: " << line << std::endl;
//                 file.close();
//                 return {};  // Return empty vector on error
//             }

//             ecdsa_hex.push_back(static_cast<uint8_t>(value));
//         }

//         file.close();
//         if (ecdsa_hex.empty()) {
//             Log_Debug(m_paraRef.log)  << "No valid data found in signature file" << std::endl;
//         }
//     } else {
//         Log_Debug(m_paraRef.log)  << "cannot open the signature file: " << ecdsa_filePath
//                   << std::endl;
//     }
//     return ecdsa_hex;
// }

static std::vector<uint8_t> read_file_data(bosch::bsw::otaclient::ComponentParameterRef &m_paraRef, const std::string &file_path)
{
    std::vector<uint8_t> buffer;

    FILE *fp = fopen(file_path.c_str(), "rb");
    if (fp == NULL) {
        Log_Debug(m_paraRef.log) << "Cannot open file: " << file_path << " (check if file exists and is readable)" << std::endl;
        return buffer;
    }

    // Get file size with error checking
    if (fseek(fp, 0, SEEK_END) != 0) {
        Log_Debug(m_paraRef.log) << "Failed to seek to end of file: " << file_path << std::endl;
        fclose(fp);
        return buffer;
    }
    
    long file_size = ftell(fp);
    if (file_size < 0) {
        Log_Debug(m_paraRef.log) << "Failed to get file size: " << file_path << std::endl;
        fclose(fp);
        return buffer;
    }
    
    // Handle zero-size files explicitly
    if (file_size == 0) {
        Log_Debug(m_paraRef.log) << "File is empty: " << file_path << std::endl;
        fclose(fp);
        return buffer; // Return empty vector for empty files
    }
    
    if (fseek(fp, 0, SEEK_SET) != 0) {
        Log_Debug(m_paraRef.log) << "Failed to seek to start of file: " << file_path << std::endl;
        fclose(fp);
        return buffer;
    }

    buffer.resize(static_cast<size_t>(file_size));
    size_t bytes_read = fread(buffer.data(), 1, static_cast<size_t>(file_size), fp);
    
    if (bytes_read != static_cast<size_t>(file_size)) {
        Log_Debug(m_paraRef.log) << "Warning: Expected " << file_size << " bytes, read " << bytes_read << " bytes from " << file_path << std::endl;
        // Could also check for ferror(fp) here to distinguish between EOF and read error
    }
    
    buffer.resize(bytes_read); // Resize to actual bytes read
    fclose(fp);
    return buffer;
}

EcdsaVerifyResult hsm_engine_pkey_ecdsa_verify(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef, const unsigned char *sig, size_t siglen,
                                   const unsigned char *tbs, size_t tbslen,
                                   const uint8_t *key, size_t keylen) {
    // Validate input parameters
    if (!sig || !tbs || !key || siglen == 0 || tbslen == 0 || keylen == 0) {
        Log_Debug(m_paraRef.log)  << "ECDSA verify: Invalid parameters\n";
        return EcdsaVerifyResult::E_INVALID_PARAMETERS;
    }
    
    // Log key information for debugging
    Log_Debug(m_paraRef.log) << "ECDSA verify: keylen=" << keylen << ", siglen=" << siglen << ", tbslen=" << tbslen << "\n";
    Log_Debug(m_paraRef.log) << "ECDSA verify: key first bytes: 0x" << std::hex << (int)key[0] << " 0x" << (int)key[1] << " 0x" << (int)key[2] << "\n";
    
    // Import the public key into HSM and get key ID
    int64_t key_id = -1;
    int64_t hb_res = HBST_OK;
    hb_key_meta_data *key_meta_data = nullptr;
    char key_path[] = "/storage/secure/temp_ecdsa_verify_key";
    char key_name[] = "temp_ecdsa_verify_key";
    int dig_len = 0;  // Add digest length variable like in test.cpp
    
    // Initialize secure storage
    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_init failed with code 0x" << std::hex << hb_res << "\n";
        return EcdsaVerifyResult::E_INIT_FAIL;
    }
    
    // Step 1: Store the key first
    key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylen + dig_len);
    if (key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to allocate memory for key metadata\n";
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_INIT_FAIL;
    }
    
    // Setup key metadata for ECDSA public key storage
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;  // Plain key
    key_meta_data->key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
    key_meta_data->keysize = 256;  // P256 curve
    key_meta_data->keydata_len = keylen;
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = 0;  // RPMB
    
    // Copy key data to metadata
    memcpy(key_meta_data->payload, key, keylen);
    
    // Store the key
    hb_res = hb_st_key_store(key_path, key_meta_data);
    if (hb_res < 0) {
        Log_Debug(m_paraRef.log) << "Failed to store ECDSA key, error code: 0x" << std::hex << hb_res << "\n";
        free(key_meta_data);
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_INIT_FAIL;
    }
    
    // Step 2: Import the stored key using the same metadata structure
    // Import key and get key ID
    key_id = hb_st_keydesc_import(key_path, key_meta_data, key_name);
    
    if (key_id < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import ECDSA key, error code: 0x" << std::hex << key_id << "\n";
        free(key_meta_data);
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_INIT_FAIL;
    }
    
    Log_Debug(m_paraRef.log) << "Successfully imported ECDSA key with ID: " << std::dec << key_id << "\n";
    
    // Step 3: Use the key ID for verification
    hb_akcipher_config akcipher_config;
    struct hb_akcipher_params akcipher_param;
    struct hb_crypto_st context;
    TEEC_Result ret;

    memset(&akcipher_config, 0, sizeof(hb_akcipher_config));
    
    // Use the key ID instead of raw key data
    akcipher_config.key = (uint8_t *)&key_id;
    akcipher_config.keylen = (uint32_t)sizeof(key_id);
    akcipher_config.mode = EN_MODE_VERIFY;
    akcipher_config.algo = TA_ALGO_ECDSA_P256;
    
    ret = hb_akcipher_init(&context, &akcipher_config);
    if (ret != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log)  << "ECDSA P256 init fail with error code 0x" << std::hex << ret << "\n";
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(key_path, key_meta_data);
        free(key_meta_data);
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_INIT_FAIL;
    }

    memset(&akcipher_param, 0, sizeof(hb_akcipher_params));
    akcipher_param.algo = TA_ALGO_ECDSA_P256;
    
    Log_Debug(m_paraRef.log)  << "hb_akcipher_verify\n";
    ret = hb_akcipher_verify(&context, &akcipher_param, tbs, tbslen, sig, siglen);
    
    // Always cleanup resources
    hb_akcipher_destroy(&context);
    
    // Cleanup key like in test.cpp
    hb_st_key_invalidate(key_id);
    hb_st_key_delete(key_path, key_meta_data);
    
    free(key_meta_data);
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
uint8_t calculateHash(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef, const std::string &file_path, const EVP_MD *hashFunction,
                      std::vector<uint8_t> &hash_str, 
                      const uint8_t* arrayData = nullptr, 
                      size_t arraySize = 0) {
    uint8_t rv = 1;
    
    // Input validation
    if (hashFunction == nullptr) {
        Log_Debug(m_paraRef.log)  << "Invalid hash function parameter\n";
        return rv;
    }
    
    unsigned int hashLength = EVP_MD_size(hashFunction);
    if (hashLength <= 0) {
        Log_Debug(m_paraRef.log)  << "Invalid hash length from hash function\n";
        return rv;
    }
    
    hash_str.resize(hashLength);
    
    bool isFileMode = (arrayData == nullptr);
    
    // Validate mode consistency
    if (!isFileMode && arraySize == 0) {
        Log_Debug(m_paraRef.log)  << "Array mode requires non-zero array size\n";
        return rv;
    }
    if (isFileMode && file_path.empty()) {
        Log_Debug(m_paraRef.log)  << "File mode requires non-empty file path\n";
        return rv;
    }
    const auto startTime = std::chrono::high_resolution_clock::now();
    
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (ctx == nullptr) {
        Log_Debug(m_paraRef.log)  << "Create ctx failed\n";
        return rv;
    }
    
    if (EVP_DigestInit_ex(ctx, hashFunction, NULL) != 1) {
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
        
        if (!file.eof()) {
            Log_Debug(m_paraRef.log)  << "Failed to read file.\n";
            file.close();
            EVP_MD_CTX_free(ctx);
            return rv;
        }
        
        std::streamsize remainingBytes = file.gcount();
        if (remainingBytes > 0) {
            if (EVP_DigestUpdate(ctx, buffer.data(), remainingBytes) != 1) {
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
    
    // // Display results
    // if (isFileMode) {
    //     Log_Debug(m_paraRef.log)  << "Finish to calculate the hash value of file " << file_path << std::endl;
    //     Log_Debug(m_paraRef.log)  << "SHA(" << file_path << ")= 0x";
    // } else {
    //     Log_Debug(m_paraRef.log)  << "Finish to calculate the hash value of array data\n";
    //     Log_Debug(m_paraRef.log)  << "SHA(array_data)= 0x";
    // }
    
    // // To use only 
    // // for (const auto &element : hash_str) {
    // //     Log_Debug(m_paraRef.log)  << std::setfill('0') << std::setw(2) << std::hex
    // //               << static_cast<int>(element);
    // // }
    // // Log_Debug(m_paraRef.log)  << std::endl;
    
    const auto endTime = std::chrono::high_resolution_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    Log_Debug(m_paraRef.log)  << "Time taken:" << std::dec << duration.count()
              << " milliseconds\n";
    
    EVP_MD_CTX_free(ctx);
    rv = 0;
    return rv;
}


SignatureVerifyResult signature_verify(bosch::bsw::otaclient::ComponentParameterRef & m_paraRef,int hash_alg,
                         std::string package_file_path,
                         std::string ecdsa_file_path) {
   // m_paraRef =m_paraRef1;
    // Input validation
    if (package_file_path.empty() || ecdsa_file_path.empty()) {
        Log_Debug(m_paraRef.log)  << "Invalid file paths provided\n";
        return SignatureVerifyResult::E_INVALID_FILE_PATHS;
    }
    
    const std::vector<uint8_t> ecdsa_hex = read_file_data(m_paraRef, ecdsa_file_path);
    
    // Check if file reading failed
    if (ecdsa_hex.empty()) {
        Log_Debug(m_paraRef.log)  << "Failed to read ECDSA file or file is empty\n";
        return SignatureVerifyResult::E_ECDSA_FILE_READ_FAIL;
    }
    
    // Validate minimum required size
    if (ecdsa_hex.size() < CONTAINER_SIGNATURE_OFFSET + 1) {
        Log_Debug(m_paraRef.log)  << "ECDSA data too small (" << ecdsa_hex.size() << " bytes). Minimum required: " << CONTAINER_SIGNATURE_OFFSET + 1 << " bytes\n";
        return SignatureVerifyResult::E_ECDSA_DATA_TOO_SMALL;
    }
    
    // Step 1: Extract certificate signature (bytes 223-286) 64 bytes
    std::vector<uint8_t> cert_signature_buffer;
    if (ecdsa_hex.size() >= CERT_SIGNATURE_OFFSET + CERT_SIGNATURE_SIZE) {
        cert_signature_buffer.assign(ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET, 
                                   ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET + CERT_SIGNATURE_SIZE);
        
        // Print the extracted certificate signature
        Log_Debug(m_paraRef.log) << "Extracted certificate signature (" << cert_signature_buffer.size() << " bytes): ";
        for (size_t i = 0; i < cert_signature_buffer.size(); ++i) {
            Log_Debug(m_paraRef.log) << "0x" << std::setfill('0') << std::setw(2) << std::hex 
                      << static_cast<int>(cert_signature_buffer[i]);
            if (i < cert_signature_buffer.size() - 1) {
                Log_Debug(m_paraRef.log) << " ";
            }
        }
        Log_Debug(m_paraRef.log) << std::dec << std::endl;
    } else {
        Log_Debug(m_paraRef.log)  << "ECDSA data too small for certificate signature extraction\n";
        return SignatureVerifyResult::E_CERT_SIGNATURE_EXTRACTION_FAIL;
    }
    
    // Step 2: Extract user certificate without signature (bytes 5-220)
    std::vector<uint8_t> user_cert_buffer;
    if (ecdsa_hex.size() >= CERT_CONTENT_END_OFFSET + 1) {
        user_cert_buffer.assign(ecdsa_hex.begin() + 5, ecdsa_hex.end() - CERT_SIGNATURE_SIZE - 3 - CERT_SIGNATURE_SIZE);
        
        // Print the extracted user certificate buffer
        Log_Debug(m_paraRef.log) << "Extracted user certificate buffer (" << user_cert_buffer.size() << " bytes): ";
        for (size_t i = 0; i < user_cert_buffer.size(); ++i) {
            Log_Debug(m_paraRef.log) << "0x" << std::setfill('0') << std::setw(2) << std::hex 
                      << static_cast<int>(user_cert_buffer[i]);
            if (i < user_cert_buffer.size() - 1) {
                Log_Debug(m_paraRef.log) << " ";
            }
        }
        Log_Debug(m_paraRef.log) << std::dec << std::endl;
    } else {
        Log_Debug(m_paraRef.log)  << "ECDSA data too small for content extraction\n";
        return SignatureVerifyResult::E_CONTENT_EXTRACTION_FAIL;
    }

    // Step 3: Calculate hash of user certificate without signature
    std::vector<uint8_t> user_cert_hash;
    uint8_t hash_result = calculateHash(m_paraRef,"", EVP_sha256(), user_cert_hash, 
                                       user_cert_buffer.data(), user_cert_buffer.size());
    if (hash_result != 0) {
        Log_Debug(m_paraRef.log)  << "Failed to calculate user certificate hash\n";
        return SignatureVerifyResult::E_USER_CERT_HASH_FAIL;
    }

    // Print the calculated user certificate hash
    Log_Debug(m_paraRef.log) << "Calculated user certificate hash (" << user_cert_hash.size() << " bytes): ";
    for (size_t i = 0; i < user_cert_hash.size(); ++i) {
        Log_Debug(m_paraRef.log) << "0x" << std::setfill('0') << std::setw(2) << std::hex 
                  << static_cast<int>(user_cert_hash[i]);
        if (i < user_cert_hash.size() - 1) {
            Log_Debug(m_paraRef.log) << " ";
        }
    }
    Log_Debug(m_paraRef.log) << std::dec << std::endl;


    // Step 4: Verify certificate signature using hardcodedroot public key
    EcdsaVerifyResult verify_result = hsm_engine_pkey_ecdsa_verify(m_paraRef,
        reinterpret_cast<const unsigned char *>(cert_signature_buffer.data()),
        cert_signature_buffer.size(),
        reinterpret_cast<const unsigned char *>(user_cert_hash.data()),
        user_cert_hash.size(),
        g_rootPubKey,
        (sizeof(g_rootPubKey)));

    // Step 5: If certificate signature is verified, extract public key and verify container
    if (verify_result == EcdsaVerifyResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log)  << "Certificate signature verification successful, extracting public key\n";
        
        // Extract public key with bounds checking
        std::vector<uint8_t> public_key_buffer;
        if (ecdsa_hex.size() >= PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE) {
            public_key_buffer.assign(ecdsa_hex.begin() + PUBLIC_KEY_OFFSET, 
                                    ecdsa_hex.begin() + PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE);
        } else {
            Log_Debug(m_paraRef.log)  << "ECDSA data too small for public key extraction\n";
            return SignatureVerifyResult::E_PUBLIC_KEY_EXTRACTION_FAIL;
        }
                
        Log_Debug(m_paraRef.log)  << "Public key extracted successfully, size: " << public_key_buffer.size() << " bytes\n";
        
        // Convert raw 65-byte public key to PEM format
        std::vector<uint8_t> public_key_pem_vector = convert_raw_ecdsa_to_pem(m_paraRef, public_key_buffer);
        if (public_key_pem_vector.empty()) {
            Log_Debug(m_paraRef.log) << "Failed to convert raw public key to PEM format\n";
            return SignatureVerifyResult::E_PUBLIC_KEY_EXTRACTION_FAIL;
        }
        
        // Print the PEM formatted public key
        Log_Debug(m_paraRef.log) << "PEM formatted public key (" << public_key_pem_vector.size() << " bytes): ";
        for (size_t i = 0; i < public_key_pem_vector.size(); ++i) {
            Log_Debug(m_paraRef.log) << "0x" << std::setfill('0') << std::setw(2) << std::hex 
                      << static_cast<int>(public_key_pem_vector[i]);
            if (i < public_key_pem_vector.size() - 1) {
                Log_Debug(m_paraRef.log) << " ";
            }
        }
        Log_Debug(m_paraRef.log) << std::dec << std::endl;
        
        // Step 6: Calculate hash of the container/package file
        std::vector<uint8_t> hash_str_container;
        uint8_t container_hash = calculateHash(m_paraRef,package_file_path, EVP_sha256(), hash_str_container);
        if (container_hash != 0) {
            Log_Debug(m_paraRef.log)  << "Failed to calculate container file hash\n";
            return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
        }
        
        // Print the calculated container hash
        Log_Debug(m_paraRef.log) << "Calculated container hash (" << hash_str_container.size() << " bytes): ";
        for (size_t i = 0; i < hash_str_container.size(); ++i) {
            Log_Debug(m_paraRef.log) << "0x" << std::setfill('0') << std::setw(2) << std::hex 
                      << static_cast<int>(hash_str_container[i]);
            if (i < hash_str_container.size() - 1) {
                Log_Debug(m_paraRef.log) << " ";
            }
        }
        Log_Debug(m_paraRef.log) << std::dec << std::endl;
        
        // Step 7: Extract container signature with bounds checking
        std::vector<uint8_t> container_signature_buffer;
        if (ecdsa_hex.size() > CONTAINER_SIGNATURE_OFFSET) {
            container_signature_buffer.assign(ecdsa_hex.begin() + CONTAINER_SIGNATURE_OFFSET, ecdsa_hex.end());
        } else {
            Log_Debug(m_paraRef.log)  << "ECDSA data too small for container signature extraction\n";
            return SignatureVerifyResult::E_CONTAINER_SIGNATURE_EXTRACTION_FAIL;
        }
        
        // Print the extracted container signature
        Log_Debug(m_paraRef.log) << "Extracted container signature (" << container_signature_buffer.size() << " bytes): ";
        for (size_t i = 0; i < container_signature_buffer.size(); ++i) {
            Log_Debug(m_paraRef.log) << "0x" << std::setfill('0') << std::setw(2) << std::hex 
                      << static_cast<int>(container_signature_buffer[i]);
            if (i < container_signature_buffer.size() - 1) {
                Log_Debug(m_paraRef.log) << " ";
            }
        }
        Log_Debug(m_paraRef.log) << std::dec << std::endl;
        
        // Step 8: Verify container signature using extracted public key
        EcdsaVerifyResult verify_result_container = hsm_engine_pkey_ecdsa_verify(m_paraRef,
            reinterpret_cast<const unsigned char *>(container_signature_buffer.data()),
            container_signature_buffer.size(),
            reinterpret_cast<const unsigned char *>(hash_str_container.data()),
            hash_str_container.size(),
            public_key_pem_vector.data(),
            public_key_pem_vector.size());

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