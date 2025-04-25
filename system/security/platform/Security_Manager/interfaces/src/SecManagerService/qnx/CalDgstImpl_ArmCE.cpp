#include "CalDgstImpl_ArmCE.hpp"

namespace SecManager {
CalDgstImplArmCE::CalDgstImplArmCE(/* args */)
// : (ara::log::CreateLogger("SecM", "SecManager",
//                                      ara::log::LogLevel::kVerbose))
{
    SECM_LOG_I() << "CalDgstImplArmCe Construct called.";
}

int CalDgstImplArmCE::calculateHash(const string &file_path,
                                    std::vector<uint8_t> &hash_str) {
    constexpr int is224 = 0;
    int rv = 1;
    unsigned int hashLength = 0;
    armce_sha256_context ctx;
    constexpr size_t bufferSize{FILE_BUFFER_SIZE};
    std::vector<char> buffer(bufferSize);
    std::streamsize remainingBytes = 0;
    hashLength = SHA256_DIGEST_SIZE;
    SECM_LOG_I() << "hashLength is:" << hashLength;
    hash_str.resize(hashLength);
    const char *const temp_file_path = file_path.c_str();
    if (access(temp_file_path, F_OK) == -1) {
        SECM_LOG_E() << "File " << temp_file_path << "does not exist";
        return rv;
    }
    const auto startTime = std::chrono::high_resolution_clock::now();
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    std::ifstream file{temp_file_path, std::ios::binary};
    if (!(file.is_open())) {
        SECM_LOG_E() << "Open file" << file_path.c_str() << "failed";
        return rv;
    } else {
        SECM_LOG_I() << "Open file" << file_path.c_str() << "success";
    }
    rv = armce_sha256_init(&ctx);
    if (rv != 0) {
        SECM_LOG_E() << "armce_sha256_init failed with error code:" << rv;
        file.close();
        rv = -1;
        return rv;
    }
    rv = armce_sha256_starts(&ctx, is224);
    if (rv != 0) {
        SECM_LOG_E() << "armce_sha256_starts failed with error code:" << rv;
        rv = -2;
        goto cleanup;
    }
    while (file.read(buffer.data(), bufferSize)) {
        if (armce_sha256_update(
                &ctx, reinterpret_cast<unsigned char *>(buffer.data()),
                bufferSize) != 0) {
            SECM_LOG_E() << "armce_sha256_update failed.";
            rv = -3;
            goto cleanup;
        }
    }
    if (!file.eof()) {
        SECM_LOG_E() << "Failed to read file.";
        rv = 1;
        goto cleanup;
    }
    remainingBytes = file.gcount();
    if (armce_sha256_update(&ctx,
                            reinterpret_cast<unsigned char *>(buffer.data()),
                            remainingBytes) != 0) {
        SECM_LOG_E() << "armce_sha256_update failed.";
        rv = -3;
        goto cleanup;
    }
    if (armce_sha256_final(
            &ctx, reinterpret_cast<unsigned char *>(hash_str.data())) != 0) {
        SECM_LOG_E() << "Failed to finalize armce_sha256_final.";
        rv = -4;
        goto cleanup;
    } else {
        SECM_LOG_I() << "Finish to calculate the hash vaule of file "
                     << file_path;
        rv = 0;
    }
    endTime = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime -
                                                                     startTime);
    SECM_LOG_I() << "Time taken: " << duration.count() << " milliseconds";
cleanup:
    if (armce_sha256_free(&ctx) != 0) {
        SECM_LOG_W() << "ctx is null.";
    }
    file.close();
    return rv;
}
gethashresult CalDgstImplArmCE::get_hash_arm_ce(const hashalgorithm hash_alg,
                                                const string &file_path) {
    SECM_LOG_I() << "enter get_hash_arm_ce.";
    gethashresult gethashresultvalue;
    gethashresultvalue.result = crypresult::FAILURE;
    if (hash_alg == hashalgorithm::SHA_256) {
        SECM_LOG_I() << "The hash algorithm is SHA-256";
        if (calculateHash(file_path, gethashresultvalue.hash_str) == 0) {
            SECM_LOG_I() << "calculateHash success.";
            gethashresultvalue.result = crypresult::SUCCESS;
        } else {
            SECM_LOG_E() << "calculateHash failed.";
        }
    } else if (hash_alg == hashalgorithm::SHA_512) {
        SECM_LOG_W()
            << "The hash algorithm SHA-512 is not supported by arm-ce.";
    } else {
        SECM_LOG_E() << "The hash algorithm is not valid";
    }
    return gethashresultvalue;
}
}  // namespace SecManager
