/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_TESTING_MOCK_IMPL_TYPE_OVERRIDESTATUS_H
#define ARA_COM_TESTING_MOCK_IMPL_TYPE_OVERRIDESTATUS_H

#include <cstdint>

namespace ara
{
namespace com
{
namespace secoc
{
namespace testing
{
enum class Mock_OverrideStatus : uint8_t
{
    kSecOcOverrideDropUntilNotice = 0x00U,
    kSecOcOverrideDropUntilLimit  = 0x01U,
    kSecOcOverrideCancel          = 0x02U,
    kSecOcOverridePassUntilNotice = 0x40U,
    kSecOcOverrideSkipUntilLimit  = 0x41U,
    kSecOcOverridePassUntilLimit  = 0x42U,
    kSecOcOverrideSkipUntilNotice = 0x43U
};

}
} // namespace secoc
} // namespace com
} // namespace ara

#endif
