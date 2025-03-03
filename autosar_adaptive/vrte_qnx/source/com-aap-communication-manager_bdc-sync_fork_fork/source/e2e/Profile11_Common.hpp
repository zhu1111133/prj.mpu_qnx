//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef PROFILE_11_COMMON_HPP
#define PROFILE_11_COMMON_HPP

#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace profile11
{
static constexpr ::com::e2e::DataIdMode DATAID_NIBBLE{::com::e2e::DataIdMode::Lower12Bit};
static constexpr ::com::e2e::DataIdMode DATAID_BOTH{::com::e2e::DataIdMode::All16Bit};

/**
 * @brief Function to check the configuration for Profile 11
 * @param profileConfig Configuration to be verified
 * @return True if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_11& profileConfig);

/**
 * @brief Function to create E2EProtector instance
 * @param cde Configuration data for the E2E-protector
 * @return std::unique_ptr<IE2EProtector> Returns a unique_ptr that has a pointer to the resource on instance success,
 * or empty unique_ptr on failure
 */
// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EProtector> createE2EProtector(const ProfileConfig& cde);

/**
 * @brief Function to create E2EChecker instance
 * @param cde Configuration data for the E2E-checker
 * @return std::unique_ptr<IE2EChecker> Returns a unique_ptr that has a pointer to the resource on instance success, or
 * empty unique_ptr on failure
 */
// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EChecker> createE2EChecker(const ProfileConfig& cde);

class ProfileCommon
{
public:
    // length of E2E header
    static constexpr uint16_t HEADER_LENGTH{2U}; // 2 [byte]
    static constexpr uint8_t COUNTER_OFFSET{1U};
    static constexpr uint8_t DATAID_NIBBLE_OFFSET{1U};

    uint8_t calculateCrc(const uint8_t* buffer) const;

protected:
    ProfileCommon(const ProfileConfig_11& profileConfig, const uint8_t counterValue);

    /** @brief Copy constructor not allowed. */
    ProfileCommon(const ProfileCommon&) = delete;

    /** @brief Move constructor not allowed. */
    ProfileCommon(ProfileCommon&&) = delete;

    /** @brief Explicit destructor to comply to rule of five. */
    ~ProfileCommon() = default;

    /** @brief Copy assignment operator not allowed. */
    ProfileCommon& operator=(const ProfileCommon&) = delete;

    /** @brief Move assignment operator not allowed. */
    ProfileCommon& operator=(ProfileCommon&&) = delete;

    ProfileConfig_11 mConfig;
    uint8_t mCounter;
};

} // namespace profile11
} // namespace e2e
} // namespace com

#endif
