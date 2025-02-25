/************************************************************************
 * FILE         : rsa_signature_verify_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of rsa signature verify fucntion
 * AUTHOR       : Jinjuan.LIU@cn.bosch.com
 *
 * COPYRIGHT    : (c)2024 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef RSA_SIGNATURE_VERIFY_HANDLE
#define RSA_SIGNATURE_VERIFY_HANDLE

#include "SecMLog.h"
#include "life_cycle_handle.hpp"
#include "persist_handle.hpp"
#include "impl_type_crypresult.h"
#include "impl_type_rsa_public_key_list.h"
#include "impl_type_rsaverifyrequest.h"
#include "impl_type_rsaalrorithm.h"
#include "impl_type_vector_uint8_t.h"
/* Include ara-libs */
#include "ara/log/logger.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include <cstdint>
#include <functional>
#include <sstream>
#include <iomanip>
#include <cstring>
extern "C" {
#include <openssl/conf.h>
#include <openssl/engine.h>
#include <openssl/ssl.h>
#include <openssl/pem.h>
#include <openssl/x509.h>
#include <openssl/err.h>
#include <hb_st_key_manager.h>
#include <hsm_engine.h>
}

#define SEARCH_PREFIX "RB_SEC_SEARCH_"
#define STORAGE_PREFIX "/storage/secure/RB_SEC_STORAGE_"
#define BOSCH_SECURE_FLASH_PUBLIC_KEY_KEY_ID 0x04
#define OEM_SECURE_FLASH_PUBLIC_KEY_KEY_ID 0x05
namespace SecManager {
class RsaSignatureVerifyHandle {
 private:
    int load_hsm_engine(ENGINE **e);
    void free_hsm_engine(ENGINE *e);
    int64_t import_public_key(uint8_t key_id);
    int64_t LoadKeyIntoKMS(uint8_t key_id);
    int rsa_pkey_verify(ENGINE *e, const EVP_MD *md, key_serial_t keyid,
                        const unsigned char *digest, size_t digest_len,
                        const unsigned char *signature, size_t signature_len,
                        int pad_mode);

 public:
    RsaSignatureVerifyHandle(/* args */);
    ~RsaSignatureVerifyHandle() = default;
    crypresult RsaVerify(const rsa_public_key_list key_id,
                         const rsaalrorithm sig_alg,
                         const vector_uint8_t &hash_str,
                         const vector_uint8_t &sig_str);
};
} // namespace SecManager
#endif //__RSA_SIGNATURE_VERIFY_HANDLE__