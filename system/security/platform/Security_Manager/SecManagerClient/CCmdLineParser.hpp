#ifndef SECURITY_CCMDPARSER_HPP
#define SECURITY_CCMDPARSER_HPP

/* STL Headers */
#include <unistd.h>
#include <getopt.h>
#include <vector>
#include <string>
#include <iomanip>
#include "pkcs11_rsa_test_data.h"
#include <cstring>

const char *path;
std::vector<uint8_t> key_list = {0x01, 0x02, 0x03, 0x04,
                                 0x05, 0x06, 0x07, 0x08};
class CCmdLineParser {
 public:
    enum SEC_MANAGER_CMD {
        GetSeed = 1,
        SecAccVerify,
        GetHash,
        RsaVerify,
        GetLifecycleState,
        GetSignatureKeyType,
        signature_verify,
        InjectKey,
        GetKeyInjectResult,
        SetLifecycle,
        GetRBChallenge,
        VerifyRBResponse,
        GetAllKeyInjectResult,
        SetSecureFlag,
        GetSecureFlag,
        AutoTest,
        InjectOemKey,
        InjectSWK1K2,
        GetKeyStatus,
        GetPublicKeyCheckSum,
        ResetRPAKey,
        GetOemData,
        GetTC377Lifecycle,
        SetJtagPflashPassword,
        EraseJtagPflashPassword,
        GetJtagPflashProtectionStatus,
        GetHSMStatus,
        INVALID,
    };

    SEC_MANAGER_CMD m_cmd = INVALID;
    int m_aes_key_id = 0;
    int m_rsa_key_id = 0;
    int m_oem_rsa_key_id = 0;
    int m_seed_len = 0;
    int m_cmac_len = 0;
    int m_hash_len = 0;
    int m_sig_len = 0;
    int m_sec_level = 1;
    int m_hash_alg = 0;
    int m_sig_alg = 0;
    int m_rsa_pub_key_id = 0;
    int m_key_id = 0;
    int m_storage_location = 0;
    int m_flag = 0;
    int m_rounds = 1;
    int m_oem_id = 0;
    int m_sa_level = 0;

    const char *hash_str;
    const char *sig_str;
    const char *pkg_path;
    const char *rsa_path;
    unsigned char *m_cmac_str;
    unsigned char *m_hash_str;
    unsigned char *m_sig_str;
    ara::core::String m_pkg_path;
    std::string m_rsa_path;
    std::string m_payload_path;
    std::string m_life_cycle_req_path;
    std::string m_swk1_path;
    std::string m_swk2_path;
    std::string m_sa_hex;
    std::string m_jtag_hex;
    std::string m_pflash_hex;

    static void ShowUsage(void) {
        std::cout << "Usage:\n";
        std::cout
            << "-h or --help                               :Prints this help\n";
        std::cout << "GetLifecycleState                              "
                     ":GetLifecycleState service\n";
        std::cout << "GetSignatureKeyType                            "
                     ":GetSignatureKeyType service\n";
        std::cout << "GetSeed seed_len(16):to generate a 16 byte random seed\n";
        std::cout << "SecAccVerify sec_level(1,6), cmac_str(a string of 32 "
                     "characters) :to verify the secure access\n";
        std::cout
            << "GetHash hash_alg(0,1), file_path :to generate a hash value\n";
        std::cout << "RsaVerify key_id(0), sig_alg(0,1), hash_str,sig_str:to "
                     "verify the rsa signature\n";
        std::cout << "signature_verify "
                     "key_id(0(SECURE_FLASH_PUB_KEY)/"
                     "1(PARAMETER_SECURE_FLASH_PUBLIC_KEY)), "
                     "hash_alg(0(sha256),1(sha512)), package_file,rsa_file:to "
                     "verify the rsa signature\n";
        std::cout << "InjectKey key_id(1:2701,2:2711,3:jtag,4:bosch secure "
                     "flash pub key, 5:oem secure flash pub key, 6:KTK) "
                     "payload_path:inject key\n";
        std::cout << "GetKeyInjectResult  key_id(1:2701,2:2711,3:jtag,4:bosch "
                     "secure flash pub key, 5:oem secure flash pub key, 6:KTK) "
                     "storage_location(1:efuse, 2:keystore, 3:rpmb):check key "
                     "injection status\n";
        std::cout << "GetAllKeyInjectResult\n";
        std::cout
            << "SetLifecycle  Lifecycle_request_path :SetLifecycle service\n";
        std::cout << "GetRBChallenge                        :GetRBChallenge "
                     "service\n";
        std::cout << "VerifyRBResponse  rb_response_path    :VerifyRBResponse "
                     "service\n";
        std::cout << "SetSecureFlag  flag(0,1)    :Set secure flag for "
                     "mandotary enable "
                     "secure feature.\n";
        std::cout << "GetSecureFlag               :Get secure flag, 1: "
                     "secure feature is mandatory enabled, 0: secure feature "
                     "keep unchanged.\n";
        std::cout << "InjectOemKey key_id(17:191A,18:0102,19:RPA,20:PUBKEY) "
                     "payload_path:inject oem key\n";
        std::cout << "InjectSWK1K2 swk1_path, swk2_path :inject swk1 swk2\n";
        std::cout << "GetKeyStatus key_id(17:191A,18:0102,19:RPA,20:PUBKEY)\n";
        std::cout << "GetPublicKeyCheckSum\n";
        std::cout << "ResetRPAKey rpa_path :reset RPA key\n";
        std::cout << "VerifyOEMResponse oem_id(1) "
                     "sa_level(191a:0x11;0102:0x12;0506:0x13) sa_hex)\n";
        std::cout << "GetOemData "
                     "key_id(17:191A,18:0102,19:RPA,20:PUBKEY,21:CERT,22:PK)\n";
        std::cout << "AutoTest    rounds(1,2,3...)     :Auto Test";

        return;
    }

    int Parse(int argc, char *argv[]) {
        std::cout << "argc " << argc;

        if (argc < 2) {
            ShowUsage();
            return -1;
        }
        if (std::string(argv[1]).compare("-h") == 0 ||
            std::string(argv[1]).compare("--help") == 0) {
            ShowUsage();
            return -1;
        }

        if (std::string(argv[1]).compare("GetLifecycleState") == 0) {
            m_cmd = SEC_MANAGER_CMD::GetLifecycleState;
        } else if (std::string(argv[1]).compare("GetSignatureKeyType") == 0) {
            m_cmd = SEC_MANAGER_CMD::GetSignatureKeyType;
        } else if (std::string(argv[1]).compare("GetSeed") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetSeed;
            m_seed_len = std::stoi(argv[2], nullptr, 10);
        } else if (std::string(argv[1]).compare("SecAccVerify") == 0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::SecAccVerify;
            m_sec_level = std::stoi(argv[2], nullptr, 10);
            m_cmac_str = (unsigned char *)argv[3];
            m_cmac_len = (int)strlen((char *)m_cmac_str);
        } else if (std::string(argv[1]).compare("GetHash") == 0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetHash;
            m_hash_alg = std::stoi(argv[2], nullptr, 10);
            pkg_path = argv[3];
            m_pkg_path = pkg_path;
        } else if (std::string(argv[1]).compare("signature_verify") == 0) {
            if (argc < 6) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::signature_verify;
            m_rsa_pub_key_id = std::stoi(argv[2], nullptr, 10);
            m_hash_alg = std::stoi(argv[3], nullptr, 10);
            pkg_path = argv[4];
            rsa_path = argv[5];
            m_pkg_path = pkg_path;
            m_rsa_path = rsa_path;
        } else if (strcmp(argv[1], "RsaVerify") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::RsaVerify;
            m_oem_rsa_key_id = 0;
            m_sig_alg = std::stoi(argv[2], nullptr, 10);
            printf("m_oem_rsa_key_id:%d\n", m_oem_rsa_key_id);
            printf("m_sig_alg:%d\n", m_sig_alg);
            if (m_sig_alg == 0) {
                m_hash_str = const_cast<unsigned char *>(digest_sha256_data);
                m_sig_str = const_cast<unsigned char *>(signature_sha256_data);
                m_hash_len = sizeof(digest_sha256_data);    // 32 byte
                m_sig_len = sizeof(signature_sha256_data);  // 384 byte
            } else if (m_sig_alg == 1) {
                m_hash_str = const_cast<unsigned char *>(digest_sha512_data);
                m_sig_str = const_cast<unsigned char *>(signature_sha512_data);
                m_hash_len = sizeof(digest_sha512_data);    // 64 byte
                m_sig_len = sizeof(signature_sha512_data);  // 512 byte
            } else {
                printf("Wrong sigature algorithm:%d\n", m_sig_alg);
                return -1;
            }

            printf("hash length:%d\n", m_hash_len);
            printf("sig  length:%d\n", m_sig_len);
        } else if (std::string(argv[1]).compare("InjectKey") == 0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::InjectKey;
            m_key_id = std::stoi(argv[2], nullptr, 10);
            m_payload_path = argv[3];
        } else if (std::string(argv[1]).compare("GetAllKeyInjectResult") == 0) {
            m_cmd = SEC_MANAGER_CMD::GetAllKeyInjectResult;
        } else if (std::string(argv[1]).compare("GetKeyInjectResult") == 0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetKeyInjectResult;
            m_key_id = std::stoi(argv[2], nullptr, 10);
            m_storage_location = std::stoi(argv[3], nullptr, 10);
        } else if (std::string(argv[1]).compare("SetLifecycle") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::SetLifecycle;
            m_life_cycle_req_path = argv[2];
        } else if (std::string(argv[1]).compare("GetRBChallenge") == 0) {
            if (argc < 2) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetRBChallenge;
        } else if (std::string(argv[1]).compare("VerifyRBResponse") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::VerifyRBResponse;
            m_payload_path = argv[2];
        } else if (std::string(argv[1]).compare("SetSecureFlag") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::SetSecureFlag;
            m_flag = std::stoi(argv[2], nullptr, 10);
        } else if (std::string(argv[1]).compare("GetSecureFlag") == 0) {
            if (argc < 2) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetSecureFlag;
        } else if (std::string(argv[1]).compare("AutoTest") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::AutoTest;
            m_rounds = std::stoi(argv[2], nullptr, 10);
        } else if (std::string(argv[1]).compare("InjectOemKey") == 0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::InjectOemKey;
            m_key_id = std::stoi(argv[2], nullptr, 10);
            m_payload_path = argv[3];
        } else if (std::string(argv[1]).compare("InjectSWK1K2") == 0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::InjectSWK1K2;
            m_swk1_path = argv[2];
            m_swk2_path = argv[3];
        } else if (std::string(argv[1]).compare("GetKeyStatus") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetKeyStatus;
            m_key_id = std::stoi(argv[2], nullptr, 10);
        } else if (std::string(argv[1]).compare("GetPublicKeyCheckSum") == 0) {
            if (argc < 2) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetPublicKeyCheckSum;
        } else if (std::string(argv[1]).compare("ResetRPAKey") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::ResetRPAKey;
            m_payload_path = argv[2];
        } else if (std::string(argv[1]).compare("VerifyOEMResponse") == 0) {
            if (argc < 5) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::ResetRPAKey;
            m_oem_id = std::stoi(argv[2], nullptr, 10);
            m_sa_level = std::stoi(argv[3], nullptr, 10);
            m_sa_hex = std::string(argv[4]);
        } else if (std::string(argv[1]).compare("GetOemData") == 0) {
            if (argc < 3) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetOemData;
            m_key_id = std::stoi(argv[2], nullptr, 10);
        } else if (std::string(argv[1]).compare("GetTC377Lifecycle") == 0) {
            if (argc < 2) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetTC377Lifecycle;
        } else if (std::string(argv[1]).compare("SetJtagPflashPassword") == 0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::SetJtagPflashPassword;
            m_jtag_hex = std::string(argv[2]);
            m_pflash_hex = std::string(argv[3]);
        } else if (std::string(argv[1]).compare("EraseJtagPflashPassword") ==
                   0) {
            if (argc < 4) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::EraseJtagPflashPassword;
            m_jtag_hex = std::string(argv[2]);
            m_pflash_hex = std::string(argv[3]);
        } else if (std::string(argv[1]).compare(
                       "GetJtagPflashProtectionStatus") == 0) {
            if (argc < 2) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetJtagPflashProtectionStatus;
        } else if (std::string(argv[1]).compare("GetHSMStatus") == 0) {
            if (argc < 2) {
                ShowUsage();
                return -1;
            }
            m_cmd = SEC_MANAGER_CMD::GetHSMStatus;
        } else {
            printf("Wrong argument\n");
            return -1;
        }
        return 0;
    }
};

#endif  // SECURITY_CCMDPARSER_HPP
