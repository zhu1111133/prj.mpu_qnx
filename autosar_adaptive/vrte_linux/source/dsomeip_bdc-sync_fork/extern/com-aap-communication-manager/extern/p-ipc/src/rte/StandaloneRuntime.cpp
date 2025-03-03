/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#include "StandaloneRuntime.hpp"

namespace pipc
{
namespace rte
{
StandaloneRuntime& StandaloneRuntime::GetInstance(network::NodeId nodeId)
{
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

StandaloneRuntime::StandaloneRuntime(network::NodeId nodeId) : nodeId_(nodeId)
{
    PIPC_LOG_DEBUG() << "Constructing standalone runtime with nodeId " << nodeId << std::endl;
}

} // namespace rte
} // namespace pipc
