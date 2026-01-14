// #include <string>
// #include <iostream>
// #include <sstream>
// #include <memory>
// #include <vector>
// #include <openssl/evp.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <fstream>
// #include <chrono>
// #include <iomanip>

// #include <hsm_crypto_interface.h>
// #include <openssl/aes.h>

// #define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */

// uint8_t g_rootPubKey[65] = {0x04, 0x64, 0x7C, 0x81, 0xE3, 0x80,
//         0x27, 0x73, 0x49, 0x9B, 0xB1, 0x23, 0x2F, 0x18, 0xCA, 0xD2, 0x6A, 0x61, 0x55, 0x19, 0x2A, 0xFC,
//         0x2B, 0x19, 0x11, 0xD9, 0x4E, 0x14, 0x60, 0x14, 0x90, 0x9E, 0xE6, 0x67, 0x51, 0x1E, 0xB2, 0x69,
//         0x61, 0x3A, 0xF1, 0x99, 0x91, 0xEB, 0xF8, 0x2A, 0x58, 0xB9, 0x78, 0x79, 0x1D, 0xB9, 0x9E, 0xED,
//         0xE3, 0x13, 0xFF, 0xF1, 0x73, 0x58, 0x7E, 0x1B, 0xB7, 0x3E, 0xA0};

// std::vector<uint8_t> get_ecdsa_hex(const std::string &ecdsa_filePath) {
//     std::vector<uint8_t> ecdsa_hex{};
//     std::ifstream file(ecdsa_filePath);

//     if (file.is_open()) {
//         std::string line;
//         while (std::getline(file, line, ',')) {
//             std::stringstream ss(line);
//             uint32_t value;  // Use uint32_t to detect overflow
//             ss >> std::hex >> value;
            
//             // Check for parsing errors and value range
//             if (ss.fail() || value > 0xFF) {
//                 std::cout << "Invalid hex value in signature file: " << line << std::endl;
//                 file.close();
//                 return {};  // Return empty vector on error
//             }
            
//             ecdsa_hex.push_back(static_cast<uint8_t>(value));
//         }

//         file.close();
//         if (ecdsa_hex.empty()) {
//             std::cout << "No valid data found in signature file" << std::endl;
//         }
//     } else {
//         std::cout << "cannot open the signature file: " << ecdsa_filePath
//                   << std::endl;
//     }
//     return ecdsa_hex;
// }


// int hsm_engine_pkey_ecdsa_verify(const unsigned char *sig, size_t siglen,
//                                    const unsigned char *tbs, size_t tbslen,
//                                    const uint8_t *key, size_t keylen) {
//     // Validate input parameters
//     if (!sig || !tbs || !key || siglen == 0 || tbslen == 0 || keylen == 0) {
//         std::cout << "ECDSA verify: Invalid parameters\n";
//         return 1;
//     }
    
//     hb_akcipher_config akcipher_config;
//     struct hb_akcipher_params akcipher_param;
//     struct hb_crypto_st context;
//     TEEC_Result ret;

//     memset(&akcipher_config, 0, sizeof(hb_akcipher_config));
//     memset(&akcipher_param, 0, sizeof(hb_akcipher_params));
    
//     // Use the provided key parameter
//     akcipher_config.key = (uint8_t *)key;
//     akcipher_config.keylen = (uint32_t)keylen;
//     akcipher_config.mode = EN_MODE_VERIFY;
//     akcipher_config.algo = TA_ALGO_ECDSA_P256;
//     akcipher_param.algo = TA_ALGO_ECDSA_P256;
    
//     ret = hb_akcipher_init(&context, &akcipher_config);
//     if (ret != TEEC_SUCCESS) {
//         std::cout << "ECDSA P256 init fail with error code 0x" << std::hex << ret << "\n";
//         return 1;
//     }
    
//     std::cout << "hb_akcipher_verify\n";
//     ret = hb_akcipher_verify(&context, &akcipher_param, tbs, tbslen, sig,
//                                   siglen);
    
//     // Always cleanup resources
//     hb_akcipher_destroy(&context);
    
//     if (ret == TEEC_SUCCESS) {
//         std::cout << "ECDSA P256 verify success\n";
//         return 0;
//     }
//     else {
//         std::cout << "ECDSA P256 verify fail with error code 0x" << std::hex << ret << "\n";
//         return 1;
//     }
// }

// int hsm_engine_aes_ctr_decrypt(const std::string &input_file_path,
//                                const std::string &output_file_path,
//                                const uint8_t *key, size_t keylen,
//                                const uint8_t *iv, size_t ivlen) {
//     // Validate input parameters
//     if (input_file_path.empty() || output_file_path.empty() || !key || !iv || keylen == 0 || ivlen == 0) {
//         std::cout << "AES CTR 256 decrypt: Invalid parameters\n";
//         return 1;
//     }
    
//     hb_skcipher_config skcipher_config;
//     struct hb_crypto_st context;
//     TEEC_Result ret;

//     // Validate parameters
//     if (keylen != 32) {  // AES-256 requires 32-byte key
//         std::cout << "AES CTR 256 decrypt: Invalid key length. Expected 32 bytes, got " 
//                   << keylen << " bytes\n";
//         return 1;
//     }
    
//     if (ivlen != 16) {   // AES CTR requires 16-byte IV
//         std::cout << "AES CTR 256 decrypt: Invalid IV length. Expected 16 bytes, got " 
//                   << ivlen << " bytes\n";
//         return 1;
//     }

//     // Check if input file exists
//     if (access(input_file_path.c_str(), F_OK) == -1) {
//         std::cout << "AES CTR 256 decrypt: Input file " << input_file_path 
//                   << " does not exist\n";
//         return 1;
//     }

//     memset(&skcipher_config, 0, sizeof(hb_skcipher_config));
//     memset(&context, 0, sizeof(hb_crypto_st));
    
//     // Configure AES CTR 256 decryption
//     skcipher_config.key = (uint8_t*)key;  // Cast away const - required by HSM API
//     skcipher_config.keylen = (uint32_t)keylen;
//     skcipher_config.iv = (uint8_t*)iv;    // Cast away const - required by HSM API
//     skcipher_config.ivlen = (uint32_t)ivlen;
//     skcipher_config.mode = EN_MODE_DECRYPT;
//     skcipher_config.algo = TA_ALGO_AES_CTR;
    
//     ret = hb_skcipher_init(&context, &skcipher_config);
//     if (ret != TEEC_SUCCESS) {
//         std::cout << "AES CTR 256 decrypt: Failed to initialize HSM context with error code 0x" 
//                   << std::hex << ret << "\n";
//         return 1;
//     }

//     // Open input file for reading
//     std::ifstream input_file(input_file_path, std::ios::binary);
//     if (!input_file.is_open()) {
//         std::cout << "AES CTR 256 decrypt: Failed to open input file " 
//                   << input_file_path << "\n";
//         hb_skcipher_destroy(&context);
//         return 1;
//     }

//     // Open output file for writing
//     std::ofstream output_file(output_file_path, std::ios::binary);
//     if (!output_file.is_open()) {
//         std::cout << "AES CTR 256 decrypt: Failed to open output file " 
//                   << output_file_path << "\n";
//         input_file.close();
//         hb_skcipher_destroy(&context);
//         return 1;
//     }

//     std::cout << "AES CTR 256 decrypt: Starting decryption from " << input_file_path 
//               << " to " << output_file_path << "\n";

//     const auto start_time = std::chrono::high_resolution_clock::now();
    
//     // Process file in chunks for streamline approach
//     const size_t buffer_size = FILE_BUFFER_SIZE;
//     std::vector<uint8_t> input_buffer(buffer_size);
//     std::vector<uint8_t> output_buffer(buffer_size);
//     size_t total_processed = 0;
    
//     // Read and process chunks until end of file
//     while (true) {
//         input_file.read(reinterpret_cast<char*>(input_buffer.data()), buffer_size);
//         std::streamsize bytes_read = input_file.gcount();
        
//         // If no bytes were read, we're done
//         if (bytes_read <= 0) {
//             break;
//         }
        
//         size_t output_len = buffer_size;
//         ret = hb_skcipher_update(&context, input_buffer.data(), bytes_read,
//                                 output_buffer.data(), &output_len);
//         if (ret != TEEC_SUCCESS) {
//             std::cout << "AES CTR 256 decrypt: Failed to decrypt chunk with error code 0x" 
//                       << std::hex << ret << "\n";
//             input_file.close();
//             output_file.close();
//             hb_skcipher_destroy(&context);
//             return 1;
//         }
        
//         // Validate output length
//         if (output_len > buffer_size) {
//             std::cout << "AES CTR 256 decrypt: Output buffer overflow detected\n";
//             input_file.close();
//             output_file.close();
//             hb_skcipher_destroy(&context);
//             return 1;
//         }
        
//         output_file.write(reinterpret_cast<char*>(output_buffer.data()), output_len);
//         if (output_file.fail()) {
//             std::cout << "AES CTR 256 decrypt: Failed to write to output file\n";
//             input_file.close();
//             output_file.close();
//             hb_skcipher_destroy(&context);
//             return 1;
//         }
        
//         total_processed += output_len;
        
//     }
    
//     // Check for read errors (excluding EOF which is expected)
//     if (input_file.bad()) {
//         std::cout << "AES CTR 256 decrypt: Failed to read input file\n";
//         input_file.close();
//         output_file.close();
//         hb_skcipher_destroy(&context);
//         return 1;
//     }
    
//     // Finalize decryption (for CTR mode, final typically doesn't add data)
//     size_t final_len = 0;
//     ret = hb_skcipher_final(&context, nullptr, 0, nullptr, &final_len);
//     if (ret != TEEC_SUCCESS) {
//         std::cout << "AES CTR 256 decrypt: Failed to finalize decryption with error code 0x" 
//                   << std::hex << ret << "\n";
//         input_file.close();
//         output_file.close();
//         hb_skcipher_destroy(&context);
//         return 1;
//     }

//     input_file.close();
//     output_file.close();
//     hb_skcipher_destroy(&context);

//     const auto end_time = std::chrono::high_resolution_clock::now();
//     const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
//         end_time - start_time);

//     std::cout << "AES CTR 256 decrypt: Successfully decrypted " << total_processed 
//               << " bytes in " << std::dec << duration.count() << " milliseconds\n";
    
//     return 0;
// }

// // Unified function that can handle both file path and array data
// // For file: pass file_path, leave arrayData=nullptr (default)
// // For array: pass empty string for file_path, set arrayData and arraySize
// uint8_t calculateHash(const std::string &file_path, const EVP_MD *hashFunction,
//                       std::vector<uint8_t> &hash_str, 
//                       const uint8_t* arrayData = nullptr, 
//                       size_t arraySize = 0) {
//     uint8_t rv = 1;
    
//     // Input validation
//     if (hashFunction == nullptr) {
//         std::cout << "Invalid hash function parameter\n";
//         return rv;
//     }
    
//     unsigned int hashLength = EVP_MD_size(hashFunction);
//     if (hashLength <= 0) {
//         std::cout << "Invalid hash length from hash function\n";
//         return rv;
//     }
    
//     hash_str.resize(hashLength);
    
//     bool isFileMode = (arrayData == nullptr);
    
//     // Validate mode consistency
//     if (!isFileMode && arraySize == 0) {
//         std::cout << "Array mode requires non-zero array size\n";
//         return rv;
//     }
//     if (isFileMode && file_path.empty()) {
//         std::cout << "File mode requires non-empty file path\n";
//         return rv;
//     }
//     const auto startTime = std::chrono::high_resolution_clock::now();
    
//     EVP_MD_CTX *ctx = EVP_MD_CTX_new();
//     if (ctx == nullptr) {
//         std::cout << "Create ctx failed\n";
//         return rv;
//     }
    
//     if (EVP_DigestInit_ex(ctx, hashFunction, NULL) != 1) {
//         std::cout << "Failed to do EVP_DigestInit_ex.\n";
//         EVP_MD_CTX_free(ctx);
//         return rv;
//     }
    
//     if (isFileMode) {
//         // File processing mode - retain all original logic
//         const char *temp_file_path = file_path.c_str();
//         if (access(temp_file_path, F_OK) == -1) {
//             std::cout << "File " << temp_file_path << "does not exist\n";
//             EVP_MD_CTX_free(ctx);
//             return rv;
//         }
        
//         std::ifstream file{temp_file_path, std::ios::binary};
//         if (!(file.is_open())) {
//             std::cout << "Open file" << file_path.c_str() << "failed\n";
//             EVP_MD_CTX_free(ctx);
//             return rv;
//         } else {
//             std::cout << "Open file" << file_path.c_str() << "success\n";
//         }
        
//         const size_t bufferSize{FILE_BUFFER_SIZE};
//         std::vector<char> buffer(bufferSize);
//         while (file.read(buffer.data(), bufferSize)) {
//             if (EVP_DigestUpdate(ctx, buffer.data(), bufferSize) != 1) {
//                 std::cout << "EVP_DigestUpdate failed.\n";
//                 file.close();
//                 EVP_MD_CTX_free(ctx);
//                 return rv;
//             }
//         }
        
//         if (!file.eof()) {
//             std::cout << "Failed to read file.\n";
//             file.close();
//             EVP_MD_CTX_free(ctx);
//             return rv;
//         }
        
//         std::streamsize remainingBytes = file.gcount();
//         if (remainingBytes > 0) {
//             if (EVP_DigestUpdate(ctx, buffer.data(), remainingBytes) != 1) {
//                 std::cout << "EVP_DigestUpdate failed.\n";
//                 file.close();
//                 EVP_MD_CTX_free(ctx);
//                 return rv;
//             }
//         }
//         file.close();
//     } else {
//         // Array processing mode
//         if (arraySize == 0 || arrayData == nullptr) {
//             std::cout << "Invalid array data or size\n";
//             EVP_MD_CTX_free(ctx);
//             return rv;
//         }
        
//         std::cout << "Processing array data of size " << arraySize << " bytes\n";
//         if (EVP_DigestUpdate(ctx, arrayData, arraySize) != 1) {
//             std::cout << "EVP_DigestUpdate failed.\n";
//             EVP_MD_CTX_free(ctx);
//             return rv;
//         }
//     }
    
//     // Finalize hash calculation
//     if (EVP_DigestFinal_ex(ctx, hash_str.data(), &hashLength) != 1) {
//         std::cout << "Failed to finalize EVP_DigestFinal_ex.\n";
//         EVP_MD_CTX_free(ctx);
//         return rv;
//     }
    
//     // Display results
//     // if (isFileMode) {
//     //     std::cout << "Finish to calculate the hash value of file " << file_path << std::endl;
//     //     std::cout << "SHA(" << file_path << ")= 0x";
//     // } else {
//     //     std::cout << "Finish to calculate the hash value of array data\n";
//     //     std::cout << "SHA(array_data)= 0x";
//     // }
    
//     // To use only 
//     // for (const auto &element : hash_str) {
//     //     std::cout << std::setfill('0') << std::setw(2) << std::hex
//     //               << static_cast<int>(element);
//     // }
//     // std::cout << std::endl;
    
//     const auto endTime = std::chrono::high_resolution_clock::now();
//     const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
//         endTime - startTime);
//     std::cout << "Time taken:" << std::dec << duration.count()
//               << " milliseconds\n";
    
//     EVP_MD_CTX_free(ctx);
//     rv = 0;
//     return rv;
// }

// uint8_t decrypt_and_signature_verify(int hash_alg,
//                          const std::string &package_file_path,
//                          const std::string &ecdsa_file_path,
//                          const uint8_t *aes_key, size_t aes_keylen,
//                          const uint8_t *aes_iv, size_t aes_ivlen) {
//     // Validate input parameters
//     if (package_file_path.empty() || ecdsa_file_path.empty() || !aes_key || !aes_iv) {
//         std::cout << "decrypt_and_signature_verify: Invalid parameters\n";
//         return 1;
//     }
    
//     // Validate AES parameters
//     if (aes_keylen != 32) {
//         std::cout << "decrypt_and_signature_verify: Invalid AES key length. Expected 32 bytes, got " 
//                   << aes_keylen << " bytes\n";
//         return 1;
//     }
    
//     if (aes_ivlen != 16) {
//         std::cout << "decrypt_and_signature_verify: Invalid AES IV length. Expected 16 bytes, got " 
//                   << aes_ivlen << " bytes\n";
//         return 1;
//     }
    
//     // These offsets are based on the specific certificate/container format:
//     // - Certificate signature starts at byte 223 and is 64 bytes long (ECDSA P256)
//     // - Public key is located at byte 67 (+1 to skip format byte) and is 64 bytes
//     // - Container signature starts at byte 287
//     // - Certificate content (without signature) ends at byte 220
//     const size_t CERT_SIGNATURE_OFFSET = 223;
//     const size_t CERT_SIGNATURE_SIZE = 64;    // Typical ECDSA P256 signature size
//     const size_t PUBLIC_KEY_OFFSET = 67;
//     const size_t PUBLIC_KEY_SIZE = 65;        // Typical ECDSA P256 public key size (uncompressed)
//     const size_t CONTAINER_SIGNATURE_OFFSET = 287;
//     const size_t CONTENT_END_OFFSET = 222;
    
//     // Step 0: Decrypt the package file first
//     std::cout << "Starting decryption of package file: " << package_file_path << "\n";
//     std::string decrypted_package_path = package_file_path + ".decrypted";
    
//     int decrypt_result = hsm_engine_aes_ctr_decrypt(package_file_path, 
//                                                    decrypted_package_path,
//                                                    aes_key, aes_keylen,
//                                                    aes_iv, aes_ivlen);
    
//     if (decrypt_result != 0) {
//         std::cout << "Package decryption failed, aborting verification process\n";
//         return 1;
//     }
    
//     std::cout << "Package decryption successful, proceeding with signature verification\n";
    
//     const std::vector<uint8_t> ecdsa_hex = get_ecdsa_hex(ecdsa_file_path);
    
//     // Check if ECDSA data was successfully loaded
//     if (ecdsa_hex.empty()) {
//         std::cout << "Failed to load ECDSA signature data\n";
//         // Clean up decrypted file on failure
//         if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//             remove(decrypted_package_path.c_str());
//         }
//         return 1;
//     }
    
//     // Validate minimum required size
//     if (ecdsa_hex.size() < CONTAINER_SIGNATURE_OFFSET + 1) {
//         std::cout << "ECDSA data too small (" << ecdsa_hex.size() << " bytes). Minimum required: " << CONTAINER_SIGNATURE_OFFSET + 1 << " bytes\n";
//         return 1;
//     }
    
//     // Step 1: Extract certificate signature (bytes 223-286) 64 bytes
//     std::vector<uint8_t> cert_signature_buffer;
//     if (ecdsa_hex.size() >= CERT_SIGNATURE_OFFSET + CERT_SIGNATURE_SIZE) {
//         cert_signature_buffer.assign(ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET, 
//                                    ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET + CERT_SIGNATURE_SIZE);
//     } else {
//         std::cout << "ECDSA data too small for certificate signature extraction\n";
//         // Clean up decrypted file on failure
//         if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//             remove(decrypted_package_path.c_str());
//         }
//         return 1;
//     }
    
//     // Step 2: Extract user certificate without signature (bytes 0-220)
//     std::vector<uint8_t> user_cert_buffer;
//     if (ecdsa_hex.size() >= CONTENT_END_OFFSET + 1) {
//         user_cert_buffer.assign(ecdsa_hex.begin(), ecdsa_hex.end() - CERT_SIGNATURE_SIZE - 3);
//     } else {
//         std::cout << "ECDSA data too small for content extraction\n";
//         // Clean up decrypted file on failure
//         if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//             remove(decrypted_package_path.c_str());
//         }
//         return 1;
//     }

//     // Step 3: Calculate hash of user certificate without signature
//     std::vector<uint8_t> user_cert_hash;
//     uint8_t hash_result = calculateHash("", EVP_sha256(), user_cert_hash, 
//                                        user_cert_buffer.data(), user_cert_buffer.size());
//     if (hash_result != 0) {
//         std::cout << "Failed to calculate user certificate hash\n";
//         // Clean up decrypted file on failure
//         if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//             remove(decrypted_package_path.c_str());
//         }
//         return 1;
//     }

//     // Step 4: Verify certificate signature using root public key
//     int verify_result = hsm_engine_pkey_ecdsa_verify(
//         reinterpret_cast<const unsigned char *>(cert_signature_buffer.data()),
//         cert_signature_buffer.size(),
//         reinterpret_cast<const unsigned char *>(user_cert_hash.data()),
//         user_cert_hash.size(),
//         &g_rootPubKey[1],
//         (PUBLIC_KEY_SIZE-1));

//     // Step 5: If certificate signature is verified, extract public key and verify container
//     if (verify_result == 0) {
//         std::cout << "Certificate signature verification successful, extracting public key\n";
        
//         // Extract public key with bounds checking
//         std::vector<uint8_t> public_key_buffer;
//         if (ecdsa_hex.size() >= PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE) {
//             public_key_buffer.assign(ecdsa_hex.begin() + PUBLIC_KEY_OFFSET + 1, 
//                                     ecdsa_hex.begin() + PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE); //+1 is added to skip the first byte from certificate
//         } else {
//             std::cout << "ECDSA data too small for public key extraction\n";
//             // Clean up decrypted file on failure
//             if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//                 remove(decrypted_package_path.c_str());
//             }
//             return 1;
//         }
                
//         std::cout << "Public key extracted successfully, size: " << public_key_buffer.size() << " bytes\n";
        
//         // Step 6: Calculate hash of the decrypted container/package file
//         std::vector<uint8_t> hash_str_container;
//         uint8_t container_hash = calculateHash(decrypted_package_path, EVP_sha256(), hash_str_container);
//         if (container_hash != 0) {
//             std::cout << "Failed to calculate decrypted container file hash\n";
//             // Clean up decrypted file on failure
//             if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//                 remove(decrypted_package_path.c_str());
//             }
//             return 1;
//         }
        
//         // Step 7: Extract container signature with bounds checking
//         std::vector<uint8_t> container_signature_buffer;
//         if (ecdsa_hex.size() > CONTAINER_SIGNATURE_OFFSET) {
//             container_signature_buffer.assign(ecdsa_hex.begin() + CONTAINER_SIGNATURE_OFFSET, ecdsa_hex.end());
//         } else {
//             std::cout << "ECDSA data too small for container signature extraction\n";
//             // Clean up decrypted file on failure
//             if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//                 remove(decrypted_package_path.c_str());
//             }
//             return 1;
//         }
        
//         // Step 8: Verify container signature using extracted public key
//         int verify_result_container = hsm_engine_pkey_ecdsa_verify(
//             reinterpret_cast<const unsigned char *>(container_signature_buffer.data()),
//             container_signature_buffer.size(),
//             reinterpret_cast<const unsigned char *>(hash_str_container.data()),
//             hash_str_container.size(),
//             public_key_buffer.data(),
//             public_key_buffer.size());

//         if (verify_result_container == 0) {
//             std::cout << "Container signature verification successful\n";
//             std::cout << "Decrypted package available at: " << decrypted_package_path << "\n";
//             return 0; // Success        
//         } else {
//             std::cout << "Container signature verification failed\n";
//             // Clean up decrypted file on failure
//             if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//                 remove(decrypted_package_path.c_str());
//                 std::cout << "Cleaned up decrypted file due to verification failure\n";
//             }
//             return 1; // Failure
//         }
//     } else {
//         std::cout << "Certificate signature verification failed\n";
//         // Clean up decrypted file on failure
//         if (access(decrypted_package_path.c_str(), F_OK) == 0) {
//             remove(decrypted_package_path.c_str());
//             std::cout << "Cleaned up decrypted file due to certificate verification failure\n";
//         }
//         return 1; // Failure
//     }
// }
