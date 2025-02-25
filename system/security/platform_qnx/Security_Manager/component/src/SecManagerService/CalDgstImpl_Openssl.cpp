#include "CalDgstImpl_Openssl.hpp"

namespace SecManager {
CalDgstImplOpenssl::CalDgstImplOpenssl(/* args */) {
    SECM_LOG_I() << "CalDgstImplOpenssl Construct called.";
}

uint8_t CalDgstImplOpenssl::calculateHash(const string &file_path,
                                          const EVP_MD *hashFunction,
                                          std::vector<uint8_t> &hash_str) {
    uint8_t rv = 1;
    unsigned int hashLength = EVP_MD_size(hashFunction);
    hash_str.resize(hashLength);
    const char *temp_file_path = file_path.c_str();
    if (access(temp_file_path, F_OK) == -1) {
        SECM_LOG_E() << "File " << temp_file_path << "does not exist";
        return rv;
    }

    const auto startTime = std::chrono::high_resolution_clock::now();
    std::ifstream file{temp_file_path, std::ios::binary};
    if (!(file.is_open())) {
        SECM_LOG_E() << "Open file" << file_path.c_str() << "failed";
        return rv;
    } else {
        SECM_LOG_I() << "Open file" << file_path.c_str() << "success";
    }
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (ctx == nullptr) {
        SECM_LOG_E() << "Create ctx failed";
        file.close();
        return rv;
    }
    if (EVP_DigestInit_ex(ctx, hashFunction, nullptr) != 1) {
        SECM_LOG_E() << "Failed to do EVP_DigestInit_ex.";
        file.close();
        EVP_MD_CTX_free(ctx);
        return rv;
    }
    const size_t bufferSize{FILE_BUFFER_SIZE};
    std::vector<char> buffer(bufferSize);
    while (file.read(buffer.data(), bufferSize)) {
        if (EVP_DigestUpdate(ctx, buffer.data(), bufferSize) != 1) {
            SECM_LOG_E() << "EVP_DigestUpdate failed.";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
    }
    if (!file.eof()) {
        SECM_LOG_E() << "Failed to read file.";
        file.close();
        EVP_MD_CTX_free(ctx);
        return rv;
    }
    std::streamsize remainingBytes = 0;
    remainingBytes = file.gcount();
    if (EVP_DigestUpdate(ctx, buffer.data(), remainingBytes) != 1) {
        SECM_LOG_E() << "EVP_DigestUpdate failed.";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
    if (EVP_DigestFinal_ex(ctx, hash_str.data(), &hashLength) != 1) {
        SECM_LOG_E() << "Failed to finalize EVP_DigestFinal_ex.";
    } else {
        SECM_LOG_I() << "Finish to calculate the hash vaule of file "
                     << file_path;
        rv = 0;
    }
    EVP_MD_CTX_free(ctx);
    file.close();
    const auto endTime = std::chrono::high_resolution_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    SECM_LOG_I() << "Time taken: " << std::dec << duration.count()
                 << " milliseconds";
    std::stringstream hash_datavaule;
    hash_datavaule << std::hex;
    for (const auto &element : hash_str) {
        hash_datavaule << std::setw(2) << std::setfill('0')
                       << static_cast<uint16_t>(element);
    }
#ifndef GOOGLE_TEST
    if (!hash_datavaule.str()
             .empty()) { /* PRQA S 2976 #RB_DEVIATION_PJ-W3_qacpp_2976 */
        SECM_LOG_I() << "hash is :0x" << hash_datavaule.str();
    }
#endif
    return rv;
}

gethashresult CalDgstImplOpenssl::get_hash_openssl(const hashalgorithm hash_alg,
                                                   const string &file_path) {
    gethashresult gethashresultvalue;
    gethashresultvalue.result = crypresult::FAILURE;
    if (hash_alg == hashalgorithm::SHA_256) {
        SECM_LOG_I() << "The hash algorithm is SHA-256";
        if (calculateHash(file_path, EVP_sha256(),
                          gethashresultvalue.hash_str) == 0) {
            SECM_LOG_I() << "calculateHash success.";
            gethashresultvalue.result = crypresult::SUCCESS;
        } else {
            SECM_LOG_E() << "calculateHash failed.";
        }
    } else if (hash_alg == hashalgorithm::SHA_512) {
        SECM_LOG_I() << "The hash algorithm is SHA-512.";
        if (calculateHash(file_path, EVP_sha512(),
                          gethashresultvalue.hash_str) == 0) {
            SECM_LOG_I() << "calculateHash success.";
            gethashresultvalue.result = crypresult::SUCCESS;
        } else {
            SECM_LOG_E() << "calculateHash failed.";
        }
    } else {
        SECM_LOG_E() << "The hash algorithm is not valid";
    }
    return gethashresultvalue;
}

} // namespace SecManager
