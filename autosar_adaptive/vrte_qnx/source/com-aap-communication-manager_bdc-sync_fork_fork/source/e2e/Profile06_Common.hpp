#ifndef PROFILE06_COMMON_HPP
#define PROFILE06_COMMON_HPP

#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace profile06
{
static constexpr uint16_t HEADER_LENGTH{5U};

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a file-static variable, should be kept here for better readability and maintenance.
static constexpr uint16_t CRC_POS{0U};
// clang-format on
static constexpr uint16_t LENGTH_POS{2U};
static constexpr uint16_t COUNTER_POS{4U};

/**
 * @brief Function to validate the configuration
 * @param profileConfig Configuration to be verified
 * @return true if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_06& profileConfig);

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
    virtual ~ProfileCommon() = default;

    /**
     * @brief Function to calculate the CRC
     * @param buf Input for CRC calculation
     * @param len Size of input
     * @return CRC value for the input buffer
     */
    uint16_t calculateCrc(const uint8_t* buffer, std::size_t length) const;

protected:
    ProfileCommon(const ProfileConfig_06& profileConfig, uint8_t counter);

    ProfileCommon(const ProfileCommon&) = delete;
    ProfileCommon& operator=(const ProfileCommon&) = delete;
    ProfileCommon(const ProfileCommon&&)           = delete;
    ProfileCommon& operator=(const ProfileCommon&&) = delete;

    ProfileConfig_06 mConfig;
    uint8_t mCounter;
};

} // namespace profile06
} // namespace e2e
} // namespace com

#endif
