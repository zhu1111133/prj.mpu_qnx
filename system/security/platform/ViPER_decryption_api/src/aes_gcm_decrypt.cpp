#include "aes_gcm_decrypt.hpp"

namespace CryptoUtils {
void AES_GCM_Decryptor::logToFile(const std::string &level,
                                  const std::string &message) {
    std::ofstream logFile("/log/BSW/hbmdecrypt.log", std::ios_base::app);
    if (logFile.is_open()) {
        const time_t now = time(nullptr);
        const tm *const timeInfo = localtime(&now);
        std::array<char, 80> timestamp;
        strftime(&timestamp[0], 80, "%Y-%m-%d %H:%M:%S", timeInfo);

        logFile << "[" << &timestamp[0] << "] "
                << "[" << level << "] " << message << std::endl;
        logFile.close();
    } else {
        std::cerr << "Error opening log file!" << std::endl;
    }
}
int AES_GCM_Decryptor::decrypt(const unsigned char *ciphertext,
                               int ciphertext_len, const unsigned char *aad,
                               int aad_len, const unsigned char *key,
                               const unsigned char *iv,
                               const unsigned char *tag,
                               unsigned char *plaintext) {
    EVP_CIPHER_CTX *ctx = nullptr;
    int len = 0;
    int plaintext_len = 0;
    int rv = 0;
    // Create and initialize the context
    ctx = EVP_CIPHER_CTX_new();
    if (ctx == nullptr) {
        std::cerr << "EVP_CIPHER_CTX_new failed." << std::endl;
        logToFile("error", "EVP_CIPHER_CTX_new failed.");
        return -1;
    }

    // Initialize the decryption operation
    rv = EVP_DecryptInit_ex(ctx, EVP_aes_128_gcm(), nullptr, nullptr, nullptr);
    if (1 != rv) {
        std::cerr << "EVP_DecryptInit_ex failed with return value: " << rv
                  << std::endl;
        logToFile("error", "EVP_DecryptInit_ex failed with return value: " +
                               std::to_string(rv));
        EVP_CIPHER_CTX_free(ctx);
        return -2;
    }

    // Set IV length
    rv = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr);
    if (1 != rv) {
        std::cerr << "EVP_CIPHER_CTX_ctrl EVP_CTRL_GCM_SET_IVLEN failed with "
                     "return value: "
                  << rv;
        logToFile("error",
                  "EVP_CIPHER_CTX_ctrl EVP_CTRL_GCM_SET_IVLEN failed with "
                  "return value: " +
                      std::to_string(rv));
        EVP_CIPHER_CTX_free(ctx);
        return -3;
    }

    // Initialize key and IV
    rv = EVP_DecryptInit_ex(ctx, nullptr, nullptr, key, iv);
    if (1 != rv) {
        std::cerr << "EVP_DecryptInit_ex failed with return value: " << rv
                  << std::endl;
        logToFile("error", "EVP_DecryptInit_ex failed with return value: " +
                               std::to_string(rv));
        EVP_CIPHER_CTX_free(ctx);
        return -4;
    }

    // Provide AAD data

    if (aad != nullptr && aad_len > 0) {
        std::cout << "aad is not null." << std::endl;
        rv = EVP_DecryptUpdate(ctx, nullptr, &len, aad, aad_len);
        if (1 != rv) {
            std::cerr << "EVP_DecryptUpdate aad failed with return value: "
                      << rv << std::endl;
            logToFile("error",
                      "EVP_DecryptUpdate aad failed with return value: " +
                          std::to_string(rv));
            EVP_CIPHER_CTX_free(ctx);
            return -5;
        }
    }

    // Provide the ciphertext to be decrypted
    rv = EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len);
    if (1 != rv) {
        std::cerr << "EVP_DecryptUpdate ciphertext failed with return value: "
                  << rv << std::endl;
        logToFile("error",
                  "EVP_DecryptUpdate ciphertext failed with return value: " +
                      std::to_string(rv));
        EVP_CIPHER_CTX_free(ctx);
        return -6;
    }
    std::cout << "decrypt " << len << " bytes ciphertext success." << std::endl;
    plaintext_len = len;

    // Set expected tag value
    rv = EVP_CIPHER_CTX_ctrl(
        ctx, EVP_CTRL_GCM_SET_TAG, 16,
        const_cast<void *>(static_cast<const void *>(tag)));
    if (1 != rv) {
        std::cerr << "EVP_CIPHER_CTX_ctrl failed with return value: " << rv
                  << std::endl;
        logToFile("error", "EVP_CIPHER_CTX_ctrl failed with return value: " +
                               std::to_string(rv));
        EVP_CIPHER_CTX_free(ctx);
        return -7;
    }

    // Finalize decryption
    rv = EVP_DecryptFinal_ex(ctx, nullptr, &len);
    if (1 != rv) {
        std::cerr << "EVP_DecryptFinal_ex failed with return value: " << rv
                  << std::endl;
        logToFile("error", "EVP_DecryptFinal_ex failed with return value: " +
                               std::to_string(rv));
        EVP_CIPHER_CTX_free(ctx);
        return -8;
    }
    logToFile("info", "Decryption success.");

    // Clean up
    EVP_CIPHER_CTX_free(ctx);

    return plaintext_len;
}

int32_t AES_GCM_Decryptor::decrypt_hbm(unsigned char *enc_model_data,
                                       uint32_t enc_model_data_len,
                                       unsigned char *dec_model_data) {
    logToFile("info", "AES_GCM_Decryptor::decrypt_hbm function called.");
    std::cout << "decrypt_hbm function called." << std::endl;
    std::cout << "enc_model_data_len is: " << enc_model_data_len << std::endl;
    if (enc_model_data_len < LEN_IV + LEN_HEADER + LEN_TAG) {
        std::cerr << "encrypted module data length(" << enc_model_data_len
                  << ") invalid." << std::endl;
        logToFile("error", "encrypted module data length(" +
                               std::to_string(enc_model_data_len) + ")invalid");
        return -1;
    }
    constexpr unsigned char key[] = {0x72, 0xE5, 0xF5, 0x02, 0x56, 0x9A,
                                     0xE2, 0xF7, 0xFB, 0xBA, 0xC4, 0x4B,
                                     0xA1, 0x46, 0xEF, 0x07};
    std::array<unsigned char, LEN_IV> iv;
    std::array<unsigned char, LEN_HEADER> ciphertext_data;
    std::array<unsigned char, LEN_TAG> tag;
    std::array<unsigned char, LEN_HEADER> plaintext_data;
    const uint32_t model_data_len = enc_model_data_len - LEN_IV - LEN_TAG;
    const uint32_t tail_len = enc_model_data_len - (LEN_ENC_HEADER);
    std::memcpy(&iv[0], enc_model_data, LEN_IV);
    std::memcpy(&ciphertext_data[0], enc_model_data + LEN_IV, LEN_HEADER);
    std::memcpy(&tag[0], enc_model_data + LEN_IV + LEN_HEADER, LEN_TAG);
    std::cout << "enc_model_data_len is: " << enc_model_data_len
              << " model_data_len is: " << model_data_len
              << " tail_len is: " << tail_len << std::endl;
    const int plaintext_data_len = decrypt(
        &ciphertext_data[0], sizeof(ciphertext_data), nullptr, 0, &key[0],
        &iv[0], &tag[0], &plaintext_data[0]);
    if (plaintext_data_len < 0) {
        std::cerr << "decryption failed, return value " << plaintext_data_len
                  << std::endl;
        logToFile("error", "decryption failed, return value" +
                               std::to_string(plaintext_data_len));
        return -2;
    }
    if (plaintext_data_len != LEN_HEADER) {
        std::cerr << "decrypted data length(" << plaintext_data_len
                  << ") invalid " << std::endl;
        logToFile("error", "decrypted data length(" +
                               std::to_string(plaintext_data_len) +
                               ") invalid ");
        return -3;
    }
    std::memcpy(dec_model_data, &plaintext_data[0], LEN_HEADER);
    std::memcpy(dec_model_data + LEN_HEADER, enc_model_data + LEN_ENC_HEADER,
                tail_len);
    std::cout << "decrypt_hbm finish." << std::endl;
    logToFile("info", "decrypt_hbm finish.");
    logToFile("info", "encrypted module data length is: " +
                          std::to_string(enc_model_data_len));
    logToFile("info", "secrypted module data length is: " +
                          std::to_string(LEN_HEADER + tail_len));
    return LEN_HEADER + tail_len;
}

}  // namespace CryptoUtils
