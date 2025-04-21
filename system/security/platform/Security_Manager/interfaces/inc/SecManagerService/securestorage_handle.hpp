/************************************************************************
 * FILE         : secure_access_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of secure access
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

#ifndef SECURITY_MANAGER_SECMANGERSERVICE_SECURE_STORAGE_HANDLE
#define SECURITY_MANAGER_SECMANGERSERVICE_SECURE_STORAGE_HANDLE

#include "SecMLog.h"
#include <map>

extern "C" {
#include <hb_st_key_manager.h>
}

#define SEARCH_PREFIX "RB_SEC_SEARCH_"
#define STORAGE_PREFIX "/storage/secure/RB_SEC_STORAGE_"

namespace SecManager {

int64_t GetInjectionStatusFromRPMB(uint8_t key_id);
int64_t LoadKeyIntoKMS(uint8_t key_id);
int64_t KeyInjectionIntoRPMB(uint8_t key_id, unsigned char *key_data,
                             uint16_t key_len, uint32_t key_type,
                             uint32_t key_size);

} // namespace SecManager
#endif // SECURITY_MANAGER_SECMANGERSERVICE_SECURE_STORAGE_HANDLE
