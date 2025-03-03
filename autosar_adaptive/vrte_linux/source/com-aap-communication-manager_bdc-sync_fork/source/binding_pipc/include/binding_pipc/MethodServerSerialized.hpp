/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP

#include "MethodServerSerializedBase.hpp"
// #include "pipc/rpc/Server.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Implementation for serialized method servers.
 *
 * @tparam TOutput Output arg type.
 * @tparam TArgs Input arg types.
 */
template<typename TOutput, typename... TArgs>
class MethodServerSerialized : public MethodServerSerializedBase<TOutput, TArgs...>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using Command               = pipc::utils::Command<void*, void(void*)>;
    using MethodQueue           = binding::MethodQueue;
    using E2EResult             = ara::com::e2e::Result;
    using Logger                = com::utils::Logger;
    using BaseClass             = MethodServerSerializedBase<TOutput, TArgs...>;

    /** @brief Templated constructor for both deployment types. */
    template<typename TContext, typename TConfig>
    MethodServerSerialized(
        const TContext& context,
        const TConfig& methodConfig,
        MethodQueue& methodQueue,
        UniquePtr<serializer::ArgumentDeserializerCarrier<sizeof...(TArgs), TArgs...>>&& argDeserializers,
        UniquePtr<e2e::IE2EChecker>&& argsChecker,
        UniquePtr<serializer::ISerializer<TOutput>> outputSerializer,
        UniquePtr<e2e::IE2EProtector>&& outputProtector)
        : BaseClass(context,
                    methodConfig,
                    methodQueue,
                    std::move(argsChecker),
                    std::move(outputProtector),
                    std::move(outputSerializer)),
          argDeserializers_(std::move(argDeserializers))

    {
    }

    Future<TOutput> callExecutor(binding::SerializedSample* requestData) override
    {
        binding::CallerClassSerialized<TOutput, TArgs...> callerc;
        uint32_t deserializeStart = static_cast<uint32_t>(this->argsChecker_->getE2EHeaderLength());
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
template<typename TOutput>
class MethodServerSerialized<TOutput> : public MethodServerSerializedBase<TOutput>
{
    static_assert(!std::is_void<TOutput>::value,
                  "Serialized Methods with void in and void out is not allowed. Please use MethodServer instead.");

public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using E2EResult             = ara::com::e2e::Result;
    using E2EProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;
    using MethodQueue           = binding::MethodQueue;
    using Logger                = com::utils::Logger;
    using BaseClass             = MethodServerSerializedBase<TOutput>;

    template<typename TContext, typename TMethodCfg>
    MethodServerSerialized(const TContext& context,
                           const TMethodCfg& methodConfig,
                           MethodQueue& methodQueue,
                           UniquePtr<e2e::IE2EChecker>&& argsChecker,
                           UniquePtr<serializer::ISerializer<TOutput>> outputSerializer,
                           UniquePtr<e2e::IE2EProtector>&& outputProtector)
        : BaseClass(context,
                    methodConfig,
                    methodQueue,
                    std::move(argsChecker),
                    std::move(outputProtector),
                    std::move(outputSerializer))
    {
    }

private:
    Future<TOutput> callExecutor(binding::SerializedSample*) override
    {
        return this->method_();
    }
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODSERVERSERIALIZED_HPP
