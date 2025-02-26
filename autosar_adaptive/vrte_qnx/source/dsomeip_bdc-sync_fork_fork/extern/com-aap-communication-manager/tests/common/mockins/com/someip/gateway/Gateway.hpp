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
#ifndef COM_SOMEIP_GATEWAYSERVER_HPP
#define COM_SOMEIP_GATEWAYSERVER_HPP

#include "iam/Iam.hpp"
#include "mockins/pipc/sd/Runtime.hpp"
#include "mocks/com/someip/Mock_Gateway.hpp"

namespace com
{
namespace someip
{
inline namespace mockin
{
std::unique_ptr<Mock_Gateway> Mock_Gateway_ptr;

class Gateway
{
public:
    Gateway(std::shared_ptr<iam::Iam>) : runtime_(pipc::sd::Runtime::GetInstance())
    {
        Mock_Gateway_ptr->construct();
    }
    void start()
    {
        Mock_Gateway_ptr->start();
    }
    void stop()
    {
        Mock_Gateway_ptr->stop();
    }
    void doRegistration()
    {
        Mock_Gateway_ptr->doRegistration();
    }
    void doUnregistration()
    {
        Mock_Gateway_ptr->doUnregistration();
    }
    pipc::rte::IRuntime& runtime_;
};

} // namespace mockin
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_GATEWAYSERVER_HPP
