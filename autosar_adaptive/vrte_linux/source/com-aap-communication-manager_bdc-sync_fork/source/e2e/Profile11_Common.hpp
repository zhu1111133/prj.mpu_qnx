#ifndef PROFILE_11_COMMON_HPP
#define PROFILE_11_COMMON_HPP

#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace profile11
{
static constexpr ::com::e2e::DataIdMode DATAID_NIBBLE{::com::e2e::DataIdMode::LOWER_12_BIT};
static constexpr ::com::e2e::DataIdMode DATAID_BOTH{::com::e2e::DataIdMode::ALL_16_BIT};

/**
 * @brief Function to check the configuration for Profile 11
 * @param profileConfig Configuration to be verified
 * @return True if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_11& profileConfig);

class ProfileCommon
{
public:
    // length of E2E header
    static constexpr uint16_t HEADER_LENGTH{2U}; // 2 [byte]
    static constexpr uint8_t COUNTER_OFFSET{1U};
    static constexpr uint8_t DATAID_NIBBLE_OFFSET{1U};

    uint8_t calculateCrc(const uint8_t* buffer);

protected:
    ProfileCommon(const ProfileConfig_11& profileConfig, const uint8_t counterValue);

    ProfileCommon(const ProfileCommon&) = delete;
    ProfileCommon& operator=(const ProfileCommon&) = delete;

    ProfileCommon(const ProfileCommon&&) = delete;
    ProfileCommon& operator=(const ProfileCommon&&) = delete;

    ProfileConfig_11 mConfig;
    uint8_t mCounter;
};

} // namespace profile11
} // namespace e2e
} // namespace com

#endif
