//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef PROFILE_04M_COMMON_HPP
#define PROFILE_04M_COMMON_HPP

#include "e2e/E2EFactory.hpp"

#include <mutex>

namespace com
{
namespace e2e
{
namespace profile04m
{
/**
 * @brief Function to check the configuration for Profile 4m
 * @param profileConfig Configuration to be verified
 * @return True if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_04m& profileConfig);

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
    static constexpr uint32_t HEADER_LENGTH{16U};

    static constexpr uint32_t SOURCE_ID_MAX{0x0FFFFFFFU}; // SourceId is 28bits
    static constexpr uint32_t COUNTER_MAX{0x0000FFFFU};   // E2E Counter is 16bits

    static constexpr uint32_t LENGTH_POS_IN_DATA{0U};
    static constexpr uint32_t COUNTER_POS_IN_DATA{2U};
    static constexpr uint32_t DATAID_POS_IN_DATA{4U};
    static constexpr uint32_t CRC_POS_IN_DATA{8U};
    static constexpr uint32_t SOURCEID_POS_IN_DATA{12U};

    static constexpr uint32_t MESSAGE_TYPE_SHIFT{6U};
    static constexpr uint32_t MESSAGE_RESULT_SHIFT{4U};
    static constexpr uint32_t SOURCE_ID_MASK{0x0FFFFFFFU}; // SourceId is 28bits
    static constexpr uint32_t MESSAGE_TYPE_MASK{0x03U};    // MessageType is 2bits
    static constexpr uint32_t MESSAGE_RESULT_MASK{0x03U};  // MessageResult is 2bits

    /**
     * @brief Function to calculate the CRC for Profile 4m
     * @param offset Index where the E2E header should start
     * @param buffer Input for CRC calculation
     * @param lenght Size of input
     * @return CRC value for the input buffer
     */
    uint32_t calculateCrc(const uint8_t* buffer, const uint32_t length) const;

    virtual ~ProfileCommon() = default;

protected:
    ProfileCommon(const ProfileConfig_04m& profileConfig, const uint16_t counterValue);

    ProfileCommon(const ProfileCommon&) = delete;
    ProfileCommon& operator=(const ProfileCommon&) = delete;

    ProfileCommon(const ProfileCommon&&) = delete;
    ProfileCommon& operator=(const ProfileCommon&&) = delete;

    ProfileConfig_04m mConfig;
    uint16_t mCounter;
    std::mutex mCounterMutex{};
};

} // namespace profile04m
} // namespace e2e
} // namespace com

#endif
