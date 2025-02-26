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

#ifndef PIPC_RTE_STANDALONERUNTIME_HPP
#define PIPC_RTE_STANDALONERUNTIME_HPP

#include "IRuntime.hpp"
#include "pipc/logger/Logger.hpp"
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
     * On the next consecutive calls, the id can be omitted.
     */
    static StandaloneRuntime& GetInstance(network::NodeId nodeId = 0U);

    MsgDispatcher& getDispatcher() override;

    ReturnCode registerProvider(IApp& app) override;

    ReturnCode registerUser(IApp& app) override;

    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in derived class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
    void unregisterProvider(IApp&) override;

    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in derived class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
    void unregisterUser(IApp&) override;

    /** @brief Notify the runtime that a provider is starting to offer. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in derived class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
    void startOffer(IApp&) override;

    /** @brief Notify the runtime that a provider is stopping to offer. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "Argument name is omitted in derived class because it is not used. This is allowed according to the A0-1-5 example.", false) */
    // clang-format on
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
