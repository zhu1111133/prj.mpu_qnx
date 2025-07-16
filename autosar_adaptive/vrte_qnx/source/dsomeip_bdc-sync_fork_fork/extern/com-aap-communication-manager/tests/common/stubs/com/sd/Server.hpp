//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// PIPC mockins
#include "mockins/com/iam/Iam.hpp"

// COM mockins
#include "mockins/com/sd/Server.hpp"

namespace com
{
namespace sd
{
std::unique_ptr<sd::Server> Server_ptr;

class StubServer : public pipc::rte::IApp
{
public:
    StubServer(pipc::transport::Port,
               const ProviderId&,
               std::shared_ptr<iam::Iam>,
               NetworkBindingEnum,
               pipc::rte::IRuntime& = pipc::rte::StandaloneRuntime::GetInstance())
    {
    }

    void doRegistration()
    {
        Server_ptr->doRegistration();
    }

    void doUnregistration()
    {
        Server_ptr->doUnregistration();
    }

    const ProviderId& getProviderId()
    {
        return Server_ptr->getProviderId();
    }

    Port getPort() const
    {
        return Server_ptr->getPort();
    }

    size_t getSegmentSize() const
    {
        return Server_ptr->getSegmentSize();
    }

    bool isProvider()
    {
        return Server_ptr->isProvider();
    }

    void init(bool)
    {
        Server_ptr->init();
    }

    void onProviderOnline(Socket& socket, Port port)
    {
        Server_ptr->onProviderOnline(socket, port);
    }

    void onProviderOffline()
    {
        Server_ptr->onProviderOffline();
    }

    void onSocketOffline(Socket& socket)
    {
        Server_ptr->onSocketOffline(socket);
    }

    bool isGrantDenied() const
    {
        return Server_ptr->isGrantDenied();
    }

    void setGrantDenied()
    {
        Server_ptr->setGrantDenied();
    }
};
} // namespace sd
} // namespace com
