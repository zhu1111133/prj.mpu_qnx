#ifndef SECMANAGERCLIENT_H
#define SECMANAGERCLIENT_H
#include <string>
#include <vector>
#include <csignal>
#include <thread>
#include <sstream>
#include <iomanip>
#include <memory>
#include <chrono>
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"
#include "ara/runtime.h"
#include "pkcs11_rsa_test_data.h"
#include "persist_handle.hpp"
#include "key_provision.hpp"
#include "SecMLog.h"

#include "com/bosch/wave3/sec_manager/secmanagerinterface_proxy.h"

// #include "keyInjectionimplpkcs.hpp"

// using namespace ara::exec;
// using namespace ara::core;
// using namespace ara::log;
// using namespace com::bosch::wave3::sec_manager;

#define DATA_FILE_NAME "test.wrapped_data"
#define RSA_PUBLIC_KEY_DUMMY "RSA_PUBLIC_KEY_DUMMY.wrapped_data"
#define OEM_SECURE_FLASH_PUBLIC_KEY "OEM_SECURE_FLASH_PUBLIC_KEY.wrapped_data"
#define OEM_PRE2701KEY "OEM_PRE2701KEY.wrapped_data"
#define OEM_PRE2711KEY "OEM_PRE2711KEY.wrapped_data"
#define AES_SECRET_KEY_DUMMY "AES_SECRET_KEY_DUMMY.wrapped_data"
#define CMAC_HEXSTRING_LENGTH 32

extern const char *path;

class SecManagerTestClient {
 private:
    // ara::log::Logger &myLogger;
    std::unique_ptr<
        com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy>
        m_SecManagerTest_Proxy = nullptr;

    void print_data(uint8_t *data, uint64_t size);
    uint64_t read_data(uint8_t *data, uint64_t *size, const char *fileName);
    uint64_t hexstringtobyte(unsigned char *in, uint64_t input_len,
                             uint8_t *out);
    // std::shared_ptr<KeyInjectionPKCSImpl> mKeyInjectionpkcsImplPtr{nullptr};

 public:
    SecManagerTestClient();
    /*methods*/
    uint8_t GetLifecycleState(void);
    uint8_t GetSignatureKeyType(void);
    uint8_t getseed(int seed_len);
    uint8_t secaccverify(int sec_level, uint8_t *in_string, int in_string_len);
    uint8_t gethash(int hash_alg, string file_path);
    uint8_t signature_verify(int key_id, int hash_alg, string package_file_path,
                             std::string rsa_file_path);
    std::vector<uint8_t> get_rsa_signature_hex(std::string rsa_filePath);
    uint8_t rsaverify(int key_id, int sig_alg, uint8_t *hash_str, int hash_len,
                      uint8_t *sig_str, int sig_len);
    uint8_t GetKeyInjectResult(int key_id, int storage_location);
    uint8_t InjectKey(int key_id, std::string payload_path);
    uint8_t SetLifecycle(std::string life_cycle_req_path);
    uint8_t GetRBChallenge();
    uint8_t VerifyRBResponse(std::string life_cycle_req_path);
    uint8_t GetAllKeyInjectResult(std::vector<uint8_t> key_list);
    uint8_t SetSecureFlag(int flag);
    uint8_t GetSecureFlag();
    uint8_t AutoTest(int rounds);
    int CaculateCMAC(std::vector<uint8_t> key, std::vector<uint8_t> message,
                     std::vector<uint8_t> &cmac_result);
    int OemSecuressAccessTest(int level, std::vector<uint8_t> &key);
    uint8_t InjectOEMKey(const uint8_t key_id, std::string payload_path);
    uint8_t InjectSWK1K2(std::string swk1_path, const std::string swk2_path);
    uint8_t GetPublicKeyCheckSum();
    uint8_t GetKeyStatus(const uint8_t key_id);
    uint8_t ResetRPAKey(std::string key_path);
    uint8_t VerifyOEMResponse(const uint8_t oem_id, const uint8_t oem_sa_level,
                              std::string oem_sa_hex);
    uint8_t GetOemData(const uint8_t key_id);
    uint8_t GetTC377Lifecycle();
    uint8_t SetJtagPflashPassword(std::string jtag_pwd, std::string pflash_pwd,
                                  uint8_t op_code);
    uint8_t GetJtagPflashProtectionStatus();
    uint8_t GetHSMStatus();
    void PrintHexData(uint8_t *data, uint32_t data_len);
    std::vector<uint8_t> HexStringToBytes(const std::string &hex);
};
#endif  // SECMANAGERCLIENT_H
