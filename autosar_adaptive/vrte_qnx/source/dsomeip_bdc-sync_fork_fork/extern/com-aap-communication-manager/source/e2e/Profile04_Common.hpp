#ifndef PROFILE_04_COMMON_HPP
#define PROFILE_04_COMMON_HPP

#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace profile04
{
/**
 * @brief Function to check the configuration for Profile 4
 * @param profileConfig Configuration to be verified
 * @return True if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_04& profileConfig);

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
    static constexpr uint32_t HEADER_LENGTH{12U};

    static constexpr uint32_t LENGTH_POS_IN_DATA{0U};
    static constexpr uint32_t COUNTER_POS_IN_DATA{2U};
    static constexpr uint32_t DATAID_POS_IN_DATA{4U};
    static constexpr uint32_t CRC_POS_IN_DATA{8U};

    /**
     * @brief Function to calculate the CRC for Profile 4
     * @param offset Index where the E2E header should start
     * @param buffer Input for CRC calculation
     * @param lenght Size of input
     * @return CRC value for the input buffer
     */
    uint32_t calculateCrc(const uint8_t* buffer, const uint32_t length) const;

    virtual ~ProfileCommon() = default;

protected:
    ProfileCommon(const ProfileConfig_04& profileConfig, const uint16_t counterValue);

    ProfileCommon(const ProfileCommon&) = delete;
    ProfileCommon& operator=(const ProfileCommon&) = delete;

    ProfileCommon(const ProfileCommon&&) = delete;
    ProfileCommon& operator=(const ProfileCommon&&) = delete;

    ProfileConfig_04 mConfig;
    uint16_t mCounter;
};

} // namespace profile04
} // namespace e2e
} // namespace com

#endif
