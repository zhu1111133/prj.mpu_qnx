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

    MOCK_METHOD4(offerService, void(ServiceId, MajorVersion, MinorVersion, InstanceId));

    MOCK_METHOD4(stopOfferService, void(ServiceId, MajorVersion, MinorVersion, InstanceId));

    MOCK_METHOD6(registerAvailabilityHandler,
                 void(const AvailabilityHandler&, ServiceId, MajorVersion, MinorVersion, InstanceId, uint8_t));

    MOCK_METHOD6(
        registerEventSubscriber,
        bool(ServiceId, MajorVersion, InstanceId, EventId, const SubscriptionStateHandler&, const MessageHandler&));

    MOCK_METHOD5(registerMessageHandler, void(ServiceId, MajorVersion, InstanceId, MethodId, const MessageHandler&));

    MOCK_METHOD4(unregisterEventSubscriber, void(ServiceId, MajorVersion, InstanceId, EventId));

    MOCK_METHOD4(unregisterMessageHandler, void(ServiceId, MajorVersion, InstanceId, MethodId));

    MOCK_METHOD4(subscribe, void(ServiceId, MajorVersion, InstanceId, EventId));

    MOCK_METHOD4(unsubscribe, void(ServiceId, MajorVersion, InstanceId, EventId));

    MOCK_METHOD5(sendEvent, void(ServiceId, MajorVersion, InstanceId, EventId, const utils::const_array_ref<uint8_t>&));

    MOCK_METHOD5(sendS2SEvent,
                 void(ServiceId, MajorVersion, InstanceId, EventId, const utils::const_array_ref<uint8_t>&));

    MOCK_METHOD6(
        sendMethodRequest,
        Result<RequestId>(ServiceId, MajorVersion, InstanceId, MethodId, bool, const utils::const_array_ref<uint8_t>&));

    MOCK_METHOD8(sendMethodReply,
                 void(ServiceId,
                      MajorVersion,
                      InstanceId,
                      MethodId,
                      MessageType,
                      RequestId,
                      ReturnCode,
                      const utils::const_array_ref<uint8_t>&));
};

} // namespace testing
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_TESTING_MOCK_RUNTIME_HPP
