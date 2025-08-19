#ifndef COM_MOCK_I_STATE_MANAGEMENT_HPP
#define COM_MOCK_I_STATE_MANAGEMENT_HPP

#include "IStateManagement.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock.h>

namespace com
{
namespace mock
{
class Mock_IStateManagement : public ::com::someip::IStateManagement
{
public:
    MOCK_METHOD2(offerInternalService, bool(uint16_t PoshServiceName, uint16_t PoshInstanceName));
    MOCK_METHOD2(offerExternalService, bool(uint16_t SomeIPServiceID, uint16_t SomeIPInstanceID));
    MOCK_METHOD2(stopOfferInternalService, bool(uint16_t PoshServiceName, uint16_t PoshInstanceName));
    MOCK_METHOD2(stopOfferExternalService, bool(uint16_t SomeIPServiceID, uint16_t SomeIPInstanceID));
    MOCK_METHOD1(findServiceForInternal, bool(uint16_t PoshServiceName));
    MOCK_METHOD1(registerOfferExternalNotificationCbk, void(::com::someip::IStateManagement::NotificationCbk));
    MOCK_METHOD1(registerStopOfferExternalNotificationCbk, void(::com::someip::IStateManagement::NotificationCbk));
};
} // namespace mock
} // namespace com

#endif