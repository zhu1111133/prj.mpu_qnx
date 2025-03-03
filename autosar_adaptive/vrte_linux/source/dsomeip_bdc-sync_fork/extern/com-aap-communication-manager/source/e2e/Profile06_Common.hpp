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

static constexpr uint16_t CRC_POS{0U};
static constexpr uint16_t LENGTH_POS{2U};
static constexpr uint16_t COUNTER_POS{4U};

/**
 * @brief Function to validate the configuration
 * @param profileConfig Configuration to be verified
 * @return true if the configuration is OK
 */
bool isConfigValid(const ProfileConfig_06& profileConfig);

class ProfileCommon
{
public:
    virtual ~ProfileCommon();

    /**
     * @brief Function to calculate the CRC
     * @param buf Input for CRC calculation
     * @param len Size of input
     * @return CRC value for the input buffer
     */
    uint16_t calculateCrc(const uint8_t* buf, std::size_t len);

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
