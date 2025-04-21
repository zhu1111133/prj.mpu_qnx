/************************************************************************
 * FILE         : get_signature_key_type_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of get ota signature key type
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

#ifndef GET_SIGNATURE_KEY_TYPE_HANDLE
#define GET_SIGNATURE_KEY_TYPE_HANDLE

#include "SecMLog.h"
#include "impl_type_signaturekeytype.h"
#include "securestorage_handle.hpp"
#include "persist_handle.hpp"
#include "life_cycle_handle.hpp"
#include "hb_st_key_manager.h"

#include <cstdint>
#include <functional>
#include <sstream>
#include <iomanip>
#include <cstring>

#define BOSCH_SECURE_FLASH_PUBLIC_KEY_KEY_ID 0x04
#define OEM_SECURE_FLASH_PUBLIC_KEY_KEY_ID 0x05

namespace SecManager {
class SigKeyTypeHandle {

 public:
    SigKeyTypeHandle(/* args */);
    ~SigKeyTypeHandle() = default;
    /**
     * @brief Interface of get ota signature key type.
     * @return SignatureKeyType.
     */
    SignatureKeyType GetSigKeyType(void);
};
}  // namespace SecManager
#endif  // GET_SIGNATURE_KEY_TYPE_HANDLE
