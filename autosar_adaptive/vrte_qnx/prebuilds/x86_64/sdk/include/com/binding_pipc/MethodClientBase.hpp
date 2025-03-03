/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODCLIENTBASE_HPP
#define COM_BINDING_PIPC_METHODCLIENTBASE_HPP

#include "ara/com/IProxyMethod.hpp"
#include "ara/core/promise.h"
#include "pipc/rpc/Client.hpp"
#include "pipc/rpc/LoanClient.hpp"
#include "utils/TypeTraits.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Base class to provide common functionality.
 *
 * The common functionality provided includes request handling and two callback variants,
 * one for void output and one for all other.
 *
 * @tparam TOutput The output type of the method call.
 * @tparam TArgs Variadic template argument for the input args.
 *
 * @todo
 * Support for E2E is missing.
 */
template<typename TOutput, typename... TArgs>
class MethodClientBase : public ara::com::IProxyMethod<TOutput, TArgs...>
{
    /**
     * @brief ImplTypeSelector for the pipc binding class.
     *
     * @tparam VoidOutput Whether the output is void.
     * @tparam VoidInput Whether the input is void.
     * @tparam fake Boilerplate needed for C++14 (doesn't allow explicit template specialization in a class).
     */
    template<bool VoidOutput, bool VoidInput, typename fake = void>
    struct ImplTypeSelector
    {
        using ImplType = pipc::rpc::LoanClient<TOutput, std::tuple<TArgs...>>;
    };

    /**
     * @brief Specialization of ImplTypeSelector for void input.
     */
    template<typename fake>
    struct ImplTypeSelector<false, true, fake>
    {
        using ImplType = pipc::rpc::LoanClient<TOutput, void>;
    };

    /**
     * @brief Specialization of ImplTypeSelector for void output & void input.
     */
    template<typename fake>
    struct ImplTypeSelector<true, true, fake>
    {
        using ImplType = pipc::rpc::Client<void, void>;
    };

public:
    using E2ESMState            = ara::com::e2e::SMState;
    using PipcClient            = typename ImplTypeSelector<std::is_void<TOutput>::value,
                                                 utils::IsEmptyTuple<std::tuple<TArgs...>>::Type::value>::ImplType;
    using ReplyReceivedCbk      = typename PipcClient::ReplyReceivedCbk;
    using ServerAvailabilityCmd = typename PipcClient::ServerAvailabilityCmd;

    MethodClientBase(const pipc::session::ProviderId& providerId,
                     pipc::rte::IRuntime& runtime = pipc::rte::StandaloneRuntime::GetInstance())
        : methodClientImpl_(providerId,
                            ReplyReceivedCbk::template create<decltype(&MethodClientBase::onPipcReplyReceived),
                                                              &MethodClientBase::onPipcReplyReceived>(*this),
                            runtime)
    {
        this->methodClientImpl_.registerServerAvailabilityCbk(
            ServerAvailabilityCmd::template create<decltype(&MethodClientBase::onServerAvailabilityChange),
                                                   &MethodClientBase::onServerAvailabilityChange>(*this));
    }

    void init() override
    {
        methodClientImpl_.doRegistration();
    }

    void deinit() override
    {
        methodClientImpl_.doUnregistration();
    }

    /**
     * @brief Implementation to get the E2E state machine state.
     * For non-serialized transfer, E2E is always disabled.
     * @return E2ESMState Always set to ara::com::e2e::SMState::kStateMDisabled.
     */
    E2ESMState GetE2EStateMachineState() const noexcept override
    {
        return E2ESMState::kStateMDisabled;
    }

protected:
    /**
     * @brief Callback implementation.
     *
     * A single (non-overloaded) member function is required for a Command to be created out of it.
     * Forwards the call to the correct implementation.
     *
     * @param sample SamplePtr containing the expected method output.
     * @param requestId Request id of the reply.
     * @param isAppError Indicates whether it is an Application Error (not used).
     */
    void onPipcReplyReceived(typename std::conditional<std::is_void<TOutput>::value,
                                                       const pipc::utils::Optional<void>&,
                                                       pipc::loan::SamplePtr<TOutput>&&>::type sample,
                             pipc::rpc::RequestId requestId,
                             bool isAppError)
    {
        onPipcReplyReceivedImpl(sample, requestId, isAppError);
    }

    /**
     * @brief Callback implementation for non-void outputs.
     *
     * Looks up the requestId in requestMap and sets the containing promise, if found.
     * Otherwise, it silently discards the sample.
     * If the request is found, but the sample is empty, the implementation sets an error on the promise.
     *
     * @param sample SamplePtr containing the expected method output.
     * @param requestId Request id of the reply.
     */
    template<typename T = TOutput, typename = typename std::enable_if<!std::is_void<T>::value>::type>
    void onPipcReplyReceivedImpl(pipc::loan::SamplePtr<T>& sample, pipc::rpc::RequestId requestId, bool)
    {
        auto foundRequest{requestMap_.find(requestId)};
        if (foundRequest != requestMap_.end())
        {
            if (sample)
            {
                foundRequest->second.set_value(*sample);
            }
            else
            {
                // TODO: This means we got a response, but it doesn't contain a valid sample.
                // Challenge: Application error transportation.
                foundRequest->second.SetError(ara::com::ComErrc::kCommunicationStackError);
            }
            requestMap_.erase(foundRequest);
        }
    }

    /**
     * @brief Callback implementation for void outputs.
     *
     * Looks up the requestId in requestMap and sets the containing promise, if found.
     * Otherwise, it silently discards the sample.
     *
     * @param executedOk The input argument, indicating if the method call was properly executed or not.
     * @param requestId Request id of the reply.
     */
    template<typename T = TOutput, typename = typename std::enable_if<std::is_void<T>::value>::type>
    void onPipcReplyReceivedImpl(const pipc::utils::Optional<void>& executedOk, pipc::rpc::RequestId requestId, bool)
    {
        auto foundRequest{requestMap_.find(requestId)};
        if (foundRequest != requestMap_.end())
        {
            if (executedOk)
            {
                foundRequest->second.set_value();
            }
            else
            {
                // TODO: This means we got a response, but it wasn't correctly executed.
                // Challenge: Application error transportation.
                foundRequest->second.SetError(ara::com::ComErrc::kCommunicationStackError);
            }
            requestMap_.erase(foundRequest);
        }
    }

    /**
     * @brief Callback invoked when the server availability changes - offline/online.
     *
     * @param available Whether the server has become available.
     */
    void onServerAvailabilityChange(bool available)
    {
        if (!available)
        {
            for (auto& request : this->requestMap_)
            {
                request.second.SetError(ara::com::ComErrc::kCommunicationLinkError);
            }
            this->requestMap_.clear();
        }
    }

    /** @brief Map with the requests. */
    std::map<pipc::rpc::RequestId, ara::core::Promise<TOutput>> requestMap_;
    /** @brief PIPC RPC client implementation. */
    PipcClient methodClientImpl_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTBASE_HPP
