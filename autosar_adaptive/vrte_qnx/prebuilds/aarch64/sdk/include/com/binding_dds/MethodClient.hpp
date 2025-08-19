//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

#ifndef COM_BINDING_DDS_METHODCLIENT_HPP
#define COM_BINDING_DDS_METHODCLIENT_HPP

#include "MethodClientBase.hpp"

namespace com
{
namespace binding_dds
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
    using BaseClass  = MethodClientBase<TOutput, TArgs...>;
    using ComErrc    = ara::com::ComErrc;

public:

    ara::core::Future<TOutput> operator()(const TArgs... args) override
    {
        (void)std::get<0>(std::tuple<TArgs...>(args...));
        (void)std::get<1>(std::tuple<TArgs...>(args...));
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClientBase methods are not supported for dds-deployment.";

        ara::core::Promise<TOutput> promise{};
        promise.SetError(ComErrc::kServiceNotAvailable);
        return promise.get_future();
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
    using ComErrc    = ara::com::ComErrc;

public:

    /**
     * @brief Main implementation of the AUTOSAR method call API.
     *
     * @return ara::core::Future<TOutput> A future returned to the user to get the method call result.
     */
    ara::core::Future<TOutput> operator()() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClient methods are not supported for dds-deployment.";

        ara::core::Promise<TOutput> promise{};
        promise.SetError(ComErrc::kServiceNotAvailable);
        return promise.get_future();
    }
};

} // namespace binding_pipc
} // namespace com

#endif // #ifndef COM_BINDING_DDS_METHODCLIENT_HPP

