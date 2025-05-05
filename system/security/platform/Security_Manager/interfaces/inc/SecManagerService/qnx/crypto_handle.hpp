/************************************************************************
 * FILE         : crypto_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of crypto operation
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2024 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef SECURITY_MANAGER_SECMANGERSERVICE_CRYPTO_HANDLE
#define SECURITY_MANAGER_SECMANGERSERVICE_CRYPTO_HANDLE

#include "SecMLog.h"
extern "C" {
#include <hb_st_key_manager.h>
#include <hsm_crypto_interface.h>
}
namespace SecManager {
/**
 * @brief: rsa verify
 * @param in kms_key_id:key id in hsm
 * @param in data: hash value need to be verified
 * @param in data_len:hash len
 * @param in sig: signature of the data
 * @param in sig_len: signature length
 * @return
 *     - 0: success(0);
 *     - -1: hb_akcipher_init failure
 *     - -2: hb_akcipher_verify failure
 */
int64_t hsm_crypto_pkey_rsa_pss_verify(key_serial_t kms_key_id,
                                       const uint8_t *data, size_t data_len,
                                       const uint8_t *sig, size_t sig_len);
/**
 * @brief: geberate cmac for the message using the keyid
 * @param in keyid:key id in hsm
 * @param in message:message need to be signed
 * @param in message_len:message len
 * @param out mac: cmac of the message
 * @param out mac_len: cmac length
 * @return
 *     - 0: success(0);
 *     - -1: hb_md_init failure
 *     - -2: hb_md_update failure
 *     - -3: hb_md_final failure
 */
int64_t GenerateCMAC(key_serial_t kms_key_id, const unsigned char *message,
                     size_t message_len, unsigned char *mac, size_t *mac_len);
}  // namespace SecManager
#endif  // SECURITY_MANAGER_SECMANGERSERVICE_CRYPTO_HANDLE
