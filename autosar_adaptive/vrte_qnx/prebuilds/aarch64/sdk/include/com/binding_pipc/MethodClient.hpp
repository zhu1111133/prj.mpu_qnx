/// @copyright : 2021 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODCLIENT_HPP
#define COM_BINDING_PIPC_METHODCLIENT_HPP

#include "MethodClientBase.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Implementation of MethodClient with void input.
 *
 * @tparam TOutput The output type of the method call.
 * @tparam TArgs Variadic template argument for the input args.
 */
template<typename TOutput, typename... TArgs>
class MethodClient : public MethodClientBase<TOutput, TArgs...>
{
    static_assert(std::is_trivially_destructible<std::tuple<TArgs...>>::value,
                  "Arguments of method call must be trivial.");
    using BaseClass  = MethodClientBase<TOutput, TArgs...>;
    using PipcClient = typename BaseClass::PipcClient;
    using Logger     = com::utils::Logger;

public:
    using BaseClass::BaseClass;

    /**
     * @brief Main implementation of the AUTOSAR method call API.
     *
     * @param args The variadic template argument list for the call.
     * @return ara::core::Future<TOutput> A future returned to the user to get the method call result.
     */
    ara::core::Future<TOutput> operator()(const TArgs... args) override
    {
        ara::core::Promise<TOutput> promise{};
        if (this->methodClientImpl_.isGrantDenied())
        {
            Logger::GetInstance().LogError() << "Iam grant denied for this method.";
            // @ID{[SWS_CM_EXT_90001]}
            promise.SetError(ara::com::ComErrc::kGrantEnforcementError);
            return promise.get_future();
        }

        pipc::rpc::RequestId requestId;
        std::tuple<TArgs...> argumentTuple = {args...};

        std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
        pipc::ReturnCode result{this->methodClientImpl_.sendRequest(argumentTuple, requestId, pipc::utils::NoLock{})};
        if (result != pipc::ReturnCode::kOk)
        {
            // @ID{[SWS_CM_EXT_10440]}
            promise.SetError(ara::com::ComErrorDomain::Errc::kNetworkBindingFailure);
            return promise.get_future();
        }
        auto future{promise.get_future()};
        this->requestMap_[requestId] = std::move(promise);
        return future;
    }
};

/**
 * @brief Implementation of MethodClient with void input.
 *
 * @tparam TOutput The output type of the method call.
 */
template<typename TOutput>
class MethodClient<TOutput, void> : public MethodClientBase<TOutput, void>
{
public:
    using BaseClass  = MethodClientBase<TOutput, void>;
    using PipcClient = typename BaseClass::PipcClient;
    using Logger     = com::utils::Logger;

public:
    using BaseClass::BaseClass;

    /**
     * @brief Main implementation of the AUTOSAR method call API.
     *
     * @return ara::core::Future<TOutput> A future returned to the user to get the method call result.
     */
    ara::core::Future<TOutput> operator()() override
    {
        ara::core::Promise<TOutput> promise{};
        if (this->methodClientImpl_.isGrantDenied())
        {
            Logger::GetInstance().LogError() << "Iam grant denied for this method.";
            // @ID{[SWS_CM_EXT_90001]}
            promise.SetError(ara::com::ComErrc::kGrantEnforcementError);
            return promise.get_future();
        }

        pipc::rpc::RequestId requestId;

        std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
        pipc::ReturnCode result{this->methodClientImpl_.sendRequest(requestId, pipc::utils::NoLock{})};
        if (result != pipc::ReturnCode::kOk)
        {
            // @ID{[SWS_CM_EXT_10440]}
            promise.SetError(ara::com::ComErrorDomain::Errc::kNetworkBindingFailure);
            return promise.get_future();
        }
        auto future{promise.get_future()};
        this->requestMap_[requestId] = std::move(promise);
        return future;
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENT_HPP
