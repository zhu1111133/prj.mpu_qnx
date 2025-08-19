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
    SkeletonDelegate()
    {
        EXPECT_CALL(*this, startOffer).Times(::testing::AnyNumber());
        EXPECT_CALL(*this, stopOffer).Times(::testing::AnyNumber());
    }
    MOCK_METHOD3(overrideByDataId, void(uint16_t, ara::com::secoc::OverrideStatus, uint8_t));
    MOCK_METHOD3(overrideByFreshnessId, void(uint16_t, ara::com::secoc::OverrideStatus, uint8_t));
    MOCK_METHOD0(startOffer, void());
    MOCK_METHOD0(stopOffer, void());
};

} // namespace mockins
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
