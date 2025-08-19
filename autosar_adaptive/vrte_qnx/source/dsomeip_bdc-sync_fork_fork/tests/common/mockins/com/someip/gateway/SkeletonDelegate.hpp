/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_SKELETONDELEGATE_HPP
#define COM_SOMEIP_SKELETONDELEGATE_HPP

#include "mockins/ara/com/secoc/impl_type_overridestatus.h"

#include "gmock/gmock.h"

namespace com
{
namespace someip
{
inline namespace mockins
{
class SkeletonDelegate
{
public:
    template<typename... TArgs>
    void createDelegates(TArgs&&...)
    {
    }

    void startOffer()
    {
    }

    void stopOffer()
    {
    }

    MOCK_METHOD3(overrideByDataId, void(uint16_t, OverrideStatus, uint8_t));
    MOCK_METHOD3(overrideByFreshnessId, void(uint16_t, OverrideStatus, uint8_t));
};

} // namespace mockins
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
