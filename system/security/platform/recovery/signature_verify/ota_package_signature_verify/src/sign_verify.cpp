#include "sign_verify.h"

namespace bosch {
namespace bsw {
namespace security {
SigVerify::SigVerify() = default;

gethashresult SigVerify::GetHash_imp(const hashalgorithm hash_alg,
                                     const std::string &file_path)
    const /*PRQA S 4212 ++ #RB_DEVIATION_PJ-W3_qacpp_4212*/
{
    gethashresult rv;

    rv.result = crypresult::FAILURE;
    const auto startTime = std::chrono::high_resolution_clock::now();
    std::ifstream file{file_path, std::ios::binary};
    if (!(file.is_open())) {
        std::cerr << "Failed to open file." << std::endl;
        return rv;
    }
    if (hash_alg == hashalgorithm::SHA_256) {
        std::cout
            << "For chain C sha512 is used, sha_256 will be treated as SHA_512."
            << std::endl;
    }
    {
        SHA512_CTX sha512Context;
        if (SHA512_Init(&sha512Context) != 1) {
            std::cerr << "Failed to initialize SHA512 context." << std::endl;
            file.close();
            return rv;
        }
        const size_t bufferSize{10485760};
        std::vector<char> buffer(bufferSize);
        while (file.read(buffer.data(), bufferSize)) {
            static_cast<void>(
                SHA512_Update(&sha512Context, buffer.data(), bufferSize));
        }
        if (!file.eof()) {
            std::cerr << "Failed to read file." << std::endl;
            file.close();
            return rv;
        }
        std::streamsize remainingBytes = 0;
        remainingBytes = file.gcount();
        static_cast<void>(SHA512_Update(&sha512Context, buffer.data(),
                                        static_cast<size_t>(remainingBytes)));
        rv.hashValue.resize(SHA512_DIGEST_LENGTH);
        if (SHA512_Final(reinterpret_cast<unsigned char *>(rv.hashValue.data()),
                         &sha512Context) != 1) {
            std::cerr << "Failed to finalize SHA512 hash." << std::endl;
            rv.hashValue.clear();
        } else {
            std::cout << "Finish to calculate the hash vaule of file "
                      << file_path << std::endl;
            std::cout << "SHA512(" << file_path << ")= "
                      << "0x";
            for (const auto &element : rv.hashValue) {
                std::cout << std::setfill('0') << std::setw(2) << std::hex
                          << static_cast<int16_t>(element);
            }
            std::cout << std::endl;
            rv.result = crypresult::SUCCESS;
        }
    }
    file.close();
    const auto endTime = std::chrono::high_resolution_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    std::cout << "Time taken: " << std::dec << duration.count()
              << " milliseconds" << std::endl;
    return rv;
}

crypresult SigVerify::RsaVerify_imp(const rsa_public_key_list key_id,
                                    const rsaalrorithm sig_alg,
                                    const std::vector<uint8_t> &hash_str,
                                    const std::vector<uint8_t> &sig_str) const {
    crypresult rv{crypresult::FAILURE};
#ifdef LINUX_X86
    const char *publicKeyFilePath =
        "/home/aju1sgh/project/Wave3/w3-up1-bsw/system/security/chain_c/"
        "to_ramdisk/etc/bosch_secure_flash.pem";
#else
    const std::string publicKeyFilePath{"/etc/bosch_secure_flash.pem"};
#endif
    if (key_id != rsa_public_key_list::SECURE_FLASH_PUB_KEY) {
        std::cerr << "wrong key id." << std::endl;
    }
    if (sig_alg != rsaalrorithm::RSA_3072) {
        std::cerr << "wrong rsaalrorithm." << std::endl;
    }
    if (verifyRSAPSS(publicKeyFilePath, hash_str, sig_str)) {
        rv = crypresult::SUCCESS;
        std::cout << "Signature verify success." << std::endl;
    } else {
        std::cout << "Signature verify failed." << std::endl;
    }
    return rv;
}

/* PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741 */
bool SigVerify::verifyRSAPSS(const std::string &publicKeyFilePath,
                             const std::vector<uint8_t> &hash,
                             const std::vector<uint8_t> &signature)
    const /*PRQA S 4212 ++ #RB_DEVIATION_PJ-W3_qacpp_4212*/
{
    FILE *file{nullptr};
    file = std::fopen(publicKeyFilePath.c_str(), "r");
    int32_t verification_result = 0;
    if (file == nullptr) {
        std::cerr << "Failed to open public key file: " << publicKeyFilePath
                  << std::endl;
        return false;
    }
    EVP_PKEY *public_key{nullptr};
    public_key = PEM_read_PUBKEY(file, nullptr, nullptr, nullptr);
    if (std::fclose(file) != 0) {
        std::cerr << "close file: " << publicKeyFilePath << " failed.";
        file = nullptr;
    }

    if (public_key == nullptr) {
        std::cerr << "Failed to load public key from file: "
                  << publicKeyFilePath << std::endl;
        return false;
    }
    EVP_PKEY_CTX *ctx{nullptr};
    ctx = EVP_PKEY_CTX_new(public_key, nullptr);
    if (ctx == nullptr) {
        std::cerr << "Failed to create EVP_PKEY_CTX_new." << std::endl;
        EVP_PKEY_free(public_key);
        return false;
    }
    // const EVP_MD* md = EVP_sha512();
    if (EVP_PKEY_verify_init(ctx) != 1) {

        EVP_PKEY_free(public_key);
        EVP_PKEY_CTX_free(ctx);
        return false;
    }
    if (EVP_PKEY_CTX_ctrl_str(ctx, "digest", "sha512") != 1) {
        std::cerr << "Failed to set ctx padding  digest sha512." << std::endl;
        EVP_PKEY_free(public_key);
        EVP_PKEY_CTX_free(ctx);
        return false;
    }
    if (EVP_PKEY_CTX_ctrl_str(ctx, "rsa_padding_mode", "pss") != 1) {
        std::cerr << "Failed to set ctx padding  rsa_padding_mode pss."
                  << std::endl;
        EVP_PKEY_free(public_key);
        EVP_PKEY_CTX_free(ctx);
        return false;
    }
    verification_result = EVP_PKEY_verify(
        ctx, signature.data(), signature.size(), hash.data(), hash.size());

    EVP_PKEY_free(public_key);
    EVP_PKEY_CTX_free(ctx);
    if (verification_result == 1) {
        return true;
    } else if (verification_result == 0) {
        return false;
    } else {
        return false;
    }
}

gethashresult SigVerify::GetHash(const gethashrequest &hash_req) const {
    return GetHash_imp(hash_req.hash_alg, hash_req.file_path);
}
crypresult SigVerify::RsaVerify(const rsaverifyrequest &rsa_ver_req) const {
    return RsaVerify_imp(rsa_ver_req.key_id, rsa_ver_req.sig_alg,
                         rsa_ver_req.hash_str, rsa_ver_req.sig_str);
}

}  // namespace security
}  // namespace bsw
}  // namespace bosch
