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

#ifndef PIPC_RPC_EXECUTORSELECTOR_HPP
#define PIPC_RPC_EXECUTORSELECTOR_HPP

#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief ExecutorSelector struct used to select the required executor signature.
 *
 * Depending on whether TReply or TRequest is void, we need the right executor signature.
 */
template<typename TRep, typename TReq>
struct ExecutorSelector
{
    using Executor = utils::Command<void(utils::Placeholder&, TRep&, const TReq&)>;
};

/** @brief ExecutorSelector specialization for void request. */
template<typename TRep>
struct ExecutorSelector<TRep, void>
{
    using Executor = utils::Command<void(utils::Placeholder&, TRep&)>;
};

/** @brief ExecutorSelector specialization for void reply. */
template<typename TReq>
struct ExecutorSelector<void, TReq>
{
    using Executor = utils::Command<void(utils::Placeholder&, const TReq&)>;
};

/** @brief ExecutorSelector specialization for void request & void reply. */
template<>
struct ExecutorSelector<void, void>
{
    using Executor = utils::Command<void(utils::Placeholder&)>;
};

/**
 * @brief GenericExecutorSelector struct used to select the required executor signature.
 *
 * Depending on whether TReply or TRequest is void, we need the right exeuctor signature.
 */
template<bool VoidRep, bool VoidReq>
struct GenericExecutorSelector
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter points to variable sized data", true) */
    // clang-format on
    using Executor = utils::Command<void(utils::Placeholder&, utils::Placeholder&, const utils::Placeholder&)>;
};

/** @brief GenericExecutorSelector specialization for void request. */
template<bool VoidRep>
struct GenericExecutorSelector<VoidRep, true>
{
    using Executor = utils::Command<void(utils::Placeholder&, utils::Placeholder&)>;
};

/** @brief GenericExecutorSelector specialization for void reply. */
template<bool VoidReq>
struct GenericExecutorSelector<true, VoidReq>
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter points to variable sized data", true) */
    // clang-format on
    using Executor = utils::Command<void(utils::Placeholder&, const utils::Placeholder&)>;
};

/** @brief GenericExecutorSelector specialization for void request & void reply. */
template<>
struct GenericExecutorSelector<true, true>
{
    using Executor = utils::Command<void(utils::Placeholder&)>;
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_EXECUTORSELECTOR_HPP
