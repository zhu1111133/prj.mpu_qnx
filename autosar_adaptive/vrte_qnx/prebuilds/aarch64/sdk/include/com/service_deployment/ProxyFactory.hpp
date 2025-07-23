//===============================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2022-2024, Robert Bosch GmbH/ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

#ifndef COM_SERVICE_DEPLOYMENT_PROXY_FACTORY_HPP
#define COM_SERVICE_DEPLOYMENT_PROXY_FACTORY_HPP

/******************************************************
                CONFIGURATION INTERFACE
*******************************************************/
#include "config/Service.hpp"

/******************************************************
                FRONT-END CLASSES
*******************************************************/
#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyField.hpp"
#include "ara/com/ProxyMethod.hpp"
#include "ara/runtime.h"

/******************************************************
                IOX BINDING CLASSES
*******************************************************/
#include "binding_pipc/EventSubscriberSerialized.hpp"
#include "binding_pipc/FieldSubscriberSerialized.hpp"
#include "binding_pipc/MethodClientFireForget.hpp"
#include "binding_pipc/MethodClientFireForgetSerialized.hpp"
#include "binding_pipc/MethodClientSerialized.hpp"
#include "binding_pipc/S2SEventSubscriber.hpp"
#include "e2e/E2EFactory.hpp"
#include "s2s/s2s_e2e_factory.hpp"
#include "s2s/s2s_validation.hpp"

// Other includes
#include "pipc/sd/Runtime.hpp"
#include "sd/Runtime.hpp"

#include <string>
#include <utility>

namespace com
{
namespace service_deployment
{
// select MethodClientFF serialized or normal (if no method input Args)
namespace method_selector
{
template<bool supportsTlv, typename... TArgs>
struct ProxyMethodFireForgetImplSelector
{
    using MethodFireForgetImpl = binding_pipc::MethodClientFireForgetSerialized<supportsTlv, TArgs...>;
};
template<>
struct ProxyMethodFireForgetImplSelector<false>
{
    using MethodFireForgetImpl = binding_pipc::MethodClientFireForget<void>;
};
} // namespace method_selector

// select correct types based on the binding used
namespace config_selector
{
template<NetworkBindingEnum Binding>
struct ProxySelector
{
};
template<>
struct ProxySelector<NetworkBindingEnum::IMPLICIT>
{
    using RequiredServiceInstance = com::config::implicit::RequiredServiceInstance;
    using EventCfg                = com::config::implicit::Event;
    using MethodCfg               = com::config::implicit::Method;
    using FieldCfg                = com::config::implicit::Field;
};
template<>
struct ProxySelector<NetworkBindingEnum::IPC>
{
    using RequiredServiceInstance = com::config::ipc::RequiredServiceInstance;
    using EventCfg                = com::config::ipc::Event;
    using MethodCfg               = com::config::ipc::Method;
    using FieldCfg                = com::config::ipc::Field;
};
template<>
struct ProxySelector<NetworkBindingEnum::SOME_IP>
{
    using RequiredServiceInstance = com::config::someip::RequiredServiceInstance;
    using EventCfg                = com::config::someip::Event;
    using MethodCfg               = com::config::someip::Method;
    using FieldCfg                = com::config::someip::Field;
};
} // namespace config_selector

/**
 * @brief Proxy Factory class for PIPC bindings.
 *
 * The factory provides an entry method \see createObjects(...) for a templated
 * code generation mechanism, which creates all implementation objects for Events, Fields and Methods
 * of a Proxy.
 * We use parameter pack unrolling to distinguish between the different objects.
 * For each object to be generated, there exists a specific function overload,
 * which calls a corresponding object-specific create method.
 */
template<NetworkBindingEnum Binding>
class ProxyFactory
{
    // Front-End classes
    template<typename T>
    using Event = ara::com::ProxyEvent<T>;
    template<typename... TArgs>
    using MethodFireForget = ara::com::ProxyMethodFireForget<TArgs...>;
    template<typename TMethodOutput, typename... TArgs>
    using Method = ara::com::ProxyMethod<TMethodOutput, TArgs...>;

    // switch to this implementation later
    // template<typename T, bool hasGetter, bool hasSetter, bool hasNotifier>
    // using Field = ara::com::ProxyField<T, hasGetter, hasSetter, hasNotifier>;
    template<typename T>
    using Field = ara::com::ProxyField<T>;

    // Binding classes
    // TODO: How to configure the overall max value for this?
    template<typename T>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using EventSerializedImpl = binding_pipc::EventSubscriberSerialized<10U, T>;
    template<typename T>
    using S2SEventImpl = binding_pipc::S2SEventSubscriber<10U, T>;
    template<typename TOutput, typename... TArgs>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using MethodImpl = binding_pipc::MethodClientSerialized<false, TOutput, TArgs...>;
    template<typename TOutput, typename... TArgs>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using MethodTlvImpl = binding_pipc::MethodClientSerialized<true, TOutput, TArgs...>;
    template<typename... TArgs>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using MethodFireForgetImpl =
        typename method_selector::ProxyMethodFireForgetImplSelector<false, TArgs...>::MethodFireForgetImpl;
    template<typename... TArgs>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using MethodFireForgetTlvImpl =
        typename method_selector::ProxyMethodFireForgetImplSelector<true, TArgs...>::MethodFireForgetImpl;
    template<typename T>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in a single place for ease of readability and maintainability
    using FieldImpl = binding_pipc::FieldSubscriberSerialized<10U, T>;

    // Serializers
    template<typename T>
    using IDeserializer = com::serializer::IDeserializer<T>;
    template<typename T>
    using IS2SDeserializer = com::serializer::IS2SDeserializer<T>;
    template<size_t N, typename... Types>
    using Asc = com::serializer::ArgumentSerializerCarrier<N, Types...>;

    // E2E
    using IE2EProtector = com::e2e::IE2EProtector;
    using IE2EChecker   = com::e2e::IE2EChecker;

    // Other classes
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    using RequiredServiceInstance = typename config_selector::ProxySelector<Binding>::RequiredServiceInstance;
    using EventCfg                = typename config_selector::ProxySelector<Binding>::EventCfg;
    using MethodCfg               = typename config_selector::ProxySelector<Binding>::MethodCfg;
    using FieldCfg                = typename config_selector::ProxySelector<Binding>::FieldCfg;

public:
    /** @brief Constructor, which takes the configuration object */
    // RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Size of ProvidedServiceInstance depends on template parameter", true)
    ProxyFactory(const RequiredServiceInstance& instance)
        : instance_(instance), context_{com::config::Service::GetDeploymentContext(instance)}
    {
    }

    /** @brief Creates the Event object - Ipc and implicit. */
    // RULECHECKER_comment(1, 5, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename Type, typename E = EventCfg, typename = com::config::EnableIfIpcEvent<E>>
    void createObject(Event<Type>& event,
                      const char* const name,
                      UniquePtr<com::serializer::IDeserializer<Type>> deserializer,
                      std::function<UniquePtr<IS2SDeserializer<Type>>(InstanceId)>)
    {
        // Create the event
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto eventConfig{com::config::Service::GetEvent<EventCfg>(instance_.deployment()->events(), name)};
        auto e2eChecker{com::e2e::getEventE2EChecker(instance_, *eventConfig)};
        event.pImpl = std::make_unique<EventSerializedImpl<Type>>(context_,
                                                                  *eventConfig,
                                                                  std::move(deserializer),
                                                                  std::move(e2eChecker));
    }

    /** @brief Creates the Event object - Someip. */
    // RULECHECKER_comment(1, 5, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename Type, typename E = EventCfg, typename = com::config::EnableIfNotIpcEvent<E>, typename = E>
    void createObject(Event<Type>& event,
                      const char* const name,
                      UniquePtr<com::serializer::IDeserializer<Type>> deserializer,
                      std::function<UniquePtr<IS2SDeserializer<Type>>(InstanceId)> getS2SEventDeserializer)
    {
        // Create the event
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto eventConfig{com::config::Service::GetEvent<EventCfg>(instance_.deployment()->events(), name)};
        if (eventConfig->signalBased())
        {
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            auto s2sEventConfig{com::s2s::getAndValidateEventConfig(*instance_.signalTriggeringToEventMap(), name)};
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            std::vector<com::s2s::S2SE2ECheckerConfig> checkers = std::move(
                com::s2s::getCheckers(*instance_.signalTriggeringToEventMap(), name));
            event.pImpl = std::make_unique<S2SEventImpl<Type>>(context_,
                                                               *eventConfig,
                                                               getS2SEventDeserializer(context_.instanceId),
                                                               std::move(s2sEventConfig),
                                                               std::move(checkers));
        }
        else
        {
            auto e2eChecker{com::e2e::getEventE2EChecker(instance_, *eventConfig)};
            event.pImpl = std::make_unique<EventSerializedImpl<Type>>(context_,
                                                                      *eventConfig,
                                                                      std::move(deserializer),
                                                                      std::move(e2eChecker));
        }
    }

    /** @brief Creates the Method object - with input. */
    // RULECHECKER_comment(1, 6, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename TMethodOutput, typename... TMethodArgs>
    void createObject(Method<TMethodOutput, TMethodArgs...>& method,
                       const char* const name,
                       UniquePtr<Asc<sizeof...(TMethodArgs), TMethodArgs...>>&& asc,
                       UniquePtr<IDeserializer<TMethodOutput>>&& outputDeserializer,
                       std::function<ara::core::ErrorCode(uint64_t, uint32_t)> resolveAppErrorCode,
                       bool hasTlv = false)
    {
        // Create the method
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        auto e2eProtector{com::e2e::getMethodE2EProtector(instance_, *methodConfig)};
        auto e2eChecker{com::e2e::getMethodE2EChecker(instance_, *methodConfig)};
        if (!hasTlv)
        {
            method.pImpl = std::make_unique<MethodImpl<TMethodOutput, TMethodArgs...>>(context_,
                                                                                       *methodConfig,
                                                                                       std::move(asc),
                                                                                       std::move(e2eProtector),
                                                                                       std::move(outputDeserializer),
                                                                                       std::move(e2eChecker),
                                                                                       resolveAppErrorCode);
        }
        else
        {
            method.pImpl = std::make_unique<MethodTlvImpl<TMethodOutput, TMethodArgs...>>(context_,
                                                                                          *methodConfig,
                                                                                          std::move(asc),
                                                                                          std::move(e2eProtector),
                                                                                          std::move(outputDeserializer),
                                                                                          std::move(e2eChecker),
                                                                                          resolveAppErrorCode);
        }
    }
    /** @brief Creates the Method object - without input. */
    // RULECHECKER_comment(1, 5, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename TMethodOutput>
    void createObject(Method<TMethodOutput>& method,
                      const char* const name,
                      UniquePtr<IDeserializer<TMethodOutput>>&& outputDeserializer,
                      std::function<ara::core::ErrorCode(uint64_t, uint32_t)> resolveAppErrorCode)
    {
        // Create the method
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        auto e2eProtector{com::e2e::getMethodE2EProtector(instance_, *methodConfig)};
        auto e2eChecker{com::e2e::getMethodE2EChecker(instance_, *methodConfig)};
        method.pImpl = std::make_unique<MethodImpl<TMethodOutput>>(context_,
                                                                   *methodConfig,
                                                                   std::move(e2eProtector),
                                                                   std::move(outputDeserializer),
                                                                   std::move(e2eChecker),
                                                                   resolveAppErrorCode);
    }

    /** @brief Creates the Method Fire & Forget object - with input. */
    // RULECHECKER_comment(1, 5, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename... TMethodArgs, typename... TArgs>
    void createObject(MethodFireForget<TMethodArgs...>& method,
                       const char* const name,
                       UniquePtr<Asc<sizeof...(TMethodArgs), TMethodArgs...>>&& asc,
                       bool hasTlv = false)
    {
        // Create the method
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        auto e2eProtector{com::e2e::getMethodE2EProtector(instance_, *methodConfig)};
        if (!hasTlv)
        {
            method.pImpl = std::make_unique<MethodFireForgetImpl<TMethodArgs...>>(context_,
                                                                                  *methodConfig,
                                                                                  std::move(asc),
                                                                                  std::move(e2eProtector));
        }
        else
        {
            method.pImpl = std::make_unique<MethodFireForgetTlvImpl<TMethodArgs...>>(context_,
                                                                                     *methodConfig,
                                                                                     std::move(asc),
                                                                                     std::move(e2eProtector));
        }
    }

    /** @brief Creates the Method Fire & Forget object - without input. */
    void createObject(MethodFireForget<>& method, const char* const name)
    {
        // Create the method
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        auto e2eProtector{com::e2e::getMethodE2EProtector(instance_, *methodConfig)};
        method.pImpl = std::make_unique<MethodFireForgetImpl<>>(context_, *methodConfig, std::move(e2eProtector));
    }

    /** @brief Creates the Field object. */
    // RULECHECKER_comment(1, 7, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    template<typename T>
    void createObject(Field<T>& field,
                      const char* const name,
                      UniquePtr<IDeserializer<T>>&& eventDeserializer,
                      UniquePtr<IDeserializer<T>>&& getterOutputDeserializer,
                      UniquePtr<IDeserializer<T>>&& setterOutputDeserializer,
                      UniquePtr<Asc<1, T>>&& setterAsc)
    {
        // Create the field
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto fieldConfig{com::config::Service::GetField<FieldCfg>(instance_.deployment()->fields(), name)};
        UniquePtr<e2e::IE2EChecker> notifierChecker;
        UniquePtr<e2e::IE2EChecker> getterChecker;
        UniquePtr<e2e::IE2EProtector> getterProtector;
        UniquePtr<e2e::IE2EChecker> setterChecker;
        UniquePtr<e2e::IE2EProtector> setterProtector;
        if (fieldConfig->hasNotifier())
        {
            notifierChecker = com::e2e::getEventE2EChecker(instance_, *fieldConfig->notifier());
        }
        if (fieldConfig->hasGetter())
        {
            getterChecker   = com::e2e::getMethodE2EChecker(instance_, *fieldConfig->getter());
            getterProtector = com::e2e::getMethodE2EProtector(instance_, *fieldConfig->getter());
        }
        if (fieldConfig->hasSetter())
        {
            setterChecker   = com::e2e::getMethodE2EChecker(instance_, *fieldConfig->setter());
            setterProtector = com::e2e::getMethodE2EProtector(instance_, *fieldConfig->setter());
        }
        field.pImpl = std::make_unique<FieldImpl<T>>(context_,
                                                     *fieldConfig,
                                                     std::move(eventDeserializer),
                                                     std::move(notifierChecker),
                                                     std::move(getterOutputDeserializer),
                                                     std::move(setterOutputDeserializer),
                                                     std::move(setterAsc),
                                                     std::move(getterProtector),
                                                     std::move(getterChecker),
                                                     std::move(setterProtector),
                                                     std::move(setterChecker));
    }

private:
    /** @brief The required service instance's config. */
    const RequiredServiceInstance& instance_;
    /** @brief Deployment context (buffered due to frequent access). */
    const config::DeploymentContext context_;
};
} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_PROXY_FACTORY_HPP
