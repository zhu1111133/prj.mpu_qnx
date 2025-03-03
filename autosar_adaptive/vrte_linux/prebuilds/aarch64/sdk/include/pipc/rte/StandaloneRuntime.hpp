#ifndef PIPC_RTE_STANDALONERUNTIME_HPP
#define PIPC_RTE_STANDALONERUNTIME_HPP

#include "IRuntime.hpp"
#include "pipc/Logger.hpp"
#include "pipc/transport/Runtime.hpp"

namespace pipc
{
namespace rte
{
/**
 * @brief Standalone Runtime for PIPC.
 *
 * This runtime does nothing by its own and lets the apps manage themselves.
 *
 * @todo
 * For RPC Clients we need a runtime, which manages the sample pools.
 */
class StandaloneRuntime : public IRuntime
{
public:
    /**
     * @brief Returns the runtime instance.
     *
     * The first call of this function should provide a unique node id (by this node id the process is identified).
     * On the next consecutive calls, the id can be ommited.
     */
    static StandaloneRuntime& GetInstance(network::NodeId nodeId = 0U);

    MsgDispatcher& getDispatcher() override;

    ReturnCode registerProvider(IApp& app) override;

    ReturnCode registerUser(IApp& app) override;

    void unregisterProvider(IApp&) override;

    void unregisterUser(IApp&) override;

    /** @brief Notify the runtime that a provider is starting to offer. */
    void startOffer(IApp&) override;

    /** @brief Notify the runtime that a provider is stopping to offer. */
    void stopOffer(IApp&) override;

    /** @brief Returns the Id of this node. */
    network::NodeId getNodeId() const override;

private:
    /** @brief Private constructor with RAII initialization. */
    StandaloneRuntime(network::NodeId nodeId);

    /** @brief Id of this node. */
    network::NodeId nodeId_;
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_STANDALONERUNTIME_HPP
