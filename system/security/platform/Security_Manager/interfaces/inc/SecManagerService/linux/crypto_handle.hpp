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

/* Include ara-libs */
#include "ara/log/logger.h"

#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/conf.h>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <openssl/engine.h>
#include <openssl/ssl.h>
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>
#include <hb_st_key_manager.h>
#include <hsm_engine.h>

namespace SecManager {

int DynamicLoadHSMEngine(ENGINE **e);

void DynamicFreeHSMEngine(ENGINE *e);

int GenerateCMAC(ENGINE *e, key_serial_t keyid, const unsigned char *message,
                 size_t message_len, unsigned char *mac, size_t *mac_len);
}  // namespace SecManager
#endif  // __SECURITY_MANAGER_SECMANGERSERVICE_CRYPTO_HANDLE__
