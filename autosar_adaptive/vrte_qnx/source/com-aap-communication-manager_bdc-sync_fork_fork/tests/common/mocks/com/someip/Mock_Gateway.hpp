//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef COM_SOMEIP_MOCK_GATEWAYSERVER_HPP
#define COM_SOMEIP_MOCK_GATEWAYSERVER_HPP

#include "gmock/gmock.h"

namespace com
{
namespace someip
{
inline namespace mock
{
class Mock_Gateway
{
public:
    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD0(doRegistration, void());
    MOCK_METHOD0(doUnregistration, void());
    MOCK_METHOD0(construct, void());
};

} // namespace mock
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_MOCK_GATEWAYSERVER_HPP
