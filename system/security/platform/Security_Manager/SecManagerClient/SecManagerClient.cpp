#include "SecManagerClient.hpp"
#include "SecTestData.hpp"
#include <fstream>
#include <thread>
#include <chrono>
#include <memory>
#include <openssl/cmac.h>
#include <openssl/aes.h>

SecManagerTestClient::SecManagerTestClient() {
    // initialize m_SecManagerTest_Proxy, if it hasn't been done before
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient]: Create instance";
        ara::com::InstanceIdentifier l_instance("1");

        /* The required service might not  have been offered by the application
        running on another domain, the while loop is busy waiting for Find
        Service to return a handle.
        */
        SECM_LOG_I() << "[SecManagerTestClient]: FindService---";
        auto serviceHandlesResult = com::bosch::wave3::sec_manager::proxy::
            SecManagerInterfaceProxy::FindService(l_instance);
        while (!serviceHandlesResult.HasValue()) {
            SECM_LOG_I()
                << "[SecManagerTestClient]:Busy waiting for find Service";
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            serviceHandlesResult = com::bosch::wave3::sec_manager::proxy::
                SecManagerInterfaceProxy::FindService(l_instance);
        }
        SECM_LOG_I() << "[SecManagerTestClient]: Create m_SecManagerTest_Proxy";
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size()) {
            m_SecManagerTest_Proxy =
                std::unique_ptr<com::bosch::wave3::sec_manager::proxy::
                                    SecManagerInterfaceProxy>(
                    new com::bosch::wave3::sec_manager::proxy::
                        SecManagerInterfaceProxy(serviceHandles[0U]));
        } else {
            SECM_LOG_I()
                << "[SecManagerTestClient]: can not get m_SecManagerTest_Proxy";
        }
    }
}
uint8_t SecManagerTestClient::GetLifecycleState(void) {
    if (m_SecManagerTest_Proxy == nullptr) {
        return 1;
    }
    auto result_req = m_SecManagerTest_Proxy->GetLifecycle();
    LifecycleState current_lifecycle_state;
#if defined(__cpp_exceptions)
    current_lifecycle_state = result_req.get().current_lifecycle_state;
    switch (current_lifecycle_state) {
    case LifecycleState::RB_LIFECYCLE_STATE_INIT:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is init("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is production("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_CUSTOM:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is custom("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_SERIES:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is series("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_RETURN:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is RB_return("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    default:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is invaild("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    }
#else
    SECM_LOG_E() << " __cpp_exceptions is not defined, cannot get the result";
#endif
    return 0;
}

uint8_t SecManagerTestClient::GetSignatureKeyType(void) {
    if (m_SecManagerTest_Proxy == nullptr) {
        return 1;
    }
    auto result_req = m_SecManagerTest_Proxy->GetSignatureKeyType();
    SignatureKeyType ret_SignatureKeyType;
    ret_SignatureKeyType = result_req.get().current_signature_key_type;
    SECM_LOG_I() << "[SecManagerTestClient] signature key type is:"
                 << (uint8_t)ret_SignatureKeyType;
    return 0;
}

uint64_t SecManagerTestClient::read_data(uint8_t *data, uint64_t *size,
                                         const char *fileName) {

    FILE *fp = fopen(fileName, "rb");
    uint64_t rv = 0;

    if (fp != nullptr) {
        uint64_t readData = fread(data, sizeof(uint8_t), *size, fp);
        if (readData > 0) {
            *size = (uint64_t)readData;
            printf("read data form file: %s success.\n", fileName);
            rv = 0;
        } else {
            printf("Failed to read all data from file: %s\n", fileName);
        }
        fclose(fp);
    } else {
        printf("\n*************************************************************"
               "*******************\n");
        printf("\t\tFailed to open file: %s\n\n", fileName);
        printf("PLEASE MAKE SURE THE WRAPPED KEY DATA IS GENERATED AND COPIED "
               "TO THE FILE SYSTEM\n");
        printf("\n*************************************************************"
               "*******************\n");
    }

    return (rv);
}

void SecManagerTestClient::print_data(uint8_t *data, uint64_t size) {
    for (uint64_t i = 0U; i < size; i++) {
        if ((i != 0U) && ((i % 10U) == 0U)) {
            printf("\n");
        }
        printf("0x%02X ", data[i]);
    }
    printf("\n");
}

uint8_t SecManagerTestClient::getseed(int seed_len) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    } else {
        SECM_LOG_I() << "[SecManagerTestClient] Service found";
    }

    if (seed_len == 16) {
        SECM_LOG_I() << "[SecManagerTestClient] Valid seed length:" << seed_len;
    } else {
        SECM_LOG_E() << "[SecManagerTestClient] Invalid seed length:"
                     << seed_len;
    }

    auto result_req = m_SecManagerTest_Proxy->GetSeed((uint32_t)seed_len);
    getseedresult ret_value_seed;
#if defined(__cpp_exceptions)
    ret_value_seed = result_req.get().seed_result;
    if (ret_value_seed.result == crypresult::FAILURE) {
        SECM_LOG_E() << "[SecManagerTestClient] get random seed failed.";
    } else {
        SECM_LOG_I() << "[SecManagerTestClient] get random seed success.";
        std::stringstream datavaule;
        datavaule << std::hex;
        for (size_t currentIndex{0U};
             currentIndex < ret_value_seed.seed_str.size(); ++currentIndex) {
            datavaule << std::setw(2) << std::setfill('0')
                      << static_cast<int>(
                             ret_value_seed.seed_str[currentIndex]);
        }
        SECM_LOG_I() << "[SecManagerTestClient] Seed is " << datavaule.str();
    }
#else
    SECM_LOG_E() << " __cpp_exceptions is not defined, cannot get the result";
#endif
    return 0;
}

uint8_t SecManagerTestClient::secaccverify(int sec_level, uint8_t *in_string,
                                           int in_string_len) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_E() << "[SecManagerTestClient] Service not found";
        return 1;
    } else {
        SECM_LOG_I() << "[SecManagerTestClient] Service found";
    }
    if (in_string_len <= 0) {
        return 1;
    }
    unsigned char *unsigned_aes_cmac_ptr = (unsigned char *)malloc(
        in_string_len);

    if (unsigned_aes_cmac_ptr == nullptr) {
        return 1;
    }
    memset(unsigned_aes_cmac_ptr, 0, in_string_len);
    u_int64_t cmac_len = 0;
    std::vector<uint8_t> cmac_data;
    memcpy(unsigned_aes_cmac_ptr, in_string, in_string_len);
    if (in_string_len % 2 == 0) {
        cmac_len = in_string_len / 2;
    } else {
        cmac_len = (in_string_len - 1) / 2;
    }
    uint8_t *aes_cmac_signature = (uint8_t *)malloc(cmac_len);
    if (aes_cmac_signature == nullptr) {
        free(unsigned_aes_cmac_ptr);
        return 1;
    }
    memset(aes_cmac_signature, 0, cmac_len);
    hexstringtobyte(unsigned_aes_cmac_ptr, in_string_len, aes_cmac_signature);

    if (in_string_len == CMAC_HEXSTRING_LENGTH) {
        SECM_LOG_I() << "[SecManagerTestClient] Valid cmac length.";
    } else {
        SECM_LOG_E() << "[SecManagerTestClient] Invalid cmac length.";
    }

    cmac_data.assign(&aes_cmac_signature[0], aes_cmac_signature + cmac_len);
    SECM_LOG_I() << "[SecManagerTestClient] cmac_data len: "
                 << cmac_data.size();

    secaccverifyrequest sec_acc_req{(uint32_t)sec_level, cmac_data};
    auto result_req = m_SecManagerTest_Proxy->SecAccVerify(
        std::move(sec_acc_req));
    crypresult ret_value_sec_acc_verify = crypresult::FAILURE;
#if defined(__cpp_exceptions)
    ret_value_sec_acc_verify = result_req.get().sec_acc_ver_result;
    if (ret_value_sec_acc_verify == crypresult::FAILURE) {
        SECM_LOG_E() << "[SecManagerTestClient] check secacc verify "
                        "result, result is failed";
    } else {
        SECM_LOG_I() << "[SecManagerTestClient] check secacc verify "
                        "result, result is success";
    }
#else
    SECM_LOG_E() << " __cpp_exceptions is not defined, cannot get the result";
#endif
    free(unsigned_aes_cmac_ptr);
    free(aes_cmac_signature);
    return 0;
}

uint8_t SecManagerTestClient::gethash(int hash_alg, string file_path) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    } else {
        SECM_LOG_I() << "[SecManagerTestClient] Service found";
    }

    hashalgorithm hashalgorithm_value;

    if (hash_alg == 0) {
        hashalgorithm_value = hashalgorithm::SHA_256;
        SECM_LOG_I() << "[SecManagerTestClient] SHA_256 calculation";
    } else if (hash_alg == 1) {
        hashalgorithm_value = hashalgorithm::SHA_512;
        SECM_LOG_I() << "[SecManagerTestClient] SHA_512 calculation";
    } else {
        hashalgorithm_value = hashalgorithm(hash_alg);
        SECM_LOG_E() << "[SecManagerTestClient] Hash algorithm not valid";
    }
    SECM_LOG_I() << "use move instead of copy";
    gethashrequest hash_req{hashalgorithm_value, std::move(file_path)};
    auto result_req = m_SecManagerTest_Proxy->GetHash(std::move(hash_req));
    SECM_LOG_I() << "[SecManagerTestClient] GetHash";
    gethashresult ret_value_hash;
#if defined(__cpp_exceptions)
    ret_value_hash = result_req.get().hash_result;
    if (ret_value_hash.result == crypresult::FAILURE) {
        SECM_LOG_E() << "[SecManagerTestClient] hash failed.";
    } else {
        std::stringstream datavaule;
        datavaule << std::hex;
        for (size_t currentIndex{0U};
             currentIndex < ret_value_hash.hash_str.size(); ++currentIndex) {
            datavaule << std::setw(2) << std::setfill('0')
                      << static_cast<int>(
                             ret_value_hash.hash_str[currentIndex]);
        }
        SECM_LOG_I() << "[SecManagerTestClient] hash is " << datavaule.str();
        // SECM_LOG_I() <<"[SecManagerTestClient] Seed is
        // "<<datavaule.str(); for(int i = 0; i <
        // (int)ret_value_hash.hash_str.size(); i++)
        // {
        //    SECM_LOG_I()<<
        //    ara::log::HexFormat(ret_value_hash.hash_str[i]);
        // }
        SECM_LOG_I() << "[SecManagerTestClient] hash success.";
    }
#else
    SECM_LOG_E() << " __cpp_exceptions is not defined, cannot get the result";
#endif
    return 0;
}

uint8_t SecManagerTestClient::signature_verify(int key_id, int hash_alg,
                                               string package_file_path,
                                               std::string rsa_file_path) {
    SECM_LOG_I() << "[SecManagerTestClient] signature_verify init";
    rsa_public_key_list keyid_value;
    hashalgorithm hashalgorithm_value;
    if (hash_alg == 0) {
        hashalgorithm_value = hashalgorithm::SHA_256;
        SECM_LOG_I() << "[SecManagerTestClient] SHA_256 calculation";
    } else if (hash_alg == 1) {
        hashalgorithm_value = hashalgorithm::SHA_512;
        SECM_LOG_I() << "[SecManagerTestClient] SHA_512 calculation";
    } else {
        SECM_LOG_E() << "[SecManagerTestClient] Hash algorithm not valid";
        return 1;
    }
    if (key_id == 0) {
        keyid_value = rsa_public_key_list::SECURE_FLASH_PUB_KEY;
    }
    // else if(key_id == 1)
    // {
    //     keyid_value = rsa_public_key_list::PARAMETER_SECURE_FLASH_PUBLIC_KEY;
    // }
    else {
        SECM_LOG_E() << "[SecManagerTestClient] key id value is not valid.";
        return 1;
    }
    gethashrequest hash_req{hashalgorithm_value, std::move(package_file_path)};
    auto result_req = m_SecManagerTest_Proxy->GetHash(std::move(hash_req));
    gethashresult ret_value_hash;
    ret_value_hash = result_req.get().hash_result;
    if (ret_value_hash.result == crypresult::FAILURE) {
        SECM_LOG_E() << "[SecManagerTestClient] calculate hash failed.";
        return 1;
    } else {
        std::stringstream datavaule;
        datavaule << std::hex;
        for (size_t currentIndex{0U};
             currentIndex < ret_value_hash.hash_str.size(); ++currentIndex) {
            datavaule << std::setw(2) << std::setfill('0')
                      << static_cast<int>(
                             ret_value_hash.hash_str[currentIndex]);
        }
        SECM_LOG_I() << "[SecManagerTestClient] hash is " << datavaule.str();
        SECM_LOG_I() << "[SecManagerTestClient] hash success.";
    }
    const std::vector<uint8_t> rsa_signature = get_rsa_signature_hex(
        rsa_file_path);
    rsaverifyrequest rsa_ver_req{keyid_value, rsaalrorithm::RSA_3072,
                                 ret_value_hash.hash_str, rsa_signature};
    auto rsa_verify_result_req = m_SecManagerTest_Proxy->RsaVerify(
        std::move(rsa_ver_req));
    crypresult ret_value_rsa_verify = crypresult::FAILURE;
    ret_value_rsa_verify = rsa_verify_result_req.get().rsa_ver_result;
    if (ret_value_rsa_verify == crypresult::SUCCESS) {
        SECM_LOG_I() << "check rsa verify result, result is success";
        return 0;
    } else {
        SECM_LOG_I() << "check rsa verify result, result is failed";
        return 1;
    }
}

std::vector<uint8_t> SecManagerTestClient::get_rsa_signature_hex(
    std::string rsa_filePath) {
    std::vector<uint8_t> rsa_signature{};
    std::ifstream file(rsa_filePath);

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line, ',')) {
            std::stringstream ss(line);
            uint16_t value;
            ss >> std::hex >> value;
            rsa_signature.push_back(static_cast<uint8_t>(value));
        }

        file.close();
        std::cout << std::endl;
    } else {
        std::cout << "cannot open the signature file: " << rsa_filePath
                  << std::endl;
    }
    return rsa_signature;
}

uint8_t SecManagerTestClient::rsaverify(int key_id, int sig_alg,
                                        uint8_t *hash_str, int hash_len,
                                        uint8_t *sig_str, int sig_len) {
    SECM_LOG_I() << "[SecManagerTestClient] hash_value, sig_value init";
    if (hash_len <= 0) {
        return 1;
    }
    if (sig_len <= 0) {
        return 1;
    }
    rsa_public_key_list keyid_value;
    rsaalrorithm rsaalrorithm_value;
    uint8_t *hash_value = (uint8_t *)malloc(hash_len);
    if (hash_value == nullptr) {
        return 1;
    }
    uint8_t *sig_value = (uint8_t *)malloc(sig_len);
    if (sig_value == nullptr) {
        free(hash_value);
        return 1;
    }
    memset(hash_value, 0, hash_len);
    memset(sig_value, 0, sig_len);
    memcpy(&hash_value[0], hash_str, hash_len);
    memcpy(&sig_value[0], sig_str, sig_len);
    std::vector<uint8_t> hash_data;
    std::vector<uint8_t> sig_data;

    if (m_SecManagerTest_Proxy == nullptr) {
        free(hash_value);
        free(sig_value);
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    } else {
        SECM_LOG_I() << "[SecManagerTestClient] Service found";
    }

    if (key_id == 0) {
        keyid_value = rsa_public_key_list::SECURE_FLASH_PUB_KEY;
    } else {
        SECM_LOG_E() << "[SecManagerTestClient] key id value is not valid.";
        keyid_value = rsa_public_key_list(key_id);
    }

    if (sig_alg == 0) {
        SECM_LOG_I() << "[SecManagerTestClient] RSA 3072 verification";
        rsaalrorithm_value = rsaalrorithm::RSA_3072;
    } else if (sig_alg == 1) {
        SECM_LOG_I() << "[SecManagerTestClient] RSA 4096 verification";
        rsaalrorithm_value = rsaalrorithm::RSA_4096;
    } else {
        SECM_LOG_E() << "[SecManagerTestClient] rsa algorithm is not valid.";
        rsaalrorithm_value = rsaalrorithm(sig_alg);
    }

    hash_data.assign(&hash_value[0], hash_value + hash_len);
    sig_data.assign(&sig_value[0], sig_value + sig_len);
    SECM_LOG_I() << "[SecManagerTestClient] input hash length:" << hash_len;
    SECM_LOG_I() << "[SecManagerTestClient] input signature length:" << sig_len;

    rsaverifyrequest rsa_ver_req{keyid_value, rsaalrorithm_value, hash_data,
                                 sig_data};
    auto result_req = m_SecManagerTest_Proxy->RsaVerify(std::move(rsa_ver_req));
#if defined(__cpp_exceptions)
    crypresult ret_value_rsa_verify = crypresult::FAILURE;
    ret_value_rsa_verify = result_req.get().rsa_ver_result;
    if (ret_value_rsa_verify == crypresult::SUCCESS) {
        SECM_LOG_I() << "check rsa verify result, result is success";
    } else {
        SECM_LOG_I() << "check rsa verify result, result is failed";
    }
#else
    SECM_LOG_E() << " __cpp_exceptions is not defined, cannot get the result";
#endif
    free(hash_value);
    free(sig_value);

    return 0;
}

uint64_t SecManagerTestClient::hexstringtobyte(unsigned char *in,
                                               uint64_t input_len,
                                               uint8_t *out) {
    uint64_t rv = 0;
    if (input_len == 0) {
        return 1;
    }
    for (size_t i = 0; i < input_len; i += 2) {
        std::stringstream ss;
        ss << std::hex << in[i];
        ss << std::hex << in[i + 1];
        uint16_t byte_value;
        ss >> std::hex >> byte_value;
        out[i / 2] = static_cast<unsigned char>(byte_value);
    }
    return rv;
}

uint8_t SecManagerTestClient::InjectKey(int key_id, std::string payload_path) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    uint8_t data_ptr[1024] = {0};
    uint64_t dataSize = sizeof(data_ptr);

    SECM_LOG_I() << "[SecManagerTestClient]: dataSize: " << dataSize;

    std::ifstream payload_file(payload_path, std::ios::binary | std::ios::ate);
    if (!payload_file.is_open()) {
        SECM_LOG_I() << "Failed to open file: " << payload_path;
        return 1;
    }
    std::streamsize file_size = payload_file.tellg();
    payload_file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(file_size);
    if (!payload_file.read(reinterpret_cast<char *>(buffer.data()),
                           file_size)) {
        std::cerr << "Failed to read file: " << payload_path << std::endl;
        return 1;
    }
    payload_file.close();

    auto result_req = m_SecManagerTest_Proxy->InjectKey((uint8_t)key_id,
                                                        buffer);

    KeyInjectionResult inject_result;
    inject_result = result_req.get().inject_result;
    SECM_LOG_I() << "Inject key, key_id: (" << inject_result.key_id
                 << ") inject result: ("
                 << ara::log::HexFormat((uint8_t)inject_result.inject_status)
                 << ") "
                 << (((bool)inject_result.inject_status) ? "fail" : "success");
    return 0;
}

uint8_t SecManagerTestClient::GetKeyInjectResult(int key_id,
                                                 int storage_location) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->GetKeyInjectResult(
        (uint8_t)key_id, (uint8_t)storage_location);

    KeyInjectionResult inject_result;
    inject_result = result_req.get().inject_result;
    SECM_LOG_I() << "Get key inject result, key_id:(" << inject_result.key_id
                 << ") inject result:("
                 << ara::log::HexFormat((uint8_t)inject_result.inject_status)
                 << ") "
                 << (((bool)inject_result.inject_status) ? "fail" : "success");
    return 0;
}

uint8_t SecManagerTestClient::GetAllKeyInjectResult(
    std::vector<uint8_t> key_list) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";
    auto result_req = m_SecManagerTest_Proxy->GetALLKeyInjectResult(key_list);
    std::vector<KeyInjectionReturnCode> key_status;
    key_status = result_req.get().keystatus;
    std::cout << "key status:";
    for (const auto &status : key_status) {
        std::cout << static_cast<int>(status) << " ";
    }
    std::cout << "\n";
    SECM_LOG_I() << "status for 2701 key in keystore is :"
                 << (uint8_t)key_status[0];
    SECM_LOG_I() << "status for 2701 key in rpmb is :"
                 << (uint8_t)key_status[1];
    SECM_LOG_I() << "status for 2711 key in keystore is :"
                 << (uint8_t)key_status[2];
    SECM_LOG_I() << "status for 2711 key in rpmb is :"
                 << (uint8_t)key_status[3];
    SECM_LOG_I() << "status for JTAG locking password on efuse is :"
                 << (uint8_t)key_status[4];
    SECM_LOG_I() << "status for  Bosch Secure flash public key on rpmb is :"
                 << (uint8_t)key_status[5];
    SECM_LOG_I() << "status for  OEM Secure flash public key on rpmb is :"
                 << (uint8_t)key_status[6];
    SECM_LOG_I() << "status for KTK on efuse is :" << (uint8_t)key_status[7];
    return 0;
}

uint8_t SecManagerTestClient::SetLifecycle(std::string life_cycle_req_path) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    std::ifstream request_file(life_cycle_req_path,
                               std::ios::binary | std::ios::ate);
    if (!request_file.is_open()) {
        SECM_LOG_I() << "Failed to open file: " << life_cycle_req_path;
        return 1;
    }
    std::streamsize file_size = request_file.tellg();
    request_file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(file_size);
    if (!request_file.read(reinterpret_cast<char *>(buffer.data()),
                           file_size)) {
        std::cerr << "Failed to read file: " << life_cycle_req_path
                  << std::endl;
        return 1;
    }
    request_file.close();

    auto result_req = m_SecManagerTest_Proxy->SetLifecycle(buffer);

    if (result_req.get().set_lifecycle_result == crypresult::SUCCESS) {
        SECM_LOG_I() << "Set lifecycle success";
    } else {
        SECM_LOG_I() << "Set lifecycle failed";
    }
    return 0;
}

uint8_t SecManagerTestClient::GetRBChallenge() {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->GetRBChallenge();

    getseedresult ret_value_seed;

    ret_value_seed = result_req.get().challenge_result;
    if (ret_value_seed.result == crypresult::FAILURE) {
        SECM_LOG_E() << "[SecManagerTestClient] get RB challenge failed.";
    } else {
        SECM_LOG_I() << "[SecManagerTestClient] get RB challenge success.";
        int loop = 0;
        for (loop = 0; loop < ret_value_seed.seed_str.size() / 64; loop++) {
            std::stringstream datavaule;
            datavaule << std::hex;
            for (size_t currentIndex = loop * 64;
                 currentIndex < (loop + 1) * 64; ++currentIndex) {
                datavaule << std::setw(2) << std::setfill('0')
                          << static_cast<int>(
                                 ret_value_seed.seed_str[currentIndex]);
            }
            SECM_LOG_I() << "[SecManagerTestClient] loop is " << loop
                         << " Seed is " << datavaule.str();
        }

        {
            std::stringstream datavaule;
            datavaule << std::hex;
            for (size_t currentIndex = loop * 64;
                 currentIndex < ret_value_seed.seed_str.size();
                 ++currentIndex) {
                datavaule << std::setw(2) << std::setfill('0')
                          << static_cast<int>(
                                 ret_value_seed.seed_str[currentIndex]);
            }
            SECM_LOG_I() << "[SecManagerTestClient] loop is " << loop
                         << " Seed is " << datavaule.str();
        }
    }
    return 0;
}

uint8_t SecManagerTestClient::VerifyRBResponse(
    std::string life_cycle_req_path) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    std::ifstream request_file(life_cycle_req_path,
                               std::ios::binary | std::ios::ate);
    if (!request_file.is_open()) {
        SECM_LOG_I() << "Failed to open file: " << life_cycle_req_path;
        return 1;
    }
    std::streamsize file_size = request_file.tellg();
    request_file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(file_size);
    if (!request_file.read(reinterpret_cast<char *>(buffer.data()),
                           file_size)) {
        std::cerr << "Failed to read file: " << life_cycle_req_path
                  << std::endl;
        return 1;
    }
    request_file.close();

    auto result_req = m_SecManagerTest_Proxy->VerifyRBResponse(buffer);

    if (result_req.get().result == crypresult::SUCCESS) {
        SECM_LOG_I() << "Verify RB secure access response success";
    } else {
        SECM_LOG_I() << "Verify RB secure access response failed";
    }
    return 0;
}

uint8_t SecManagerTestClient::SetSecureFlag(int flag) {
    if (flag != 0 && flag != 1) {
        std::cerr << "Flag only support value 0 or 1" << std::endl;
        return 1;
    }

    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->SetSecureFlag((uint8_t)flag);

    if (result_req.get().result == crypresult::SUCCESS) {
        SECM_LOG_I() << "Set Secure Flag (" << flag << ") success";
    } else {
        SECM_LOG_I() << "Set Secure Flag (" << flag << ") failed";
    }
    return 0;
}

uint8_t SecManagerTestClient::GetSecureFlag() {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->GetSecureFlag();

    SecureFlagResult flag_ret;

    flag_ret = result_req.get().result;
    if (flag_ret.result == crypresult::SUCCESS) {
        SECM_LOG_I() << "Get Secure Flag success, Flag is (" << flag_ret.flag
                     << ")";
    } else {
        SECM_LOG_I() << "Get Secure Flag failed";
    }
    return 0;
}

int SecManagerTestClient::CaculateCMAC(std::vector<uint8_t> key,
                                       std::vector<uint8_t> message,
                                       std::vector<uint8_t> &cmac_result) {
    CMAC_CTX *cmac_ctx = CMAC_CTX_new();
    if (cmac_ctx == nullptr) {
        SECM_LOG_E() << "Failed to create CMAC context.";
        return -1;
    }

    if (CMAC_Init(cmac_ctx, key.data(), key.size(), EVP_aes_128_cbc(),
                  nullptr) != 1) {
        SECM_LOG_E() << "Failed to initialize CMAC.";
        CMAC_CTX_free(cmac_ctx);
        return -1;
    }

    if (CMAC_Update(cmac_ctx, message.data(), message.size()) != 1) {
        SECM_LOG_E() << "Failed to update CMAC.";
        CMAC_CTX_free(cmac_ctx);
        return -1;
    }

    cmac_result.resize(16);
    size_t cmac_len = 0;
    if (CMAC_Final(cmac_ctx, cmac_result.data(), &cmac_len) != 1) {
        SECM_LOG_E() << "Failed to finalize CMAC.";
        CMAC_CTX_free(cmac_ctx);
        return -1;
    }

    // SECM_LOG_I() << "key Result: ";
    // for (size_t i = 0; i < cmac_len; i++) {
    //     SECM_LOG_I() << ara::log::HexFormat(key[i]);
    // }
    // SECM_LOG_I() << "message Result: ";
    // for (size_t i = 0; i < cmac_len; i++) {
    //     SECM_LOG_I() << ara::log::HexFormat(message[i]);
    // }
    // SECM_LOG_I() << "CMAC Result: ";
    // for (size_t i = 0; i < cmac_len; i++) {
    //     SECM_LOG_I() << ara::log::HexFormat(cmac_result[i]);
    // }

    CMAC_CTX_free(cmac_ctx);
    return 0;
}

int SecManagerTestClient::OemSecuressAccessTest(int level,
                                                std::vector<uint8_t> &key) {
    auto result_seed = m_SecManagerTest_Proxy->GetSeed(16).get().seed_result;
    if (result_seed.result != crypresult::FAILURE) {
        SECM_LOG_I() << "OEM Secure Access Get Seed Success";
        std::vector<uint8_t> cmac;
        cmac.reserve(16);
        std::vector<uint8_t> sa_key(key.begin() + 4, key.begin() + 20);
        if (CaculateCMAC(sa_key, result_seed.seed_str, cmac) != 0) {
            SECM_LOG_E() << "Generate CMAC By OPENSSL Fail";
            return -1;
        }

        secaccverifyrequest sec_acc_req = {level, cmac};
        auto result_oem_ac = m_SecManagerTest_Proxy->SecAccVerify(sec_acc_req);
        if (result_oem_ac.get().sec_acc_ver_result == crypresult::FAILURE) {
            SECM_LOG_E() << "OEM Secure Access with MCU Key Verify Fail";
            return -1;
        } else {
            return 0;
        }
    } else {
        SECM_LOG_E() << "OEM Secure Access Get Seed Fail";
        return -1;
    }
}

uint8_t SecManagerTestClient::AutoTest(int rounds = 1) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    SECM_LOG_I() << "++++ Sec Manager Auto Test Start ++++\n";

    int round = 0;
    int ret = 0;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputSetSecureFlag>
        result_secure_flag;
    for (; round < rounds; round++) {
        SECM_LOG_I() << "---- Life Cycle Auto Test Start ----";
        auto result_lifecycle = m_SecManagerTest_Proxy->GetLifecycle();
        LifecycleState current_lifecycle =
            result_lifecycle.get().current_lifecycle_state;
        if (current_lifecycle == LifecycleState::RB_LIFECYCLE_STATE_INVALID) {
            ret = -1;
            break;
        }
        SECM_LOG_I() << "Current Lifecycle Is ("
                     << static_cast<uint8_t>(current_lifecycle) << ")";
        SECM_LOG_I() << "---- Life Cycle Auto Test End ----\n";

        SECM_LOG_I() << "---- OTA Verify Auto Test Start ----";
        SECM_LOG_I() << "---- OTA Verify With Secure Flag Enable ----";
        result_secure_flag = m_SecManagerTest_Proxy->SetSecureFlag(1);
        if (result_secure_flag.get().result == crypresult::SUCCESS) {
            SECM_LOG_I() << "Set Secure Flag To Enable Success";
        } else {
            SECM_LOG_E() << "Set Secure Flag To Enable Failed";
            ret = -1;
            break;
        }
        rsaverifyrequest rsa_ver_req{rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                                     rsaalrorithm::RSA_3072,
                                     TestOemOtaDigestHash, TestOemOtaSignature};
        auto result_ota = m_SecManagerTest_Proxy->RsaVerify(rsa_ver_req);
        if (result_ota.get().rsa_ver_result == crypresult::SUCCESS) {
            SECM_LOG_I() << "---- OTA Verify Auto Test Success ----";
        } else {
            SECM_LOG_E() << "---- OTA Verify Auto Test Fail ----";
            ret = -1;
            break;
        }
        SECM_LOG_I() << "---- Secure Flag Disable ----";
        result_secure_flag = m_SecManagerTest_Proxy->SetSecureFlag(0);
        if (result_secure_flag.get().result == crypresult::SUCCESS) {
            SECM_LOG_I() << "Set Secure Flag To Disable Success";
        } else {
            SECM_LOG_E() << "Set Secure Flag To Disable Failed";
            ret = -1;
            break;
        }
        SECM_LOG_I() << "---- OTA Verify Auto Test End ----\n";
        SECM_LOG_I() << "---- Key Inject (RPMB) Auto Test Start ----";
        auto result_inject = m_SecManagerTest_Proxy->InjectKey(
            1, Test2701PayloadForRPMB);
        if (!static_cast<bool>(
                result_inject.get().inject_result.inject_status)) {
            SECM_LOG_I() << "Inject OEM 2701 Key Into RPMB Success";
        } else {
            SECM_LOG_E() << "Inject OEM 2701 Key Into RPMB Fail";
            ret = -1;
            break;
        }
        result_inject = m_SecManagerTest_Proxy->InjectKey(
            2, Test2711PayloadForRPMB);
        if (!static_cast<bool>(
                result_inject.get().inject_result.inject_status)) {
            SECM_LOG_I() << "Inject OEM 2711 Key Into RPMB Success";
        } else {
            SECM_LOG_E() << "Inject OEM 2711 Key Into RPMB Fail";
            ret = -1;
            break;
        }

        SECM_LOG_I() << "---- Key Inject (RPMB) Auto Test End ----\n";
        SECM_LOG_I() << "---- Key Inject (Keystore) Auto Test Start ----";
        result_inject = m_SecManagerTest_Proxy->InjectKey(
            1, Test2701PayloadForKeyStore);
        if (!static_cast<bool>(
                result_inject.get().inject_result.inject_status)) {
            SECM_LOG_I() << "Inject OEM 2701 Key Into Keystore Success";
        } else {
            SECM_LOG_E() << "Inject OEM 2701 Key Into Keystore Fail";
            ret = -1;
            break;
        }
        SECM_LOG_I() << "wait for 20s for mcu finish store key into nor flash.";
        std::this_thread::sleep_for(std::chrono::seconds(20));
        result_inject = m_SecManagerTest_Proxy->InjectKey(
            2, Test2711PayloadForKeyStore);
        if (!static_cast<bool>(
                result_inject.get().inject_result.inject_status)) {
            SECM_LOG_I() << "Inject OEM 2711 Key Into Keystore Success";
        } else {
            SECM_LOG_E() << "Inject OEM 2711 Key Into Keystore Fail";
            ret = -1;
            break;
        }
        SECM_LOG_I() << "---- Key Inject (Keystore) Auto Test End ----\n";

        SECM_LOG_I() << "---- OEM Secure Access Auto Test Start ----";
        ara::core::Future<com::bosch::wave3::sec_manager::OutputSecAccVerify>
            result_oem_ac;
        secaccverifyrequest sec_acc_req{1, OemSecureAccessByPassData};
        int oem_sa_ret = -1;
        if (current_lifecycle != LifecycleState::RB_LIFECYCLE_STATE_SERIES) {
            SECM_LOG_I() << "---- OEM Secure Access By Pass Test Start ----";
            SECM_LOG_I()
                << "---- OEM Secure Access By Pass 2701 Test Start ----";
            oem_sa_ret = OemSecuressAccessTest(1, OemSecureAccessByPassData);
            if (oem_sa_ret == 0) {
                SECM_LOG_I() << "OEM Secure Access 2701 By Pass Verify Success";
            } else {
                SECM_LOG_E() << "OEM Secure Access 2701 By Pass Verify Fail";
                ret = -1;
                break;
            }
            SECM_LOG_I()
                << "---- OEM Secure Access By Pass 2711 Test Start ----";
            oem_sa_ret = OemSecuressAccessTest(6, OemSecureAccessByPassData);
            if (oem_sa_ret == 0) {
                SECM_LOG_I() << "OEM Secure Access 2711 By Pass Verify Success";
            } else {
                SECM_LOG_E() << "OEM Secure Access 2701 By Pass Verify Fail";
                ret = -1;
                break;
            }
            SECM_LOG_I() << "---- OEM Secure Access By Pass Test End ----\n";
        }
        SECM_LOG_I() << "wait for 10s for mcu finish store key into nor flash.";
        std::this_thread::sleep_for(std::chrono::seconds(10));
        SECM_LOG_I() << "---- OEM Secure Access Madatory Test Start ----";
        std::vector<uint8_t> mac_data(16, 0x00);
        SECM_LOG_I() << "---- OEM Secure Access With Secure Flag Enable ----";
        result_secure_flag = m_SecManagerTest_Proxy->SetSecureFlag(1);
        if (result_secure_flag.get().result == crypresult::SUCCESS) {
            SECM_LOG_I() << "Set Secure Flag To Enable Success";
        } else {
            SECM_LOG_E() << "Set Secure Flag To Enable Failed";
            ret = -1;
            break;
        }

        SECM_LOG_I()
            << "---- OEM Secure Access 2701 with MCU Key Test Start ----";
        oem_sa_ret = OemSecuressAccessTest(1, Test2701PayloadForKeyStore);
        if (oem_sa_ret == 0) {
            SECM_LOG_I()
                << "OEM Secure Access 2701 with MCU Key Verify Success";
        } else {
            SECM_LOG_E() << "OEM Secure Access Get Seed Fail";
            ret = -1;
            break;
        }
        SECM_LOG_I()
            << "---- OEM Secure Access 2701 with MCU Key Test End ----\n";

        std::this_thread::sleep_for(std::chrono::seconds(1));
        SECM_LOG_I()
            << "---- OEM Secure Access 2711 with MCU Key Test Start ----";
        oem_sa_ret = OemSecuressAccessTest(6, Test2711PayloadForKeyStore);
        if (oem_sa_ret == 0) {
            SECM_LOG_I()
                << "OEM Secure Access 2711 with MCU Key Verify Success";
        } else {
            SECM_LOG_E() << "OEM Secure Access 2711 with MCU Key Verify Fail";
            ret = -1;
            break;
        }
        SECM_LOG_I()
            << "---- OEM Secure Access 2711 with MCU Key Test End ----\n";

        SECM_LOG_I()
            << "---- OEM Secure Access 2701 with SOC Key Test Start ----";
        oem_sa_ret = OemSecuressAccessTest(1, Test2701PayloadForRPMB);
        if (oem_sa_ret == 0) {
            SECM_LOG_I()
                << "OEM Secure Access 2701 with SOC Key Verify Success";
        } else {
            SECM_LOG_E() << "OEM Secure Access 2701 with SOC Key Verify Fail";
            ret = -1;
            break;
        }
        SECM_LOG_I()
            << "---- OEM Secure Access 2701 with SOC Key Test End ----\n";

        SECM_LOG_I()
            << "---- OEM Secure Access 2711 with SOC Key Test Start ----";
        oem_sa_ret = OemSecuressAccessTest(6, Test2711PayloadForRPMB);
        if (oem_sa_ret == 0) {
            SECM_LOG_I()
                << "OEM Secure Access 2711 with SOC Key Verify Success";
        } else {
            SECM_LOG_E() << "OEM Secure Access 2711 with SOC Key Verify Fail";
            ret = -1;
            break;
        }
        SECM_LOG_I()
            << "---- OEM Secure Access 2711 with SOC Key Test End ----\n";
    }
    if (round == rounds && ret == 0)
        SECM_LOG_I() << "++++ Sec Manager Auto Test ALL Pass ++++";
    else
        SECM_LOG_I() << "++++ Sec Manager Auto Test  Pass ++++";
    return 0;
}

uint8_t SecManagerTestClient::InjectOEMKey(uint8_t key_id,
                                           std::string payload_path) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    std::ifstream payload_file(payload_path, std::ios::binary | std::ios::ate);
    if (!payload_file.is_open()) {
        SECM_LOG_I() << "Failed to open file: " << payload_path;
        return 1;
    }
    std::streamsize file_size = payload_file.tellg();
    payload_file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(file_size);
    if (!payload_file.read(reinterpret_cast<char *>(buffer.data()),
                           file_size)) {
        std::cerr << "Failed to read file: " << payload_path << std::endl;
        return 1;
    }
    payload_file.close();

    auto result_req = m_SecManagerTest_Proxy->InjectOEMKey(
        static_cast<KeyID>(key_id), buffer);

    auto result = result_req.get().result;
    SECM_LOG_I() << "Inject key, key_id: (" << key_id << ") inject result: ("
                 << ara::log::HexFormat((uint8_t)result) << ") "
                 << (((bool)(result == op_status::SUCCESS)) ? "success"
                                                            : "fail");
    return 0;
}

uint8_t SecManagerTestClient::InjectSWK1K2(std::string swk1_path,
                                           const std::string swk2_path) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    std::ifstream swk1_file(swk1_path, std::ios::binary | std::ios::ate);
    std::ifstream swk2_file(swk2_path, std::ios::binary | std::ios::ate);
    if (!swk1_file.is_open()) {
        SECM_LOG_I() << "Failed to open file: " << swk1_path;
        return 1;
    }
    if (!swk2_file.is_open()) {
        SECM_LOG_I() << "Failed to open file: " << swk2_path;
        return 1;
    }

    std::streamsize swk1_size = swk1_file.tellg();
    swk1_file.seekg(0, std::ios::beg);
    std::streamsize swk2_size = swk2_file.tellg();
    swk2_file.seekg(0, std::ios::beg);

    std::vector<uint8_t> swk1(swk1_size);
    std::vector<uint8_t> swk2(swk2_size);
    if (!swk1_file.read(reinterpret_cast<char *>(swk1.data()), swk1_size)) {
        std::cerr << "Failed to read file: " << swk1_path << std::endl;
        return 1;
    }
    swk1_file.close();
    if (!swk2_file.read(reinterpret_cast<char *>(swk2.data()), swk2_size)) {
        std::cerr << "Failed to read file: " << swk2_path << std::endl;
        return 1;
    }
    swk2_file.close();

    auto result_req = m_SecManagerTest_Proxy->InjectSWK1K2(swk1, swk2);

    auto result = result_req.get().result;
    if (result == op_status::SUCCESS) {
        SECM_LOG_I() << "Inject SWK1K2 Success";
    } else {
        SECM_LOG_I() << "Inject SWK1K2 Failed";
    }

    return 0;
}

uint8_t SecManagerTestClient::GetPublicKeyCheckSum() {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->GetPublicKeyCheckSum();

    auto result = result_req.get().result;
    if (result.result == op_status::SUCCESS) {
        SECM_LOG_I() << "Get Public Key Checksum Success, Data:";
        print_data(result.pubkey_sum.data(), result.pubkey_sum.size());
    } else {
        SECM_LOG_I() << "Get Public Key Checksum Failed";
    }

    return 0;
}

uint8_t SecManagerTestClient::GetKeyStatus(const uint8_t key_id) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->GetKeyStatus(
        static_cast<KeyID>(key_id));

    auto result = result_req.get().result;
    if (result.result == op_status::SUCCESS) {
        SECM_LOG_I() << "Get key status success, key_id: (" << key_id
                     << ") status:("
                     << (((uint8_t)result.status == 0x01) ? "Provisioned"
                                                          : "NotProvisioned")
                     << ") ";
    } else {
        SECM_LOG_I() << "Get key status, failed";
    }

    return 0;
}

uint8_t SecManagerTestClient::ResetRPAKey(std::string payload_path) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    std::ifstream payload_file(payload_path, std::ios::binary | std::ios::ate);
    if (!payload_file.is_open()) {
        SECM_LOG_I() << "Failed to open file: " << payload_path;
        return 1;
    }
    std::streamsize file_size = payload_file.tellg();
    payload_file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(file_size);
    if (!payload_file.read(reinterpret_cast<char *>(buffer.data()),
                           file_size)) {
        std::cerr << "Failed to read file: " << payload_path << std::endl;
        return 1;
    }
    payload_file.close();

    auto result_req = m_SecManagerTest_Proxy->ResetRPAKey(buffer);

    auto result = result_req.get().result;
    if (result == op_status::SUCCESS) {
        SECM_LOG_I() << "Reset RPA Key Success";
    } else {
        SECM_LOG_I() << "Reset RPA Key Failed";
    }

    return 0;
}

uint8_t SecManagerTestClient::VerifyOEMResponse(const uint8_t oem_id,
                                                const uint8_t oem_sa_level,
                                                std::string oem_sa_hex) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    std::vector<uint8_t> response_data;
    if (oem_sa_hex.length() % 2) {
        SECM_LOG_I() << "HEX String Length should EVEN";
        return 1;
    }

    response_data.reserve(oem_sa_hex.size() / 2);
    hexstringtobyte((unsigned char *)oem_sa_hex.data(), oem_sa_hex.length(),
                    response_data.data());

    OemSAResponse oem_sa_response{static_cast<OemID>(oem_id),
                                  static_cast<SecurityLevel>(oem_sa_level),
                                  response_data};

    auto result_req = m_SecManagerTest_Proxy->VerifyOEMResponse(
        oem_sa_response);

    auto result = result_req.get().result;
    if (result == op_status::SUCCESS) {
        SECM_LOG_I() << "OEM:" << ara::log::HexFormat(oem_id)
                     << "Level:" << ara::log::HexFormat(oem_sa_level)
                     << "Verify Success";
    } else {
        SECM_LOG_I() << "OEM:" << ara::log::HexFormat(oem_id)
                     << "Level:" << ara::log::HexFormat(oem_sa_level)
                     << "Verify Failure";
    }

    return 0;
}

uint8_t SecManagerTestClient::GetOemData(const uint8_t key_id) {
    std::unique_ptr<TEE_CLIENT::KeyProv> key_prov_handle =
        std::make_unique<TEE_CLIENT::KeyProv>();
    if (!key_prov_handle->IsServiceValid()) {
        SECM_LOG_E() << "Key Prov Service is not Valid";
    }

    std::vector<uint8_t> receive_vec;
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;

    result = key_prov_handle->RetrieveSecData(key_id, receive_vec);
    if (result == TEE_CLIENT::ErrorCode::Success) {
        SECM_LOG_I() << "Retrieve Data Success.";
        PrintHexData(receive_vec.data(), receive_vec.size());
    } else {
        SECM_LOG_E() << "Retrieve Data Failure";
    }

    return 0;
}

void SecManagerTestClient::PrintHexData(uint8_t *data, uint32_t data_len) {
    SECM_LOG_D() << "Data Begin: ";
    for (uint32_t i = 0; i < (data_len) / 16; i++) {
        SECM_LOG_D() << ara::log::HexFormat(data[16 * i])
                     << ara::log::HexFormat(data[16 * i + 1])
                     << ara::log::HexFormat(data[16 * i + 2])
                     << ara::log::HexFormat(data[16 * i + 3])
                     << ara::log::HexFormat(data[16 * i + 4])
                     << ara::log::HexFormat(data[16 * i + 5])
                     << ara::log::HexFormat(data[16 * i + 6])
                     << ara::log::HexFormat(data[16 * i + 7])
                     << ara::log::HexFormat(data[16 * i + 8])
                     << ara::log::HexFormat(data[16 * i + 9])
                     << ara::log::HexFormat(data[16 * i + 10])
                     << ara::log::HexFormat(data[16 * i + 11])
                     << ara::log::HexFormat(data[16 * i + 12])
                     << ara::log::HexFormat(data[16 * i + 13])
                     << ara::log::HexFormat(data[16 * i + 14])
                     << ara::log::HexFormat(data[16 * i + 15]);
    }
    for (uint32_t i = (data_len - (data_len) % 16); i < data_len; i++) {
        SECM_LOG_D() << ara::log::HexFormat(data[i]);
    }
    SECM_LOG_D() << "Data End: ";
}

uint8_t SecManagerTestClient::GetTC377Lifecycle(void) {
    if (m_SecManagerTest_Proxy == nullptr) {
        return 1;
    }
    auto result_req = m_SecManagerTest_Proxy->GetTC377Lifecycle();
    LifecycleState current_lifecycle_state;
#if defined(__cpp_exceptions)
    current_lifecycle_state = result_req.get().current_lifecycle_state;
    switch (current_lifecycle_state) {
    case LifecycleState::RB_LIFECYCLE_STATE_INIT:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is init("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is production("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_CUSTOM:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is custom("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_SERIES:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is series("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    case LifecycleState::RB_LIFECYCLE_STATE_RETURN:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is RB_return("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    default:
        SECM_LOG_I()
            << "[SecManagerTestClient] current lifecycle state is invaild("
            << (uint8_t)(current_lifecycle_state) << ")";
        break;
    }
#else
    SECM_LOG_E() << " __cpp_exceptions is not defined, cannot get the result";
#endif
    return 0;
}

uint8_t SecManagerTestClient::SetJtagPflashPassword(std::string jtag_hex,
                                                    std::string pflash_hex,
                                                    uint8_t op_code) {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    std::vector<uint8_t> jtag_vec = HexStringToBytes(jtag_hex);
    std::vector<uint8_t> pflash_vec = HexStringToBytes(pflash_hex);
    auto result_req = m_SecManagerTest_Proxy->SetJtagPflashPassword(
        jtag_vec, pflash_vec, static_cast<KeyOpCode>(op_code));

    auto result = result_req.get().result;
    SECM_LOG_I() << "Set Jtag Pflash Password Result: ("
                 << ara::log::HexFormat(result) << ")";

    return 0;
}

uint8_t SecManagerTestClient::GetJtagPflashProtectionStatus() {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->GetJtagPflashProtectionStatus();

    auto result = result_req.get().result;
    SECM_LOG_I() << "Get Jtag Pflash Protection Stauts: ("
                 << ara::log::HexFormat(result) << ")";

    return 0;
}

uint8_t SecManagerTestClient::GetHSMStatus() {
    if (m_SecManagerTest_Proxy == nullptr) {
        SECM_LOG_I() << "[SecManagerTestClient] Service not found";
        return 1;
    }
    SECM_LOG_I() << "[SecManagerTestClient] Service found :";

    auto result_req = m_SecManagerTest_Proxy->GetHSMStatus();

    auto result = result_req.get().result;
    SECM_LOG_I() << "Get HSM Status: (" << ara::log::HexFormat(result) << ")";

    return 0;
}

std::vector<uint8_t> SecManagerTestClient::HexStringToBytes(
    const std::string &hex) {
    if (hex.length() % 2 != 0) {
        throw std::invalid_argument("Hex string length must be even");
    }

    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byteStr = hex.substr(i, 2);  // Take two characters
        uint8_t byte = static_cast<uint8_t>(std::stoi(byteStr, nullptr, 16));
        bytes.push_back(byte);
    }
    return bytes;
}
