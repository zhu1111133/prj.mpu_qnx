/************************************************************************
 * FILE         : persist_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Interface of persist data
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

#ifndef SECURITY_MANAGER_SECMANGERSERVICE_PERSIST_HANDLE
#define SECURITY_MANAGER_SECMANGERSERVICE_PERSIST_HANDLE

#include <string>

#include "ara/log/logger.h"
#include "ara/core/future.h"
#include "ara/per/key_value_storage.h"

#include "SecMLog.h"

namespace SecManager {

class PersistHandle {
 private:
 public:
    PersistHandle();
    ~PersistHandle() = default;

    /**
     * @brief Write data into DB.
     * @param[in] key key index.
     * @param[in] value value.
     * @return true for success, false for failure.
     */
    bool WriteToDB(const std::string &key, uint8_t &value);

    /**
     * @brief Write data into DB.
     * @param[in] key key index.
     * @param[in] value value.
     * @return true for success, false for failure.
     */
    bool ReadFromDB(const std::string &key, uint8_t &value) const;

    /**
     * @brief Set secure flag.
     * @param[in] flag .
     * @return true for success, false for failure.
     */
    bool SetSecureFlag(uint8_t flag);

    /**
     * @brief Get secure flag.
     * @return true for success, false for failure.
     */
    bool GetSecureFlag(uint8_t &flag);
};

} // namespace SecManager

#endif