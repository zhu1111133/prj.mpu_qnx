//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SERVICE_DEPLOYMENT_SKELETON_FACTORY_HPP
#define COM_SERVICE_DEPLOYMENT_SKELETON_FACTORY_HPP

/******************************************************
                CONFIGURATION INTERFACE
*******************************************************/
#include "config/Service.hpp"

/******************************************************
                FRONT-END CLASSES
*******************************************************/
#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonField.hpp"
#include "ara/com/SkeletonMethod.hpp"
#include "ara/runtime.h"

/******************************************************
                PIPC BINDING CLASSES
*******************************************************/
#include "binding_pipc/EventPublisherSerialized.hpp"
#include "binding_pipc/FieldPublisherSerialized.hpp"
#include "binding_pipc/MethodServerFireForget.hpp"
#include "binding_pipc/MethodServerFireForgetSerialized.hpp"
#include "binding_pipc/MethodServerSerialized.hpp"
#include "binding_pipc/S2SEventPublisher.hpp"
#include "e2e/E2EFactory.hpp"
#include "s2s/s2s_e2e_factory.hpp"
#include "s2s/s2s_validation.hpp"

// Other includes
#include "sd/Runtime.hpp"

#include <string>
#include <utility>

namespace com
{
namespace service_deployment
{
// select MethodServerFF serialized or normal (if no method input Args)
namespace method_selector
{
template<typename TMethodQueue, typename... TArgs>
struct SkeletonMethodFireForgetImplSelector
{
    using MethodFireForgetImpl =
        typename std::conditional<(sizeof...(TArgs) > 0UL),
                                  binding_pipc::MethodServerFireForgetSerialized<TMethodQueue, TArgs...>,
                                  binding_pipc::MethodServerFireForget<TMethodQueue>>::type;
};
} // namespace method_selector

// select correct types based on the binding used
namespace config_selector
{
template<NetworkBindingEnum Binding>
struct SkeletonSelector
{
};
template<>
struct SkeletonSelector<NetworkBindingEnum::IMPLICIT>
{
    using ProvidedServiceInstance = com::config::implicit::ProvidedServiceInstance;
    using EventCfg                = com::config::implicit::Event;
    using MethodCfg               = com::config::implicit::Method;
    using FieldCfg                = com::config::implicit::Field;
};
template<>
struct SkeletonSelector<NetworkBindingEnum::IPC>
{
    using ProvidedServiceInstance = com::config::ipc::ProvidedServiceInstance;
    using EventCfg                = com::config::ipc::Event;
    using MethodCfg               = com::config::ipc::Method;
    using FieldCfg                = com::config::ipc::Field;
};
template<>
struct SkeletonSelector<NetworkBindingEnum::SOME_IP>
{
    using ProvidedServiceInstance = com::config::someip::ProvidedServiceInstance;
    using EventCfg                = com::config::someip::Event;
    using MethodCfg               = com::config::someip::Method;
    using FieldCfg                = com::config::someip::Field;
};
} // namespace config_selector

/**
 * @brief Skeleton Factory class
 *
 * The factory provides an entry method \see createObjects(...) for a templated
 * code generation mechanism, which creates all implementation objects for Events, Fields and Methods
 * of a Skeleton.
 * We use parameter pack unrolling to distinguish between the different objects.
 * For each object to be generated, there exists a specific function overload,
 * which calls a corresponding object-specific create method.
 */
template<NetworkBindingEnum Binding>
class SkeletonFactory
{
    // Front-End classes
    template<typename T>
    using Event = ara::com::SkeletonEvent<T>;
    template<typename... TArgs>
    using MethodFireForget = ara::com::SkeletonMethodFireForget<TArgs...>;
    template<typename TMethodOutput, typename... TArgs>
    using Method = ara::com::SkeletonMethod<TMethodOutput, TArgs...>;
    // switch to this implementation later
    // template<typename T, bool hasGetter, bool hasSetter, bool hasNotifier>
    // using Field = ara::com::SkeletonField<T, hasGetter, hasSetter, hasNotifier>;
    template<typename T>
    using Field = ara::com::SkeletonField<T>;

    // Binding classes
    template<typename T>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using EventSerializedImpl = binding_pipc::EventPublisherSerialized<1U, T>;
    template<typename T>
    using S2SEventImpl = binding_pipc::S2SEventPublisher<1U, T>;
    template<typename TMethodQueue, typename TOutput, typename... TArgs>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using MethodImpl = binding_pipc::MethodServerSerialized<TMethodQueue, TOutput, TArgs...>;
    template<typename TMethodQueue, typename... TArgs>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using MethodFireForgetImpl =
        typename method_selector::SkeletonMethodFireForgetImplSelector<TMethodQueue, TArgs...>::MethodFireForgetImpl;
    template<typename T>
    // coverity[autosar_cpp14_m3_4_1_violation] Used in two places for ease of readability and maintainability
    using FieldImpl = binding_pipc::FieldPublisherSerialized<1U, T>;

    // Serializers
    template<typename T>
    using ISerializer = com::serializer::ISerializer<T>;
    template<typename T>
    using IS2SSerializer = com::serializer::IS2SSerializer<T>;
    template<size_t N, typename... Types>
    using ADC = com::serializer::ArgumentDeserializerCarrier<N, Types...>;

    // E2E
    using IE2EProtector = com::e2e::IE2EProtector;
    using IE2EChecker   = com::e2e::IE2EChecker;

    // Other classes
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    using ProvidedServiceInstance = typename config_selector::SkeletonSelector<Binding>::ProvidedServiceInstance;
    using EventCfg                = typename config_selector::SkeletonSelector<Binding>::EventCfg;
    using MethodCfg               = typename config_selector::SkeletonSelector<Binding>::MethodCfg;
    using FieldCfg                = typename config_selector::SkeletonSelector<Binding>::FieldCfg;

public:
    /** @brief Constructor, which takes the configuration object. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Size of ProvidedServiceInstance depends on template parameter", true) */
    // clang-format on
    SkeletonFactory(const ProvidedServiceInstance& instance)
        : instance_(instance), context_{com::config::Service::GetDeploymentContext(instance)}
    {
    }

    /** @brief Creates the Event object - Ipc and implicit. */
    // clang-format off
    // RULECHECKER_comment(3, 4, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename Type, typename E = EventCfg, typename = com::config::EnableIfIpcEvent<E>>
    void createObject(Event<Type>& event,
                      const char* const name,
                      UniquePtr<com::serializer::ISerializer<Type>> serializer,
                      std::function<UniquePtr<IS2SSerializer<Type>>(InstanceId)>)
    {
        // Create the event
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto eventConfig{com::config::Service::GetEvent<EventCfg>(instance_.deployment()->events(), name)};
        // clang-format on
        auto e2eProtector{com::e2e::getEventE2EProtector(instance_, *eventConfig)};
        event.pImpl       = std::make_unique<EventSerializedImpl<Type>>(context_,
                                                                  *eventConfig,
                                                                  std::move(serializer),
                                                                  std::move(e2eProtector));
    }

    /** @brief Creates the Event object - Someip. */
    // clang-format off
    // RULECHECKER_comment(3, 4, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename Type, typename E = EventCfg, typename = com::config::EnableIfNotIpcEvent<E>, typename = E>
    void createObject(Event<Type>& event,
                      const char* const name,
                      UniquePtr<com::serializer::ISerializer<Type>> serializer,
                      std::function<UniquePtr<IS2SSerializer<Type>>(InstanceId)> getS2SEventSerializer)
    {
        // Create the event
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto eventConfig{com::config::Service::GetEvent<EventCfg>(instance_.deployment()->events(), name)};
        // clang-forrmat on
        if (eventConfig->signalBased())
        {
            // clang-format off
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            auto s2sEventConfig{com::s2s::getAndValidateEventConfig(*instance_.signalTriggeringToEventMap(), name)};
            // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
            std::vector<com::s2s::S2SE2EProtectorConfig> protectors = std::move(
                com::s2s::getProtectors(*instance_.signalTriggeringToEventMap(), name));
            // clang-format on
            event.pImpl = std::make_unique<S2SEventImpl<Type>>(context_,
                                                               *eventConfig,
                                                               std::move(s2sEventConfig),
                                                               getS2SEventSerializer(context_.instanceId),
                                                               std::move(protectors));
        }
        else
        {
            auto e2eProtector{com::e2e::getEventE2EProtector(instance_, *eventConfig)};
            event.pImpl       = std::make_unique<EventSerializedImpl<Type>>(context_,
                                                                      *eventConfig,
                                                                      std::move(serializer),
                                                                      std::move(e2eProtector));
        }
    }

    /** @brief Creates the Method object - with input. */
    // clang-format off
    // RULECHECKER_comment(3, 6, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename TMethodQueue, typename TMethodOutput, typename... TMethodArgs, typename... TArgs>
    void createObject(Method<TMethodOutput, TMethodArgs...>& method,
                      const char* const name,
                      TMethodQueue& methodQueue,
                      UniquePtr<ADC<sizeof...(TMethodArgs), TMethodArgs...>>&& adc,
                      UniquePtr<ISerializer<TMethodOutput>>&& outputSerializer,
                      std::function<void(ara::core::ErrorCode)> abortIfInvalidErrorCode)
    {
        // Create the method
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        // clang-format on
        auto e2eProtector{com::e2e::getMethodE2EProtector(instance_, *methodConfig)};
        auto e2eChecker{com::e2e::getMethodE2EChecker(instance_, *methodConfig)};
        method.pImpl
            = std::make_unique<MethodImpl<TMethodQueue, TMethodOutput, TMethodArgs...>>(context_,
                                                                                        *methodConfig,
                                                                                        methodQueue,
                                                                                        std::move(adc),
                                                                                        std::move(e2eChecker),
                                                                                        std::move(outputSerializer),
                                                                                        std::move(e2eProtector),
                                                                                        abortIfInvalidErrorCode);
    }

    /** @brief Creates the Method object - without input. */
    // clang-format off
    // RULECHECKER_comment(3, 5, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename TMethodQueue, typename TMethodOutput>
    void createObject(Method<TMethodOutput>& method,
                      const char* const name,
                      TMethodQueue& methodQueue,
                      UniquePtr<ISerializer<TMethodOutput>>&& outputSerializer,
                      std::function<void(ara::core::ErrorCode)> abortIfInvalidErrorCode)
    {
        // Create the method
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        // clang-format on
        auto e2eProtector{com::e2e::getMethodE2EProtector(instance_, *methodConfig)};
        auto e2eChecker{com::e2e::getMethodE2EChecker(instance_, *methodConfig)};
        method.pImpl      = std::make_unique<MethodImpl<TMethodQueue, TMethodOutput>>(context_,
                                                                                 *methodConfig,
                                                                                 methodQueue,
                                                                                 std::move(e2eChecker),
                                                                                 std::move(outputSerializer),
                                                                                 std::move(e2eProtector),
                                                                                 abortIfInvalidErrorCode);
    }
    // clang-format off
    // RULECHECKER_comment(4, 7, check_max_parameters, "Function createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on  
    /** @brief Creates the Method Fire & Forget object - with input. */
    template<typename TMethodQueue, typename... TMethodArgs>
    void createObject(MethodFireForget<TMethodArgs...>& method,
                      const char* const name,
                      TMethodQueue& methodQueue,
                      UniquePtr<ADC<sizeof...(TMethodArgs), TMethodArgs...>>&& adc)
    {
        // Create the method
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        // clang-format on
        auto e2eChecker{com::e2e::getMethodE2EChecker(instance_, *methodConfig)};
        method.pImpl    = std::make_unique<MethodFireForgetImpl<TMethodQueue, TMethodArgs...>>(context_,
                                                                                            *methodConfig,
                                                                                            methodQueue,
                                                                                            std::move(adc),
                                                                                            std::move(e2eChecker));
    }

    /** @brief Creates the Method Fire & Forget object - without input. */
    // clang-format off
    // RULECHECKER_comment(3, 1, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename TMethodQueue, typename... TMethodArgs>
    void createObject(MethodFireForget<TMethodArgs...>& method, const char* const name, TMethodQueue& methodQueue)
    {
        // Create the method
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto methodConfig{com::config::Service::GetMethod<MethodCfg>(instance_.deployment()->methods(), name)};
        // clang-format on
        auto e2eChecker{com::e2e::getMethodE2EChecker(instance_, *methodConfig)};
        method.pImpl    = std::make_unique<MethodFireForgetImpl<TMethodQueue>>(context_,
                                                                            *methodConfig,
                                                                            methodQueue,
                                                                            std::move(e2eChecker));
    }
    // clang-format off
    // RULECHECKER_comment(3, 7, check_max_parameters, "Procedure createObject() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    /** @brief Creates the Field object - which has a getter or a setter. */
    template<typename TMethodQueue, typename T>
    void createObject(Field<T>& field,
                      const char* const name,
                      UniquePtr<ISerializer<T>>&& eventSerializer,
                      UniquePtr<ISerializer<T>>&& getterOutputSerializer,
                      UniquePtr<ISerializer<T>>&& setterOutputSerializer,
                      UniquePtr<ADC<1, T>>&& setterAdc,
                      TMethodQueue& methodQueue)
    {
        // Create the field
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto fieldConfig{com::config::Service::GetField<FieldCfg>(instance_.deployment()->fields(), name)};
        // clang-format on
        UniquePtr<e2e::IE2EProtector> notifierProtector;
        UniquePtr<e2e::IE2EChecker> getterChecker;
        UniquePtr<e2e::IE2EProtector> getterProtector;
        UniquePtr<e2e::IE2EChecker> setterChecker;
        UniquePtr<e2e::IE2EProtector> setterProtector;

        if (fieldConfig->hasNotifier())
        {
            notifierProtector = com::e2e::getEventE2EProtector(instance_, *fieldConfig->notifier());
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
                                                     std::move(eventSerializer),
                                                     std::move(notifierProtector),
                                                     std::move(getterOutputSerializer),
                                                     std::move(setterOutputSerializer),
                                                     std::move(setterAdc),
                                                     std::move(getterChecker),
                                                     std::move(getterProtector),
                                                     std::move(setterChecker),
                                                     std::move(setterProtector),
                                                     methodQueue);
    }

    /** @brief Creates the Field object - which has only a notifier. */
    template<typename T>
    void createObject(Field<T>& field, const char* const name, UniquePtr<ISerializer<T>>&& eventSerializer)
    {
        // Create the field
        // clang-format off
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        const auto fieldConfig{com::config::Service::GetField<FieldCfg>(instance_.deployment()->fields(), name)};
        // coverity[cert_exp34_c_violation] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        // coverity[NULL_RETURNS] This is loaded using flatcfg and can not be nullptr, checked by vrte-fs to have valid configuration
        auto notifierProtector{com::e2e::getEventE2EProtector(instance_, *fieldConfig->notifier())};
        // clang-format on
        field.pImpl = std::make_unique<FieldImpl<T>>(context_,
                                                     *fieldConfig,
                                                     std::move(eventSerializer),
                                                     std::move(notifierProtector));
    }

private:
    /** @brief The provided service instance's config. */
    const ProvidedServiceInstance& instance_;
    /** @brief Deployment context (buffered due to frequent access). */
    const config::DeploymentContext context_;
};
} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_SKELETON_FACTORY_HPP
