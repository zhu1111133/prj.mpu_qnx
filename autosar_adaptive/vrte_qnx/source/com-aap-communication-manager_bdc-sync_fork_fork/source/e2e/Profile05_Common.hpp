#ifndef PROFILE_05_COMMON_HPP
#define PROFILE_05_COMMON_HPP

#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace profile05
{
/**
 * @brief Function to check the configuration for Profile 5
 * @param profileConfig Configuration to be verified
 * @return True if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_05& profileConfig);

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
    static constexpr uint16_t HEADER_LENGTH{3U};

    static constexpr uint16_t CRC_POS{0U};
    static constexpr uint16_t COUNTER_POS{2U};

    /**
     * @brief Function to calculate the CRC for Profile 5
     * @param offset Index where the E2E header should start
     * @param buffer Input for CRC calculation
     * @param lenght Size of input
     * @return CRC value for the input buffer
     */
    uint16_t calculateCrc(const uint8_t* buffer, const uint16_t length) const;

protected:
    ProfileCommon(const ProfileConfig_05& profileConfig, const uint8_t counterValue);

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

    ProfileConfig_05 mConfig;
    uint8_t mCounter;
};

} // namespace profile05
} // namespace e2e
} // namespace com

#endif
