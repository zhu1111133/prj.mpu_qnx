/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
#define COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP

#include "mockins/ara/com/secoc/impl_type_overridestatus.h"

#include "gmock/gmock.h"

namespace com
{
namespace someip
{
inline namespace mockins
{
class EventPublisherDelegate
{
public:
    template<typename... TArgs>
    EventPublisherDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }

    MOCK_CONST_METHOD0(getDataID, uint16_t());
    MOCK_CONST_METHOD0(getFreshnessID, uint16_t());
    MOCK_METHOD2(overrideStatus, void(OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride));
};

} // namespace mockins
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
