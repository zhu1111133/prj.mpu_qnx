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
    uint16_t calculateCrc(const uint8_t* buffer, const uint16_t length);

protected:
    ProfileCommon(const ProfileConfig_05& profileConfig, const uint8_t counterValue);

    ProfileCommon(const ProfileCommon&) = delete;
    ProfileCommon& operator=(const ProfileCommon&) = delete;

    ProfileCommon(const ProfileCommon&&) = delete;
    ProfileCommon& operator=(const ProfileCommon&&) = delete;

    ProfileConfig_05 mConfig;
    uint8_t mCounter;
};

} // namespace profile05
} // namespace e2e
} // namespace com

#endif
