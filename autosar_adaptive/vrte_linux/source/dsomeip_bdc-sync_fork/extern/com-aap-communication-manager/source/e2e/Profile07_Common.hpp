#ifndef PROFILE_07_COMMON_HPP
#define PROFILE_07_COMMON_HPP

#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace profile07
{
/**
 * @brief Function to check the configuration for Profile 7
 * @param profileConfig Configuration to be verified
 * @return True if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_07& profileConfig);

class ProfileCommon
{
public:
    // length of E2E header
    static constexpr uint32_t HEADER_LENGTH{20U};

    static constexpr uint32_t LENGTH_POS_IN_DATA{8U};
    static constexpr uint32_t COUNTER_POS_IN_DATA{12U};
    static constexpr uint32_t DATAID_POS_IN_DATA{16U};

    /**
     * @brief Function to calculate the CRC for Profile 7
     * @param offset Index where the E2E header should start
     * @param buffer Input for CRC calculation
     * @param lenght Size of input
     * @return CRC value for the input buffer
     */
    uint64_t calculateCrc(const uint8_t* buffer, const uint32_t length);

    virtual ~ProfileCommon();

protected:
    ProfileCommon(const ProfileConfig_07& profileConfig, const uint32_t counterValue);

    ProfileCommon(const ProfileCommon&) = delete;
    ProfileCommon& operator=(const ProfileCommon&) = delete;

    ProfileCommon(const ProfileCommon&&) = delete;
    ProfileCommon& operator=(const ProfileCommon&&) = delete;

    ProfileConfig_07 mConfig;
    uint32_t mCounter;
};

} // namespace profile07
} // namespace e2e
} // namespace com

#endif
