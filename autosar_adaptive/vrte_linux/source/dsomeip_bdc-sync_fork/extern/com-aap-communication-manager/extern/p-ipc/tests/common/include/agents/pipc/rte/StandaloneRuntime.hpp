#ifndef PIPC_RTE_STANDALONERUNTIME_HPP
#define PIPC_RTE_STANDALONERUNTIME_HPP

#include "pipc/network/NodeId.hpp"
#include "pipc/rte/IRuntime.hpp"

namespace pipc
{
namespace rte
{
inline namespace agent
{
/**
 * @brief Agent for the rte StandaloneRuntime.
 *
 * The agent uses a re-compilation of rte::StandaloneRuntime combined with
 * The re-compilation is required for tests, otherwise the test will use the real
 * singleton which might have been built with real objects (like transport::MsgDispatcher).
 */
class StandaloneRuntime : public IRuntime
{
public:
    static StandaloneRuntime& GetInstance(network::NodeId nodeId = 0)
    {
        static StandaloneRuntime runtime(nodeId);
        return runtime;
    }

    MsgDispatcher& getDispatcher() override
    {
        static transport::MsgDispatcher dispatcher;
        return dispatcher;
    }

    ReturnCode registerProvider(IApp& app) override
    {
        // Providers can initialize immediately in standalone mode
        app.init(true);
        return ReturnCode::kOk;
    }

    ReturnCode registerUser(IApp& app) override
    {
        // Users can initialize immediately in standalone mode
        app.init(true);
        return ReturnCode::kOk;
    }

    void unregisterProvider(IApp&) override
    {
    }

    void unregisterUser(IApp&) override
    {
    }

    /** @brief Notify the runtime that a provider is starting to offer. */
    void startOffer(IApp&) override
    {
    }

    /** @brief Notify the runtime that a provider is stopping to offer. */
    void stopOffer(IApp&) override
    {
    }

    /** @brief Returns the Id of this node. */
    network::NodeId getNodeId() const override
    {
        return nodeId_;
    }

private:
    /** @brief Private constructor with RAII initialization. */
    StandaloneRuntime(network::NodeId nodeId) : nodeId_(nodeId)
    {
    }

    /** @brief Id of this node. */
    network::NodeId nodeId_;
};

} // namespace agent
} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_STANDALONERUNTIME_HPP
