#include "e2e/E2EFactory.hpp"
#include "Crc.hpp"

namespace com
{
namespace e2e
{

// inline namespace used to put the variables into a testing namespace but make it available for all tests
inline namespace testing
{
static StateMachineConfig smConfigValid{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
static StateMachineConfig smConfigInvalid{0, 9, 8, false, 4, 4, 4, 3, 3, 3};
} // namespace testing

namespace profile04 
{
namespace testing
{
    static constexpr uint32_t DATA_ID{0x12345678};
    static constexpr uint32_t HEADER_BIT_LEN{96U};
    static constexpr uint32_t DATALEN_BIT_MAX{32768U};
    static constexpr uint32_t ACCEPTED_DATA_LOST{2U};
    static constexpr uint16_t OFFSET{0U};

    static ProfileConfig_04 cfgValid {
        DATA_ID, HEADER_BIT_LEN, DATALEN_BIT_MAX, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };   
} // namespace testing
} // namespace profile04

namespace profile04m
{
namespace testing
{
    static constexpr uint32_t DATA_ID{0x12345678};
    static constexpr uint32_t DATALEN_BIT_MIN{128U};
    static constexpr uint32_t DATALEN_BIT_MAX{32768U};
    static constexpr uint32_t SOURCE_ID{0x09876543};
    static constexpr uint32_t ACCEPTED_DATA_LOST{1U};
    static constexpr uint16_t OFFSET{0U};

    static ProfileConfig_04m cfgValid {
        DATA_ID, DATALEN_BIT_MIN, DATALEN_BIT_MAX, SOURCE_ID, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };        
    static ProfileConfig_04m cfgValidServer {
        DATA_ID, DATALEN_BIT_MIN, DATALEN_BIT_MAX, 0, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };        
} // namespace testing
} // namespace profile04m

namespace profile05 
{
namespace testing
{
    static constexpr uint16_t DATA_ID{0x1234};
    static constexpr uint16_t HEADER_BIT_LEN{24U};
    static constexpr uint16_t DATALEN_BIT_MAX{32768U};
    static constexpr uint16_t DATALEN_BIT{64U};
    static constexpr uint8_t  ACCEPTED_DATA_LOST{2U};
    static constexpr uint16_t OFFSET{0U};

    static ProfileConfig_05 cfgValid {
        DATA_ID, DATALEN_BIT, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };   
} // namespace testing
} // namespace profile05

namespace profile06
{
namespace testing
{
    static constexpr uint16_t DATA_ID{0x1234};
    static constexpr uint16_t HEADER_BIT_LEN{40U};
    static constexpr uint16_t DATALEN_BIT_MAX{32768U};
    static constexpr uint16_t ACCEPTED_DATA_LOST{2U};
    static constexpr uint16_t OFFSET{0U};

    static ProfileConfig_06 cfgValid{
        DATA_ID, HEADER_BIT_LEN, DATALEN_BIT_MAX, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };   
} // namespace testing
} // namespace profile06

namespace profile07
{
namespace testing
{
    static constexpr uint32_t DATA_ID{0x1A1B1C1D};
    static constexpr uint32_t HEADER_BIT_LEN{160U};
    static constexpr uint32_t DATALEN_BIT_MAX{0x2000000U};
    static constexpr uint32_t ACCEPTED_DATA_LOST{2U};
    static constexpr uint32_t OFFSET{0U};

    static ProfileConfig_07 cfgValid {
        DATA_ID, HEADER_BIT_LEN, DATALEN_BIT_MAX, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };   
} // namespace testing
} // namespace profile07

namespace profile11 
{
namespace testing
{
    static constexpr uint16_t DATA_ID{0x123};
    static constexpr uint16_t HEADER_BIT_LEN{16U};
    static constexpr uint16_t DATALEN_BIT_MAX{32768U};
    static constexpr uint16_t DATALEN{0x40U};
    static constexpr uint8_t  COUNTER_MAX{0x0EU};
    static constexpr uint8_t  ACCEPTED_DATA_LOST{2U};
    static constexpr uint16_t OFFSET{0U};

    static constexpr DataIdMode DATAID_NIBBLE{DataIdMode::LOWER_12_BIT};
    static constexpr DataIdMode DATAID_BOTH{DataIdMode::ALL_16_BIT};

    static ProfileConfig_11 cfgValid {
        DATA_ID, DATAID_BOTH, DATALEN, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };   
    static ProfileConfig_11 cfgValidNibble {
        DATA_ID, DATAID_NIBBLE, DATALEN, ACCEPTED_DATA_LOST, OFFSET, smConfigValid
    };   
} // namespace testing
} // namespace profile11

namespace profile_disabled 
{
namespace testing
{
    static ProfileConfig_Disabled profileDisabledConfig;
} // namespace testing
} // namespace profile_disabled

} // namespace e2e
} // namespace com
