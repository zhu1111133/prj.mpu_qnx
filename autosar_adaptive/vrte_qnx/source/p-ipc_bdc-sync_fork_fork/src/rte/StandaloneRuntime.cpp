//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "StandaloneRuntime.hpp"

namespace pipc
{
namespace rte
{
StandaloneRuntime& StandaloneRuntime::GetInstance(network::NodeId nodeId)
{ /* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */
    static StandaloneRuntime runtime(nodeId);
    return runtime;
}

transport::MsgDispatcher& StandaloneRuntime::getDispatcher()
{
    return transport::Runtime::GetDispatcher();
}

ReturnCode StandaloneRuntime::registerProvider(IApp& app)
{
    // Providers can initialize immediately in standalone mode
    app.init(true);
    return ReturnCode::kOk;
}

ReturnCode StandaloneRuntime::registerUser(IApp& app)
{
    // Users can initialize immediately in standalone mode
    app.init(true);
    return ReturnCode::kOk;
}

void StandaloneRuntime::unregisterProvider(IApp&)
{
}

void StandaloneRuntime::unregisterUser(IApp&)
{
}

void StandaloneRuntime::startOffer(IApp&)
{
}

void StandaloneRuntime::stopOffer(IApp&)
{
}

network::NodeId StandaloneRuntime::getNodeId() const
{
    return nodeId_;
}

StandaloneRuntime::StandaloneRuntime(network::NodeId nodeId) : IRuntime(), nodeId_(nodeId)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Constructing standalone runtime with nodeId " << nodeId ;
    // clang-format on
}

} // namespace rte
} // namespace pipc
