//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      ApplicationInfo.hpp
/// @brief     class to hold Type of application
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef UTILS_APPLICATIONINFO_HPP_INCLUDED
#define UTILS_APPLICATIONINFO_HPP_INCLUDED

namespace exm
{
namespace utils
{

/// @brief Class to hold application type information
class ApplicationInfo
{
public:
    enum class Role : uint8_t
    {
        NoRole = 0x00U, ///< No role is set for Application
        SM = 0x01U,     ///< Application role as state manager
        PHM = 0x02U,    ///< Application role as platform health manager
    };

    uint32_t start_timeout{};  ///< @brief Start timeout in ms
    uint32_t stop_timeout{};   ///< @brief Stop timeout in ms
    bool isOneShot{};          ///< @brief Set if the application is one shot (will terminate by itself).
    bool isReporting{};        ///< @brief Set if the application is reporting its state to the execution manager.
    uint32_t executionError{}; ///< process execution error
    uint32_t numberOfRestartAttempts{};
    enum Role role
    {
    }; ///< @brief Set role identifier

    ApplicationInfo()
            : start_timeout(0U),
              stop_timeout(0U),
              isOneShot(false),
              isReporting(true),
              executionError(1U),
              role(ApplicationInfo::Role::NoRole)
    {
    }
};

} /* namespace utils */
} /* namespace exm */
#endif
