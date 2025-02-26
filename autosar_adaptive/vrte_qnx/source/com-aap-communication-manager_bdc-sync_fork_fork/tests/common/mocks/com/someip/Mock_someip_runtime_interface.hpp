#ifndef COM_MOCK_SOMEIP_RUNTIME_INTERFACE_HPP
#define COM_MOCK_SOMEIP_RUNTIME_INTERFACE_HPP

#include "ara/com/types.h"
#include "someip_runtime_interface.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock.h>

namespace com
{
namespace mock
{
class Mock_SOMEIPRuntimeInterface : public ::com::someip::SOMEIPRuntimeInterface
{
public:
    MOCK_METHOD1(Initialize, void(::com::someip::IStateManagement*));
    MOCK_METHOD0(Deinitialize, void());
    MOCK_METHOD0(Spin, void());
    MOCK_METHOD2(OfferService, void(ara::com::someip::service_t, ara::com::someip::instance_id_t));
    MOCK_METHOD2(StopOfferService, void(ara::com::someip::service_t, ara::com::someip::instance_id_t));
    MOCK_METHOD3(SetPending4Event,
                 void(ara::com::someip::service_t, ara::com::someip::instance_id_t, ara::com::someip::event_t));
    MOCK_METHOD4(Send,
                 void(ara::com::someip::service_t,
                      ara::com::someip::instance_id_t,
                      ara::com::someip::event_t,
                      const utils::const_array_ref<uint8_t>&));
    MOCK_METHOD2(hasSubscribers, bool(ara::com::someip::service_t, ara::com::someip::instance_id_t));
    MOCK_METHOD3(addSubscribers, void(ara::com::someip::service_t, ara::com::someip::instance_id_t, bool));
    MOCK_METHOD2(isAvailable, bool(ara::com::someip::service_t, ara::com::someip::instance_id_t));
    MOCK_METHOD3(Subscribe,
                 void(ara::com::someip::service_t, ara::com::someip::instance_id_t, ara::com::someip::event_t));
    MOCK_METHOD1(on_get, void(const std::shared_ptr<ara::com::someip::message>&));
    MOCK_METHOD4(SetReceiveHandler,
                 void(ara::com::someip::service_t,
                      ara::com::someip::instance_id_t,
                      ara::com::someip::event_t,
                      EventReceiveMessageHandler_t));
    MOCK_METHOD3(Unsubscribe,
                 void(ara::com::someip::service_t, ara::com::someip::instance_id_t, ara::com::someip::event_t));
    MOCK_METHOD3(GetSubscriptionState,
                 ara::com::SubscriptionState(ara::com::someip::service_t,
                                             ara::com::someip::instance_id_t,
                                             ara::com::someip::event_t));
    MOCK_METHOD2(Find, void(ara::com::someip::service_t, ara::com::someip::instance_id_t));
    MOCK_METHOD6(on_availability,
                 void(ara::com::someip::service_t,
                      ara::com::someip::instance_id_t,
                      ara::com::someip::major_version_t,
                      ara::com::someip::minor_version_t,
                      bool,
                      bool));
    MOCK_METHOD3(registerMethodCallbackHandler,
                 void(ara::com::someip::service_t, ara::com::someip::instance_id_t, ara::com::someip::method_t));
    MOCK_METHOD3(unregisterMethodCallbackHandler,
                 void(ara::com::someip::service_t, ara::com::someip::instance_id_t, ara::com::someip::method_t));
};
} // namespace mock
} // namespace com

#endif