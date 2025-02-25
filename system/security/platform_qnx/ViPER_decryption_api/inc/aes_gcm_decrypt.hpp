#ifndef AES_GCM_DECRYPTOR_H
#define AES_GCM_DECRYPTOR_H

#include <openssl/evp.h>
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <iostream>
#include <string>
#include <cstring>
#include <iostream>
#include <fstream>
#include <ctime>

#define LEN_IV 12
#define LEN_TAG 16
#define LEN_HEADER 128
#define LEN_ENC_HEADER LEN_IV + LEN_HEADER + LEN_TAG
namespace CryptoUtils {

class AES_GCM_Decryptor {
 private:
    int decrypt(const unsigned char *ciphertext, int ciphertext_len,
                const unsigned char *aad, int aad_len, const unsigned char *key,
                const unsigned char *iv, const unsigned char *tag,
                unsigned char *plaintext);
    void logToFile(const std::string &level, const std::string &message);

 public:
    /**
     * @brief input the encrypt model data(IV+encrypt_data+tag+tail), got
     * the decrypted model data
     * @param[in] enc_model_data encrypt data(IV+encrypt_data+tag+tail).
     * @param[in] enc_model_data_len encrypt data len.
     * @param[out] dec_model_data decrypted model data.
     * @return dec_model_data length
     *         dec_model_data length on success
     *         -1 enc_model_data_len invalid
     *         -2 decryption failed
     *         -3 decrypted data length invalid(decrypted data length should
     * be enc_model_data_len - 12 - 16)
     */
    int32_t decrypt_hbm(unsigned char *enc_model_data,
                        uint32_t enc_model_data_len,
                        unsigned char *dec_model_data);
};

}  // namespace CryptoUtils

#endif  // AES_GCM_DECRYPTOR_H
