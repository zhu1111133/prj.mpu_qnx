/************************************************************************
 * FILE         : tc377_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of TC377 Operator
 * AUTHOR       : Hu Zhang <hu.zhang5@cn.bosch.com>
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#pragma once

#include "SecMLog.h"
#include "sec_einc_client.hpp"

#include <vector>

namespace SecManager {

#define JTAG_PWD_LENGTH 32
#define PFLASH_PWD_LENGTH 32
#define GENERAL_OP_SUCCESS 0x00
#define GENERAL_OP_ERR 0xFF
#define SET_PWD_OP 0x01
#define ERASE_PWD_OP 0x00

class TC377Handle {
 private:
    /* data */
 public:
    TC377Handle(/* args */);
    ~TC377Handle() = default;

    /**
     * @brief Set Jtag and Pflash Passwrord
     * @param[in] jtag_pwd: jtag password
     * @param[in] pflash_pwd: pflash password
     * @return 0 for success; other for failure.
     */
    uint8_t SetJtagPflashPassword(const std::vector<uint8_t> &jtag_pwd,
                                  const std::vector<uint8_t> &pflash_pwd);

    /**
     * @brief Internal Interface of Set/Reset Jtag and Pflash Passwrord
     * @param[in] jtag_pwd: jtag password
     * @param[in] pflash_pwd: pflash password
     * @param[in] op_code: SET_PWD_OP/ERASE_PWD_OP
     * @return 0 for success; other for failure.
     */
    uint8_t SetJtagPflashPasswordInternal(
        const std::vector<uint8_t> &jtag_pwd,
        const std::vector<uint8_t> &pflash_pwd, uint8_t op_code);

    /**
     * @brief ReSet Jtag and Pflash Passwrord
     * @param[in] jtag_pwd: jtag password
     * @param[in] pflash_pwd: pflash password
     * @return 0 for success; other for failure.
     */
    uint8_t EraseJtagPflashPassword(const std::vector<uint8_t> &jtag_pwd,
                                    const std::vector<uint8_t> &pflash_pwd);

    /**
     * @brief Get Jtag and Pflash Protection Status.
     * @return Protection Status.
     */
    uint8_t GetJtagPflashProtectionStatus();

    /**
     * @brief Check HSM status.
     * @return HSM Status.
     */
    uint8_t CheckHSMStatus();
};

}  // namespace SecManager
