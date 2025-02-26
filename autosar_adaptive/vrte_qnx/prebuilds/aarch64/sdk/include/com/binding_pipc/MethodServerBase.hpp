//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_METHODSERVERBASE_HPP
#define COM_BINDING_PIPC_METHODSERVERBASE_HPP

#include "binding_pipc/ProviderIdGenerator.hpp"
#include "com/Types.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/rpc/LoanServerBase.hpp"
#include "pipc/sd/Runtime.hpp"
#include "utils/Tags.hpp"

#include <list>
#include <map>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Base class for all method servers.
 *
 * @tparam TOutput The data type of the method output.
 */
template<typename TOutput>
class MethodServerBase
{
private:
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using Placeholder = pipc::utils::Placeholder;

protected:
    using PipcServer       = pipc::rpc::LoanServerBase<>;
    using PipcServerConfig = pipc::loan::ServerConfiguration;

    /**
     * @brief Constructor for IPC & SOME/IP deployments.
     *
     * @tparam TContext Type of the deployment context.
     * @tparam TMethodCfg Type of the method config.
     * @param context Deployment context.
     * @param methodConfig Method config.
     * @param maxRequestSize Max size of a request sample.
     * @param maxReplySize Max size of reply sample.
     */
    template<typename TContext, typename TMethodCfg>
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "wi 57333 - All data member are initialized in the initializer list.", false); */
    // RULECHECKER_comment(2, 5, check_max_parameters, "Constructor of the ServiceHandle class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    MethodServerBase(const TContext& context, const TMethodCfg& methodConfig, size_t maxRequestSize, size_t maxReplySize)
        : pipcServer_(ProviderIdGenerator::Generate(context, methodConfig),
                      pipc::sd::Runtime::GetInstance(),
                      PipcServerConfig{maxRequestSize + maxReplySize, methodConfig.maxSlots()},
                      maxRequestSize)
    {
    }

    /** @brief The pipc server object. */
    PipcServer pipcServer_;

public:
    /** @brief Copy constructor not allowed. */
    MethodServerBase(const MethodServerBase&) = delete;

    /** @brief Move constructor not allowed. */
    MethodServerBase(MethodServerBase&&) = delete;

    /** @brief Copy assignment operator not allowed. */
    MethodServerBase& operator=(const MethodServerBase&) = delete;

    /** @brief Move assignment operator not allowed. */
    MethodServerBase& operator=(MethodServerBase&&) = delete;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERBASE_HPP
