#include "CalDgstImpl_ArmCE.hpp"

namespace SecManager {
CalDgstImplArmCE::CalDgstImplArmCE(/* args */)
// : (ara::log::CreateLogger("SecM", "SecManager",
//                                      ara::log::LogLevel::kVerbose))
{
    SECM_LOG_I() << "CalDgstImplArmCe Construct called.";
}

gethashresult CalDgstImplArmCE::get_hash_arm_ce(const hashalgorithm hash_alg,
                                                const string &file_path) {
    gethashresult gethashresultvalue;
    uint8_t *buffer = nullptr;
    uint8_t digest_SHA256_ptr[SHA256_DIGEST_SIZE] = {0x00};
    std::vector<uint8_t> hash_data;
    struct kcapi_handle *handle;
    unsigned long int count = 1UL;
    unsigned long int per_read_length = FILE_BUFFER_SIZE;
    unsigned long int rv = 0;
    hash_data.assign(SHA256_DIGEST_SIZE, 0);
    gethashresultvalue.result = crypresult::FAILURE;
    gethashresultvalue.hash_str = hash_data;
    if (hash_alg == hashalgorithm::SHA_256) {
        SECM_LOG_I() << "The hash algorithm is SHA-256";
    } else if (hash_alg == hashalgorithm::SHA_512) {
        SECM_LOG_E()
            << "The hash algorithm SHA_512 is not supported by arm-ce.";
        return gethashresultvalue;
    } else {
        SECM_LOG_E() << "The hash algorithm is not valid";
        return gethashresultvalue;
    }
    /** Perform digest operations */
    const char *const temp_file_path = file_path.c_str();
    if (access(temp_file_path, F_OK) == -1) {
        SECM_LOG_E() << "File " << temp_file_path << "does not exist";
        return gethashresultvalue;
    }
    FILE *pFile = fopen(temp_file_path,
                        "r"); /* PRQA S 2701 #RB_DEVIATION_PJ-W3_qacpp_2701 */
    if (pFile == nullptr) {
        SECM_LOG_E() << "Open file failed";
        return gethashresultvalue;
    } else {
        SECM_LOG_I() << "Open file success";
    }
    if (buffer == nullptr) {
        buffer = (uint8_t *)malloc(sizeof(uint8_t) * FILE_BUFFER_SIZE);
#ifndef GOOGLE_TEST
        if (buffer == nullptr) {
            SECM_LOG_E() << "Memory error, allocate buffer null.";
            if (fclose(pFile) != 0) {
                SECM_LOG_E() << "close file: " << temp_file_path << " failed.";
            }
            pFile = nullptr;
            return gethashresultvalue;
        }
#endif
        // else
        // {
        //     static_cast<void>(std::fill_n(buffer, FILE_BUFFER_SIZE, 0));//
        //     buffer not null
        // }
    }
    static_cast<void>(
        std::fill_n(buffer, FILE_BUFFER_SIZE, 0));  // buffer not null
    int rv_init = kcapi_md_init(&handle, "sha256", 0);
    if (rv_init != 0) {
        SECM_LOG_E() << "kcapi_md_init failed.";
        if (fclose(pFile) != 0) {
            SECM_LOG_E() << "close file: " << temp_file_path << " failed.";
        }
        pFile = nullptr;
        if (buffer != nullptr) {
            free(buffer);
            buffer = nullptr;
        }
        return gethashresultvalue;
    } else {
        SECM_LOG_I() << "kcapi_md_init success.";
    }
    while (count != 0) {
        count = fread(buffer, 1, per_read_length, pFile);
        // if(count < per_read_length)
        // {
        //     per_read_length = count;
        // }
        if (buffer != nullptr) {
            rv = kcapi_md_update(handle, buffer, count);
        } else {
            SECM_LOG_E() << "read data failed, buffer is null.";
            if (fclose(pFile) != 0) {
                SECM_LOG_E() << "close file: " << temp_file_path << " failed.";
            }
            pFile = nullptr;
            kcapi_md_destroy(handle);
            return gethashresultvalue;
        }
    }
    if (rv != 0) {
        SECM_LOG_E() << "kcapi_md_update failed.";
        if (fclose(pFile) != 0) {
            SECM_LOG_E() << "close file: " << temp_file_path << " failed.";
        }
        pFile = nullptr;
        if (buffer != nullptr) {
            free(buffer);
            buffer = nullptr;
        }
        kcapi_md_destroy(handle);
        return gethashresultvalue;
    } else {
        SECM_LOG_I() << "kcapi_md_update success.";
    }
    rv = kcapi_md_final(handle, digest_SHA256_ptr, SHA256_DIGEST_SIZE);
    if (rv != SHA256_DIGEST_SIZE) {
        SECM_LOG_E() << "kcapi_md_final failed, return value is: " << rv;
        if (fclose(pFile) != 0) {
            SECM_LOG_E() << "close file: " << temp_file_path << " failed.";
        }
        pFile = nullptr;
        if (buffer != nullptr) {
            free(buffer);
            buffer = nullptr;
        }
        kcapi_md_destroy(handle);
        return gethashresultvalue;
    } else {
        SECM_LOG_I() << "kcapi_md_final success, dgst length is " << rv;
        static_cast<void>(std::copy_n(&digest_SHA256_ptr[0], SHA256_DIGEST_SIZE,
                                      hash_data.begin()));
        gethashresultvalue.hash_str = hash_data;
        gethashresultvalue.result = crypresult::SUCCESS;
    }
    if (pFile != nullptr) {
        if (fclose(pFile) != 0) {
            SECM_LOG_E() << "close file: " << temp_file_path << " failed.";
        }
        pFile = nullptr;
    }

    if (buffer != nullptr) {
        free(buffer);
        buffer = nullptr;
    }
    kcapi_md_destroy(handle);
    return gethashresultvalue;
}
}  // namespace SecManager
