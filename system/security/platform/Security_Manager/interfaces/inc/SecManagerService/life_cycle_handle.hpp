/************************************************************************
 * FILE         : life_cycle_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of get life cycle of ECU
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

#ifndef SECURITY_MANAGER_SECMANGERSERVICE_LIFE_CYCLE_HANDLE
#define SECURITY_MANAGER_SECMANGERSERVICE_LIFE_CYCLE_HANDLE

#include "SecMLog.h"
#include "impl_type_lifecyclestate.h"
#include "sec_einc_client.hpp"

#ifndef HOST_UT
#ifdef __cplusplus
extern "C" {
#endif
#endif

#include "hb_lifecycle.h"
#include "hb_autosense.h"
#include "hb_efuse.h"

#ifndef HOST_UT
#ifdef __cplusplus
}
#endif
#endif

#include <cstdint>
#include <functional>
#include <sstream>
#include <iomanip>
#include <vector>

constexpr uint32_t BANK_OF_RETURN_INDEX = 81;
constexpr uint32_t MASK_OF_RETURN_BANK = 0x0001;
constexpr uint32_t LIFE_CYCLE_SIZE = 1;
#ifdef AUTH_FOR_IFD
constexpr uint32_t NONCE_SIZE = 32;
constexpr uint32_t IV_SIZE = 12;
constexpr uint32_t GAMC_SIZE = 16;
#else
constexpr uint32_t NONCE_SIZE = 0;
constexpr uint32_t IV_SIZE = 0;
constexpr uint32_t GAMC_SIZE = 0;
#endif

namespace SecManager {
class LifeCycleHandle {
 private:
    /**
     * @brief Internal interface, get return flag from efuse.
     * @return true for return flag enable, false for return flag disable.
     */
    bool CheckReturnFlag(void);

 public:
    LifeCycleHandle(/* args */);
    ~LifeCycleHandle() = default;

    /**
     * @brief Get life cycle, get data from mcu first, if that fails, get data
     * from raw interface.
     * @return Mapped life cycle
     */
    LifecycleState GetLifeCycle(void);

    /**
     * @brief Set life cycle,
     * @param[in] life_cycle_req Life cycle request, :
     * format: 1byte lifecycle, 32byte nonce, 12byte iv, 16byte gmac.
     * @return true for success, false for failure.
     */
    bool SetLifeCycle(std::vector<uint8_t> life_cycle_req);

#ifdef SUPPORT_TC377
    /**
     * @brief Set life cycle,
     * @param[in] life_cycle_req Life cycle request, :
     * format: 1byte lifecycle, 32byte nonce, 12byte iv, 16byte gmac.
     * @return true for success, false for failure.
     */
    bool SetTC377LifeCycle(std::vector<uint8_t> life_cycle_req);

    /**
     * @brief Get life cycle, get data from mcu first, if that fails, get data
     * from raw interface.
     * @return Mapped life cycle
     */
    LifecycleState GetTC377LifeCycle();
#endif
};
}  // namespace SecManager
#endif  // __SECURITY_MANAGER_SECMANGERSERVICE_LIFE_CYCLE_HANDLE__
