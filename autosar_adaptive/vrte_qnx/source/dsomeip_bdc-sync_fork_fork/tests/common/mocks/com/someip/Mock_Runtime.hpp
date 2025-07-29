/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_TESTING_MOCK_RUNTIME_HPP
#define COM_SOMEIP_TESTING_MOCK_RUNTIME_HPP

#include "Types.hpp"
#include "ara/core/vector.h"
#include "com/Types.hpp"
#include "utils/array_ref.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace someip
{
namespace testing
{
class Mock_Runtime
{
public:
    MOCK_METHOD0(isValid, bool());

    MOCK_METHOD2(offerService, void(ServiceId, InstanceId));

    MOCK_METHOD2(stopOfferService, void(ServiceId, InstanceId));

    MOCK_METHOD3(registerAvailabilityHandler, void(const AvailabilityHandler&, ServiceId, InstanceId));

    MOCK_METHOD6(registerEventSubscriber,
                 bool(ServiceId,
                      InstanceId,
                      EventId,
                      const ara::core::Vector<EventGroupId>& eventGroups,
                      const SubscriptionStateHandler&,
                      const MessageHandler&));

    MOCK_METHOD4(registerMessageHandler, void(ServiceId, InstanceId, MethodId, const MessageHandler&));

    MOCK_METHOD4(unregisterEventSubscriber,
                 void(ServiceId, InstanceId, EventId, const ara::core::Vector<EventGroupId>& eventGroups));

    MOCK_METHOD3(unregisterMessageHandler, void(ServiceId, InstanceId, MethodId));

    MOCK_METHOD4(subscribe, void(ServiceId, InstanceId, EventId, const ara::core::Vector<EventGroupId>& eventGroups));

    MOCK_METHOD4(unsubscribe, void(ServiceId, InstanceId, EventId, const ara::core::Vector<EventGroupId>& eventGroups));

    MOCK_METHOD4(sendEvent, void(ServiceId, InstanceId, EventId, const utils::const_array_ref<uint8_t>&));

    MOCK_METHOD4(sendS2SEvent, void(ServiceId, InstanceId, EventId, const utils::const_array_ref<uint8_t>&));

    MOCK_METHOD5(sendMethodRequest,
                 Result<RequestId>(ServiceId, InstanceId, MethodId, bool, const utils::const_array_ref<uint8_t>&));

    MOCK_METHOD6(sendMethodReply,
                 void(ServiceId, InstanceId, MethodId, RequestId, ReturnCode, const utils::const_array_ref<uint8_t>&));
};

} // namespace testing
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_TESTING_MOCK_RUNTIME_HPP
