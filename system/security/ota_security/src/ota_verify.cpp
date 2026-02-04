#include <string>
#include <iostream>
#include <sstream>
#include <memory>
#include <vector>
#include <openssl/evp.h>
#include <unistd.h>
#include <fcntl.h>
#include <fstream>
#include <chrono>
#include <iomanip>
#include "ota_verify.hpp"
#include "hb_st_key_manager.h"
#include "hsm_crypto_interface.h"
#include "stdlib.h"
#include "stdio.h"
#include <iomanip>

#include <openssl/pem.h>
#include <openssl/core_dispatch.h>
#include <openssl/core_names.h>
#include <openssl/ecdsa.h>
#include <openssl/obj_mac.h>

#include <openssl/provider.h>


#define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */

// Root public key file path - can be modified as needed
const char* g_rootPubKeyPath = "/ota/root_public_key.pem";

static size_t read_file_data(bosch::bsw::otaclient::ComponentParameterRef &m_paraRef, const unsigned char *filepath, unsigned char *buffer, size_t buflen)
{
	FILE *fp = NULL;
	size_t ret;

	fp = fopen((const char *)filepath, "r");
	if (fp == NULL) {
		Log_Debug(m_paraRef.log) << "Unknown filepath " << filepath << std::endl;
		return 0;
	}
	ret = fread(buffer, 1, buflen, fp);
	fclose(fp);
	return ret;
}

static int der_to_raw_ecdsa256(const unsigned char* der_sig, size_t der_len, unsigned char* raw_sig) {
    ECDSA_SIG* sig = NULL;
    const BIGNUM *r_bn = NULL, *s_bn = NULL;
    int r_len, s_len;
    int ret = -1;

    sig = d2i_ECDSA_SIG(NULL, &der_sig, der_len);
    if (sig == NULL) {
        goto cleanup;
    }

    ECDSA_SIG_get0(sig, &r_bn, &s_bn);
    if (r_bn == NULL || s_bn == NULL) {
        goto cleanup;
    }

    r_len = BN_num_bytes(r_bn);
    s_len = BN_num_bytes(s_bn);

    if (r_len != 32 || s_len != 32) {
        goto cleanup;
    }

    BN_bn2bin(r_bn, raw_sig + (32 - r_len));
    BN_bn2bin(s_bn, raw_sig + 64 - s_len);

    ret = 0;

cleanup:
    if (sig) {
        ECDSA_SIG_free(sig);
    }
    return ret;
}

// int64_t Ecdsa256_sample(bosch::bsw::otaclient::ComponentParameterRef &m_paraRef)
// {
// 	int64_t ret;
// 	hb_key_meta_data *key_meta_data = NULL;
// 	ret = hb_st_key_init(NULL, NULL);
// 	if (ret != 0) {
// 		return ret;
// 	}

// 	int64_t ecdsa256_pub_keyid;

// 	unsigned char *ecdsa256_pub_path = (unsigned char *)"/ota/ecdsa_public_key.pem";
// 	unsigned char *ecdsa256_sig_path = (unsigned char *)"/ota/signature.bin";
// 	unsigned char *data_path = (unsigned char *)"/ota/data.txt";

// 	unsigned char ecdsa256_pub[512] = {0};
// 	unsigned char ecdsa256_sig_der[100] = {0};
// 	unsigned char ecdsa256_sig_raw[64] = {0};
// 	unsigned char data[64] = {0};
// 	unsigned char data_hash[64] = {0};

// 	size_t pub_len;
// 	size_t sig_len;
// 	size_t data_len;

// 	int dig_len = 0;

// 	pub_len = read_file_data(m_paraRef,ecdsa256_pub_path, ecdsa256_pub, 512);
// 	if (pub_len == 0) {
// 		ret = -1;
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 	}

// 	//print public key
// 	Log_Debug(m_paraRef.log) << "ecdsa256_pub: ";
// 	for (size_t i = 0; i < pub_len; i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(ecdsa256_pub[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

// 	sig_len = read_file_data(m_paraRef, ecdsa256_sig_path, ecdsa256_sig_der, 100);
// 	if (sig_len == 0) {
// 		ret = -1;
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 	}

// 	//print der signature
// 	Log_Debug(m_paraRef.log) << "ecdsa256_sig_der: ";
// 	for (size_t i = 0; i < sig_len; i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(ecdsa256_sig_der[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

// 	ret = der_to_raw_ecdsa256(ecdsa256_sig_der, sig_len, ecdsa256_sig_raw);
// 	if (ret != 0) {
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 	}

// 	//print raw signature
// 	Log_Debug(m_paraRef.log) << "ecdsa256_sig_raw: ";
// 	for (size_t i = 0; i < sizeof(ecdsa256_sig_raw); i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(ecdsa256_sig_raw[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

// 	data_len = read_file_data(m_paraRef,data_path, data, 64);
// 	if (data_len == 0) {
// 		ret = -1;
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 	}

// 	//print data
// 	Log_Debug(m_paraRef.log) << "data: ";
// 	for (size_t i = 0; i < data_len; i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(data[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

//     return ret;
// }


std::vector<uint8_t> get_ecdsa_hex( bosch::bsw::otaclient::ComponentParameterRef &m_paraRef ,const std::string &ecdsa_filePath) {
    std::vector<uint8_t> ecdsa_hex{};
    std::ifstream file(ecdsa_filePath);

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line, ',')) {
            // Trim whitespace
            size_t start = line.find_first_not_of(" \t\n\r");
            size_t end = line.find_last_not_of(" \t\n\r");
            std::string token = (start == std::string::npos) ? "" : line.substr(start, end - start + 1);

            // Remove 0x or 0X prefix if present
            if (token.size() > 2 && (token[0] == '0') && (token[1] == 'x' || token[1] == 'X')) {
                token = token.substr(2);
            }

            uint32_t value;
            std::stringstream ss(token);
            ss >> std::hex >> value;

            // Check for parsing errors and value range
            if (ss.fail() || value > 0xFF) {
                Log_Debug(m_paraRef.log)  << "Invalid hex value in signature file: " << line << std::endl;
                file.close();
                return {};  // Return empty vector on error
            }

            ecdsa_hex.push_back(static_cast<uint8_t>(value));
        }

        file.close();
        if (ecdsa_hex.empty()) {
            Log_Debug(m_paraRef.log)  << "No valid data found in signature file" << std::endl;
        }
    } else {
        Log_Debug(m_paraRef.log)  << "cannot open the signature file: " << ecdsa_filePath
                  << std::endl;
    }
    return ecdsa_hex;
}

int ecdsa_verify_hsm_crypto(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef, 
                           unsigned char *src, size_t src_len,
                           unsigned char *key, uint32_t keylen,
                           unsigned char *sig, size_t sig_len)
{
    TEEC_Result result;
    struct hb_crypto_st context;
    hb_akcipher_config config;
    struct hb_akcipher_params akcipher_param;

    memset(&config, 0, sizeof(config));

    config.algo = TA_ALGO_ECDSA_P256;
    config.mode = EN_MODE_VERIFY;
    config.key = key;
    config.keylen = keylen;

    result = hb_akcipher_init(&context, &config);
    if (result != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Failed to initialize ecdsa verify context: 0x" << std::hex << result << "\n";
        return result;
    }

    Log_Debug(m_paraRef.log) << "Init done\n";
    memset(&akcipher_param, 0, sizeof(akcipher_param));

    akcipher_param.algo = TA_ALGO_ECDSA_P256;

    result = hb_akcipher_verify(&context, &akcipher_param, src, src_len, sig, sig_len);
    if (result != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Failed to ecdsa verify: 0x" << std::hex << result << "\n";
        hb_akcipher_destroy(&context);
        return result;
    } else {
        Log_Debug(m_paraRef.log) << "ECDSA verify success\n";
    }

    hb_akcipher_destroy(&context);

    return TEEC_SUCCESS;
}

EcdsaVerifyResult hsm_ecdsa_verify_with_key_management(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef, 
                                                      const unsigned char *sig, size_t siglen,
                                                      const unsigned char *tbs, size_t tbslen,
                                                      const uint8_t *key, size_t keylen) {
    // Validate input parameters
    if (!sig || !tbs || !key || siglen == 0 || tbslen == 0 || keylen == 0) {
        Log_Debug(m_paraRef.log) << "ECDSA verify: Invalid parameters\n";
        return EcdsaVerifyResult::E_INVALID_PARAMETERS;
    }
    
    // Log information for debugging
    Log_Debug(m_paraRef.log) << "ECDSA verify: keylen=" << keylen << ", siglen=" << siglen << ", tbslen=" << tbslen << "\n";
    
    int64_t ret;
    hb_key_meta_data *key_meta_data = NULL;
    ret = hb_st_key_init(NULL, NULL);
    if (ret != 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_init failed with code 0x" << std::hex << ret << "\n";
        return EcdsaVerifyResult::E_INIT_FAIL;
    }

    int64_t ecdsa256_pub_keyid;
    char key_path[] = "/storage/secure/temp_ecdsa_verify_key";
    char key_name[] = "temp_ecdsa_verify_key";
    int dig_len = 0;

    // Store the ecdsa256 pub key into RPMB (following test.cpp pattern exactly)
    Log_Debug(m_paraRef.log) << "store the ecdsa256 pub key into RPMB\n";
    key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylen + dig_len);
    if (key_meta_data == NULL) {
        ret = -1;
        Log_Debug(m_paraRef.log) << "Failed to allocate memory for key metadata\n";
        goto __exit;
    }
    
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + dig_len);
    key_meta_data->version     = 0xbadbeef;
    key_meta_data->key_src     = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;
    key_meta_data->key_type    = TEE_TYPE_ECDSA_PUBLIC_KEY;
    key_meta_data->keysize     = 256;
    key_meta_data->keydata_len = keylen;
    key_meta_data->digest_len  = dig_len;
    key_meta_data->store_mode  = 0;  // RPMB
    memcpy(key_meta_data->payload, key, keylen);

    ret = hb_st_key_store(key_path, key_meta_data);
    if (ret != 0) {
        Log_Debug(m_paraRef.log) << "Failed to store ECDSA key, error code: 0x" << std::hex << ret << "\n";
        goto __exit;
    }

    // Import the ecdsa256 pub key into HSM and get keyid (following test.cpp pattern)
    Log_Debug(m_paraRef.log) << "import the ecdsa256 pub key into HSM and get keyid\n";
    ecdsa256_pub_keyid = hb_st_keydesc_import(key_path, key_meta_data, key_name);
    if (ecdsa256_pub_keyid < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import ECDSA key, error code: 0x" << std::hex << ecdsa256_pub_keyid << "\n";
        ret = ecdsa256_pub_keyid;
        goto __exit;
    } else {
        Log_Debug(m_paraRef.log) << "ecdsa_pub keyid = " << std::dec << ecdsa256_pub_keyid << "\n";
    }

    // Using keyid to verify signature (following test.cpp pattern exactly)
    Log_Debug(m_paraRef.log) << "using keyid to verify signature\n";
    ret = ecdsa_verify_hsm_crypto(m_paraRef, (unsigned char*)tbs, tbslen, 
                                 (unsigned char *)&ecdsa256_pub_keyid, sizeof(ecdsa256_pub_keyid), 
                                 (unsigned char*)sig, siglen);
    if (ret) {
        Log_Debug(m_paraRef.log) << "ecdsa256 verify fail with error code: 0x" << std::hex << ret << "\n";
        ret = -6;
        goto __exit;
    }

    // Release the keyid and remove the key from RPMB (following test.cpp pattern)
    Log_Debug(m_paraRef.log) << "release the keyid and remove the key from RPMB\n";
    ret = hb_st_key_invalidate(ecdsa256_pub_keyid);
    if (ret != 0) {
        Log_Debug(m_paraRef.log) << "Failed to invalidate key, error code: 0x" << std::hex << ret << "\n";
        goto __exit;
    }

    ret = hb_st_key_delete(key_path, key_meta_data);
    if (ret != 0) {
        Log_Debug(m_paraRef.log) << "Failed to delete key, error code: 0x" << std::hex << ret << "\n";
    }

__exit:
    if (key_meta_data != NULL)
        free(key_meta_data);

    hb_st_key_deinit();
    
    if (ret == 0) {
        Log_Debug(m_paraRef.log) << "ECDSA P256 verify success\n";
        return EcdsaVerifyResult::E_SUCCESS;
    } else {
        Log_Debug(m_paraRef.log) << "ECDSA P256 verify fail\n";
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
    
    const std::vector<uint8_t> ecdsa_hex = get_ecdsa_hex(m_paraRef,ecdsa_file_path);
    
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
    
    // Step 2: Extract user certificate without signature (bytes 0-220)
    std::vector<uint8_t> user_cert_buffer;
    if (ecdsa_hex.size() >= CERT_CONTENT_END_OFFSET + 1) {
        user_cert_buffer.assign(ecdsa_hex.begin(), ecdsa_hex.end() - CERT_SIGNATURE_SIZE - 3 - CERT_SIGNATURE_SIZE);
        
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


    // Step 4: Read root public key from file and verify certificate signature
    unsigned char root_pub_key[512] = {0};
    size_t root_pub_len = read_file_data(m_paraRef,(const unsigned char *)g_rootPubKeyPath, root_pub_key, 512);
    if (root_pub_len == 0) {
        Log_Debug(m_paraRef.log) << "Failed to read root public key from file: " << g_rootPubKeyPath << std::endl;
        return SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Root public key loaded successfully, size: " << root_pub_len << " bytes" << std::endl;

    unsigned char hash[32] = {0};
    
    EcdsaVerifyResult verify_result = hsm_ecdsa_verify_with_key_management(m_paraRef,
        reinterpret_cast<const unsigned char *>(cert_signature_buffer.data()),
        cert_signature_buffer.size(),
        reinterpret_cast<const unsigned char *>(user_cert_hash.data()),
        user_cert_hash.size(),
        root_pub_key,
        root_pub_len);

    // Step 5: If certificate signature is verified, extract public key and verify container
    if (verify_result == EcdsaVerifyResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log)  << "Certificate signature verification successful, extracting public key\n";
        
        // Extract public key with bounds checking
        std::vector<uint8_t> public_key_buffer;
        if (ecdsa_hex.size() >= PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE) {
            public_key_buffer.assign(ecdsa_hex.begin() + PUBLIC_KEY_OFFSET + 1, 
                                    ecdsa_hex.begin() + PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE); //+1 is added to skip the first byte from certificate
        } else {
            Log_Debug(m_paraRef.log)  << "ECDSA data too small for public key extraction\n";
            return SignatureVerifyResult::E_PUBLIC_KEY_EXTRACTION_FAIL;
        }
                
        Log_Debug(m_paraRef.log)  << "Public key extracted successfully, size: " << public_key_buffer.size() << " bytes\n";
        
        // Step 6: Calculate hash of the container/package file
        std::vector<uint8_t> hash_str_container;
        uint8_t container_hash = calculateHash(m_paraRef,package_file_path, EVP_sha256(), hash_str_container);
        if (container_hash != 0) {
            Log_Debug(m_paraRef.log)  << "Failed to calculate container file hash\n";
            return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
        }
        
        // Step 7: Extract container signature with bounds checking
        std::vector<uint8_t> container_signature_buffer;
        if (ecdsa_hex.size() > CONTAINER_SIGNATURE_OFFSET) {
            container_signature_buffer.assign(ecdsa_hex.begin() + CONTAINER_SIGNATURE_OFFSET, ecdsa_hex.end());
        } else {
            Log_Debug(m_paraRef.log)  << "ECDSA data too small for container signature extraction\n";
            return SignatureVerifyResult::E_CONTAINER_SIGNATURE_EXTRACTION_FAIL;
        }
        
        // Step 8: Verify container signature using extracted public key
        EcdsaVerifyResult verify_result_container = hsm_ecdsa_verify_with_key_management(m_paraRef,
            reinterpret_cast<const unsigned char *>(container_signature_buffer.data()),
            container_signature_buffer.size(),
            reinterpret_cast<const unsigned char *>(hash_str_container.data()),
            hash_str_container.size(),
            public_key_buffer.data(),
            public_key_buffer.size());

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