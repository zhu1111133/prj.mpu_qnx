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
#include "securestorage_handle.hpp"
#include "crypto_handle.hpp"

#include <cstdint>
#include <functional>
#include <sstream>
#include <iomanip>
#include <cstring>

#define BOSCH_SECURE_FLASH_PUBLIC_KEY_KEY_ID 0x04
#define OEM_SECURE_FLASH_PUBLIC_KEY_KEY_ID 0x05
namespace SecManager {
class RsaSignatureVerifyHandle {
 private:
    int64_t import_public_key(uint8_t key_id);

 public:
    RsaSignatureVerifyHandle(/* args */);
    ~RsaSignatureVerifyHandle() = default;
    crypresult RsaVerify(const rsa_public_key_list key_id,
                         const rsaalrorithm sig_alg,
                         const vector_uint8_t &hash_str,
                         const vector_uint8_t &sig_str);
};
}  // namespace SecManager
#endif  // RSA_SIGNATURE_VERIFY_HANDLE
