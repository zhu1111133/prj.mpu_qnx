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

#ifndef COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP

#include "MethodServerSerializedBase.hpp"
// #include "pipc/rpc/Server.hpp"
#include "ara/core/error_code.h"
#include "serializer/ArgumentDeserializerCarrier.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Implementation for serialized method servers.
 *
 * @tparam TMethodQueue The type of the method queue.
 * @tparam TOutput Output arg type.
 * @tparam TArgs Input arg types.
 */
template<typename TMethodQueue, typename TOutput, typename... TArgs>
class MethodServerSerialized : public MethodServerSerializedBase<TMethodQueue, TOutput, TArgs...>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using Command   = pipc::utils::Command<void(utils::Placeholder&)>;
    using E2EResult = ara::com::e2e::Result;
    using Logger    = com::utils::Logger;
    using BaseClass = MethodServerSerializedBase<TMethodQueue, TOutput, TArgs...>;

    /** @brief Templated constructor for both deployment types. */
    // clang-format off
    // RULECHECKER_comment(3, 8, check_max_parameters, "Constructor of class  MethodServerSerialized exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    template<typename TContext, typename TConfig>
    MethodServerSerialized(
        const TContext& context,
        const TConfig& methodConfig,
        TMethodQueue& methodQueue,
        UniquePtr<serializer::ArgumentDeserializerCarrier<sizeof...(TArgs), TArgs...>>&& argDeserializers,
        UniquePtr<e2e::IE2EChecker>&& argsChecker,
        UniquePtr<serializer::ISerializer<TOutput>> outputSerializer,
        UniquePtr<e2e::IE2EProtector>&& outputProtector,
        std::function<void(ara::core::ErrorCode)> abortIfInvalidErrorCode = nullptr)
        : BaseClass(context,
                    methodConfig,
                    methodQueue,
                    std::move(argsChecker),
                    std::move(outputProtector),
                    std::move(outputSerializer),
                    abortIfInvalidErrorCode),
          argDeserializers_(std::move(argDeserializers))
    {
    }

    Future<TOutput> callExecutor(binding::SerializedSample* requestData) override
    {
        binding::CallerClassSerialized<TOutput, TArgs...> callerc;
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] The maximum value of the return getE2EHeaderLength() is 20, so it will never exceed the limit.
        uint32_t deserializeStart{static_cast<uint32_t>(this->argsChecker_->getE2EHeaderLength())};
        // clang-format on
        return callerc.callerfunction(this->method_, deserializeStart, *requestData, argDeserializers_.get());
    }

private:
    /** @brief The argument deserializers. */
    UniquePtr<serializer::ArgumentDeserializerCarrier<sizeof...(TArgs), TArgs...>> argDeserializers_;
};

/**
 * @brief Implementation for serialized method servers.
 *
 * Template specialization for void input.
 *
 * @tparam TOutput Output arg type.
 * @tparam TArgs Input arg types.
 */
template<typename TMethodQueue, typename TOutput>
class MethodServerSerialized<TMethodQueue, TOutput> : public MethodServerSerializedBase<TMethodQueue, TOutput>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using E2EResult             = ara::com::e2e::Result;
    using E2EProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;
    using Logger                = com::utils::Logger;
    using BaseClass             = MethodServerSerializedBase<TMethodQueue, TOutput>;

    /** @brief Templated constructor for both deployment types. */\
    // clang-format off
    // RULECHECKER_comment(3, 7, check_max_parameters, "Constructor of class  MethodServerSerialized exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    template<typename TContext, typename TMethodCfg>
    MethodServerSerialized(const TContext& context,
                           const TMethodCfg& methodConfig,
                           TMethodQueue& methodQueue,
                           UniquePtr<e2e::IE2EChecker>&& argsChecker,
                           UniquePtr<serializer::ISerializer<TOutput>> outputSerializer,
                           UniquePtr<e2e::IE2EProtector>&& outputProtector,
                           std::function<void(ara::core::ErrorCode)> abortIfInvalidErrorCode = nullptr)
        : BaseClass(context,
                    methodConfig,
                    methodQueue,
                    std::move(argsChecker),
                    std::move(outputProtector),
                    std::move(outputSerializer),
                    abortIfInvalidErrorCode)
    {
    }

private:
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This needs to be defined because it's defined as a virtual function in the base class. And, it's unused within the class, but is used elsewhere.
    Future<TOutput> callExecutor(binding::SerializedSample*) override
    // clang-format on
    {
        return this->method_();
    }
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP
