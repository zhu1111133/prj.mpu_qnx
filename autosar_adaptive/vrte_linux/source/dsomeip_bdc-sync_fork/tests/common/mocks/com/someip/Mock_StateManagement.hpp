//==================================================================================
//  R E V I S I O N  I N F O R M A T I O N
//----------------------------------------------------------------------------------
/// @file          : Mock_com_someip_state_management.hpp
/// @brief         : Mock class for /someip/source/gateway/StateManagement.hpp
/// @note          : Always keep in sync with the original header file!
//==================================================================================
#ifndef MOCK_COM_SOMEIP_STATE_MANAGEMENT_HPP_INCLUDED
#define MOCK_COM_SOMEIP_STATE_MANAGEMENT_HPP_INCLUDED

#include "StateManagement.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock.h>

namespace com
{
namespace someip
{
namespace testing
{
class CMockStateManagement : public StateManagement
{
public:
    CMockStateManagement(IConfigReader& cr, ConnectionStorageUnit& csu, com::someip::SOMEIPRuntime& sipRuntime)
        : StateManagement(cr, csu, sipRuntime){};

    MOCK_METHOD2(offerInternalService, bool(uint16_t PoshServiceName, uint16_t PoshInstanceName));
    MOCK_METHOD2(offerExternalService, bool(uint16_t SomeIPServiceID, uint16_t SomeIPInstanceID));
    MOCK_METHOD2(stopOfferInternalService, bool(uint16_t PoshServiceName, uint16_t PoshInstanceName));
    MOCK_METHOD2(stopOfferExternalService, bool(uint16_t SomeIPServiceID, uint16_t SomeIPInstanceID));
    MOCK_METHOD1(findServiceForInternal, bool(uint16_t PoshServiceName));
};
} // namespace testing
} // namespace someip
} // namespace com
#endif // MOCK_COM_SOMEIP_STATE_MANAGEMENT_HPP_INCLUDED
