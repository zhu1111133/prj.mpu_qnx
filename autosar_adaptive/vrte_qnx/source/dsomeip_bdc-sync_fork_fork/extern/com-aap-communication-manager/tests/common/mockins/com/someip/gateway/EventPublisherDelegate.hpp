/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
#define COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP

#include "binding/SerializedSample.hpp"
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "pipc/pub_sub/LoanPublisher.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace someip
{
inline namespace mockins
{
namespace internal
{
template<typename Publisher = pipc::pub_sub::LoanPublisher<binding::SerializedSample>>
class PublisherDelegate
{
public:
    template<typename... TArgs>
    PublisherDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }

    MOCK_CONST_METHOD0(getDataID, uint16_t());
    MOCK_CONST_METHOD0(getFreshnessID, uint16_t());
    MOCK_METHOD2(overrideStatus,
                 void(ara::com::secoc::OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride));
};
} // namespace internal
using EventPublisherDelegate = internal::PublisherDelegate<pipc::pub_sub::LoanPublisher<binding::SerializedSample>>;

} // namespace mockins
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
