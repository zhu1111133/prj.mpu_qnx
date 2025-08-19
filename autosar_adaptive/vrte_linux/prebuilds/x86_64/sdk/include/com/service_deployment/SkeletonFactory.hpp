//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      SkeletonFactory.hpp
/// @brief     Implementation of a Factory for Skeleton objects
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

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
#include "binding_pipc/EventPublisher.hpp"
#include "binding_pipc/EventPublisherSerialized.hpp"
#include "binding_pipc/FieldPublisherSerialized.hpp"
#include "binding_pipc/MethodServerFireForget.hpp"
#include "binding_pipc/MethodServerFireForgetSerialized.hpp"
#include "binding_pipc/MethodServerSerialized.hpp"
#include "binding_pipc/S2SEventPublisher.hpp"

// Other includes
#include "sd/Runtime.hpp"

#include <string>
#include <utility>

namespace com
{
namespace service_deployment
{
/**
 * @brief Skeleton Factory class
 *
 * The factory provides provides an entry method \see createObjects(...) for a templated
 * code generation mechanism, which creates all implementation objects for Events, Fields and Methods
 * of a Skeleton.
 * We use parameter pack unrolling to distinguish between the different objects.
 * For each object to be generated, there exists a specific function overload,
 * which calls a corresponding object-specific create method.
 */
template<ara::com::NetworkBindingEnum NetworkBinding>
class SkeletonFactory;
// select MethodServerFF serialized or normal (if no method input Args)
namespace method_selector
{
template<typename... TArgs>
struct SkeletonMethodFireForgetImplSelector
{
    using MethodFireForgetImpl = binding_pipc::MethodServerFireForgetSerialized<TArgs...>;
};
template<>
struct SkeletonMethodFireForgetImplSelector<>
{
    using MethodFireForgetImpl = binding_pipc::MethodServerFireForget<>;
};
} // namespace method_selector

template<>
class SkeletonFactory<ara::com::NetworkBindingEnum::SOME_IP>
{
    // Front-End classes
    template<typename T>
    using Event = ara::com::SkeletonEvent<T>;
    template<typename T>
    using S2SEventImpl = binding_pipc::S2SEventPublisher<1U, T>;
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
    using EventSerializedImpl = binding_pipc::EventPublisherSerialized<1U, T>;
    template<typename TOutput, typename... TArgs>
    using MethodImpl = binding_pipc::MethodServerSerialized<TOutput, TArgs...>;
    template<typename... TArgs>
    using MethodFireForgetImpl =
        typename method_selector::SkeletonMethodFireForgetImplSelector<TArgs...>::MethodFireForgetImpl;
    template<typename T>
    using FieldImpl = binding_pipc::FieldPublisherSerialized<T>;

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

public:
    /** @brief Constructor, which takes the configuration object. */
    SkeletonFactory(const config::someip::ProvidedServiceInstance& instance,
                    const config::someip::DeploymentContext& context)
        : instance_(instance), context_(context)
    {
        processName = pipc::sd::Runtime::GetInstance().getProcessId();
        if (!processName.empty() && processName.front() == '/')
        {
            processName = processName.substr(1U);
        }
    }

    /**
     * @brief Function to create the impl objects of a Skeleton.
     *
     * The methods createObjects(...) takes a parameter pack with objects to
     * be created and provides one overload for each kind of impl object
     * that needs to be constructed.
     * This function is the 'tail function' for the end of the parameter pack.
     */
    inline void createObjects()
    {
    }

    /** @brief Parameter unrolling specialization for an Event. */
    template<typename Type, typename... TArgs>
    void createObjects(Event<Type>& event,
                       const char* const name,
                       UniquePtr<com::serializer::ISerializer<Type>> serializer,
                       IE2EProtector* (*getProtector)(uint16_t instanceId, const ara::core::String& eventName),
                       TArgs&&... args)
    {
        // Create the event
        const auto eventConfig = instance_.serviceInterface->getEvent(name);

        event.pImpl = std::make_unique<EventSerializedImpl<Type>>(context_,
                                                                  eventConfig,
                                                                  std::move(serializer),
                                                                  UniquePtr<IE2EProtector>(
                                                                      getProtector(context_.instanceId, name)));

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a S2S Event. */
    template<typename Type, typename... TArgs>
    void createObjects(Event<Type>& event,
                       const char* const name,
                       UniquePtr<IS2SSerializer<Type>> (*getS2SEventSerializer)(uint16_t instanceId),
                       com::s2s::S2SEventConfig (*getS2SEventConfig)(uint16_t instanceId, const uint32_t eventId),
                       std::vector<com::s2s::S2SE2EProtectorConfig> (*getS2SE2EProtectorConfigs)(uint16_t instanceId,
                                                                                                 const uint32_t eventId),
                       TArgs&&... args)
    {
        // Create the event
        const auto eventConfig = instance_.serviceInterface->getEvent(name);
        event.pImpl            = std::make_unique<S2SEventImpl<Type>>(context_,
                                                           eventConfig,
                                                           getS2SEventConfig(context_.instanceId, eventConfig.eventId),
                                                           getS2SEventSerializer(context_.instanceId),
                                                           getS2SE2EProtectorConfigs(context_.instanceId,
                                                                                     eventConfig.eventId));

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Method with serialized input. */
    template<typename TMethodOutput, typename... TMethodArgs, typename... TArgs>
    void createObjects(Method<TMethodOutput, TMethodArgs...>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       UniquePtr<ADC<sizeof...(TMethodArgs), TMethodArgs...>>&& adc,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       UniquePtr<ISerializer<TMethodOutput>>&& outputSerializer,
                       IE2EProtector* (*getMethodProtector)(uint16_t instanceId,
                                                            const ara::core::String& methodName,
                                                            const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodImpl<TMethodOutput, TMethodArgs...>>(
            context_,
            methodConfig,
            methodQueue,
            std::move(adc),
            UniquePtr<IE2EChecker>(getMethodChecker(context_.instanceId, name, processName)),
            std::move(outputSerializer),
            UniquePtr<IE2EProtector>(getMethodProtector(context_.instanceId, name, processName)));

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Method with no input. */
    template<typename TMethodOutput, typename... TArgs>
    void createObjects(Method<TMethodOutput>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       UniquePtr<ISerializer<TMethodOutput>>&& outputSerializer,
                       IE2EProtector* (*getMethodProtector)(uint16_t instanceId,
                                                            const ara::core::String& methodName,
                                                            const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodImpl<TMethodOutput>>(
            context_,
            methodConfig,
            methodQueue,
            UniquePtr<IE2EChecker>(getMethodChecker(context_.instanceId, name, processName)),
            std::move(outputSerializer),
            UniquePtr<IE2EProtector>(getMethodProtector(context_.instanceId, name, processName)));

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Fire & Forget Method with input. */
    template<typename... TMethodArgs, typename... TArgs>
    void createObjects(MethodFireForget<TMethodArgs...>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       UniquePtr<ADC<sizeof...(TMethodArgs), TMethodArgs...>>&& adc,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodFireForgetImpl<TMethodArgs...>>(context_,
                                                                              methodConfig,
                                                                              methodQueue,
                                                                              std::move(adc),
                                                                              UniquePtr<IE2EChecker>(
                                                                                  getMethodChecker(context_.instanceId,
                                                                                                   name,
                                                                                                   processName)));
        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    // /** @brief Parameter unrolling specialization for Fire & Forget Method without input. */
    template<typename... TMethodArgs, typename... TArgs>
    void createObjects(MethodFireForget<TMethodArgs...>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodFireForgetImpl<>>(context_,
                                                                methodConfig,
                                                                methodQueue,
                                                                UniquePtr<IE2EChecker>(
                                                                    getMethodChecker(context_.instanceId,
                                                                                     name,
                                                                                     processName)));
        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Field with getter or setter. */
    // switch to this implementation later
    // template<typename T, bool hasGetter, bool hasSetter, bool hasNotifier, typename... TArgs>
    // void createObjects(Field<T, hasGetter, hasSetter, hasNotifier>& field,
    template<typename T, typename... TArgs>
    void createObjects(Field<T>& field,
                       const char* const name,
                       UniquePtr<ISerializer<T>>&& eventSerializer,
                       IE2EProtector* (*getProtector)(uint16_t instanceId, const ara::core::String& eventName),
                       UniquePtr<ISerializer<T>>&& getterOutputSerializer,
                       UniquePtr<ISerializer<T>>&& setterOutputSerializer,
                       UniquePtr<ADC<1, T>>&& setterAdc,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       IE2EProtector* (*getMethodProtector)(uint16_t instanceId,
                                                            const ara::core::String& methodName,
                                                            const ara::core::String& processName),
                       binding::MethodQueue& methodQueue,
                       TArgs&&... args)
    {
        // Create the field
        const auto fieldConfig = instance_.serviceInterface->getField(name);
        UniquePtr<e2e::IE2EChecker> getterChecker;
        UniquePtr<e2e::IE2EProtector> getterProtector;
        UniquePtr<e2e::IE2EChecker> setterChecker;
        UniquePtr<e2e::IE2EProtector> setterProtector;
        if (fieldConfig.getter.methodName != nullptr)
        {
            getterChecker.reset(getMethodChecker(context_.instanceId, fieldConfig.getter.methodName, processName));
            getterProtector.reset(getMethodProtector(context_.instanceId, fieldConfig.getter.methodName, processName));
        }
        if (fieldConfig.setter.methodName != nullptr)
        {
            setterChecker.reset(getMethodChecker(context_.instanceId, fieldConfig.setter.methodName, processName));
            setterProtector.reset(getMethodProtector(context_.instanceId, fieldConfig.setter.methodName, processName));
        }
        field.pImpl.reset(new FieldImpl<T>{context_,
                                           fieldConfig,
                                           std::move(eventSerializer),
                                           UniquePtr<IE2EProtector>(getProtector(context_.instanceId, name)),
                                           std::move(getterOutputSerializer),
                                           std::move(setterOutputSerializer),
                                           std::move(setterAdc),
                                           std::move(getterChecker),
                                           std::move(getterProtector),
                                           std::move(setterChecker),
                                           std::move(setterProtector),
                                           methodQueue});

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Field without getter and setter, just a notifier. */
    // switch to this implementation later
    // template<typename T, bool hasGetter, bool hasSetter, bool hasNotifier, typename... TArgs>
    // void createObjects(Field<T, hasGetter, hasSetter, hasNotifier>& field,
    template<typename T, typename... TArgs>
    void createObjects(Field<T>& field,
                       const char* const name,
                       UniquePtr<ISerializer<T>>&& eventSerializer,
                       IE2EProtector* (*getProtector)(uint16_t instanceId, const ara::core::String& eventName),
                       TArgs&&... args)
    {
        // Create the field
        const auto fieldConfig = instance_.serviceInterface->getField(name);
        field.pImpl.reset(new FieldImpl<T>{context_,
                                           fieldConfig,
                                           std::move(eventSerializer),
                                           UniquePtr<IE2EProtector>(getProtector(context_.instanceId, name))});

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

private:
    /** @brief The provided service instance's config. */
    const config::someip::ProvidedServiceInstance& instance_;
    /** @brief Deployment context (buffered due to frequent access). */
    const config::someip::DeploymentContext context_; ///< Deployment context (buffered due to frequent access)
    /**
     * @brief Name of the process.
     *
     * @todo
     * The name is currently required for getting some process-specific config.
     * Remove it again later.
     */
    ara::core::String processName;
};

/**
 * @brief Skeleton Factory for IPC binding type.
 *
 * This factory creates serialized IPC skeleton objects.
 *
 * TODO: If this is a full copy & paste at the end, we should think about how we merge this.
 */
template<>
class SkeletonFactory<ara::com::NetworkBindingEnum::IPC>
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
    using EventImpl = binding_pipc::EventPublisher<T>;
    template<typename T>
    using EventSerializedImpl = binding_pipc::EventPublisherSerialized<1U, T>;
    template<typename TOutput, typename... TArgs>
    using MethodImpl = binding_pipc::MethodServerSerialized<TOutput, TArgs...>;
    template<typename... TArgs>
    using MethodFireForgetImpl =
        typename method_selector::SkeletonMethodFireForgetImplSelector<TArgs...>::MethodFireForgetImpl;
    template<typename T>
    using FieldImpl = binding_pipc::FieldPublisherSerialized<T>;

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

public:
    /** @brief Constructor, which takes the configuration object */
    SkeletonFactory(const config::ipc::ProvidedServiceInstance& instance, const config::ipc::DeploymentContext& context)
        : instance_(instance), context_(context)
    {
        processName = pipc::sd::Runtime::GetInstance().getProcessId();
        if (!processName.empty() && processName.front() == '/')
        {
            processName = processName.substr(1U);
        }
    }

    /**
     * @brief Function to create the impl objects of a Skeleton.
     *
     * The methods createObjects(...) takes a parameter pack with objects to
     * be created and provides one overload for each kind of impl object
     * that needs to be constructed.
     * This function is the 'tail function' for the end of the parameter pack.
     */
    inline void createObjects()
    {
    }

    /** @brief Parameter unrolling specialization for creating an Event. */
    template<typename Type, typename... TArgs>
    void createObjects(Event<Type>& event,
                       const char* const name,
                       UniquePtr<com::serializer::ISerializer<Type>> serializer,
                       IE2EProtector* (*getProtector)(uint16_t instanceId, const ara::core::String& eventName),
                       TArgs&&... args)
    {
        // Create the event
        const auto eventConfig = instance_.serviceInterface->getEvent(name);

        if (eventConfig.useSerialization)
        {
            event.pImpl = std::make_unique<EventSerializedImpl<Type>>(context_,
                                                                      eventConfig,
                                                                      std::move(serializer),
                                                                      UniquePtr<IE2EProtector>(
                                                                          getProtector(static_cast<uint16_t>(
                                                                                           context_.instanceId),
                                                                                       name)));
        }
        else
        {
            event.pImpl = std::make_unique<EventImpl<Type>>(context_, eventConfig);
        }

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    template<typename Type, typename... TArgs>
    void createObjects(Event<Type>&,
                       const char* const,
                       UniquePtr<IS2SSerializer<Type>> (*)(uint16_t instanceId),
                       com::s2s::S2SEventConfig (*)(uint16_t instanceId, const uint32_t eventId),
                       std::vector<com::s2s::S2SE2EProtectorConfig> (*)(uint16_t instanceId, const uint32_t eventId),
                       TArgs&&... args)
    {
        // We cannot have s2s events with ipc configuration.
        // This function is here to not have compiler errors

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Method with serialized input. */
    template<typename TMethodOutput, typename... TMethodArgs, typename... TArgs>
    void createObjects(Method<TMethodOutput, TMethodArgs...>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       UniquePtr<ADC<sizeof...(TMethodArgs), TMethodArgs...>>&& adc,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       UniquePtr<ISerializer<TMethodOutput>>&& outputSerializer,
                       IE2EProtector* (*getMethodProtector)(uint16_t instanceId,
                                                            const ara::core::String& methodName,
                                                            const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodImpl<TMethodOutput, TMethodArgs...>>(
            context_,
            methodConfig,
            methodQueue,
            std::move(adc),
            UniquePtr<IE2EChecker>(getMethodChecker(static_cast<uint16_t>(context_.instanceId), name, processName)),
            std::move(outputSerializer),
            UniquePtr<IE2EProtector>(getMethodProtector(static_cast<uint16_t>(context_.instanceId), name, processName)));

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Method with no input. */
    template<typename TMethodOutput, typename... TArgs>
    void createObjects(Method<TMethodOutput>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       UniquePtr<ISerializer<TMethodOutput>>&& outputSerializer,
                       IE2EProtector* (*getMethodProtector)(uint16_t instanceId,
                                                            const ara::core::String& methodName,
                                                            const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodImpl<TMethodOutput>>(
            context_,
            methodConfig,
            methodQueue,
            UniquePtr<IE2EChecker>(getMethodChecker(static_cast<uint16_t>(context_.instanceId), name, processName)),
            std::move(outputSerializer),
            UniquePtr<IE2EProtector>(getMethodProtector(static_cast<uint16_t>(context_.instanceId), name, processName)));

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a serialized Fire & Forget Method. */
    template<typename... TMethodArgs, typename... TArgs>
    void createObjects(MethodFireForget<TMethodArgs...>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       UniquePtr<ADC<sizeof...(TMethodArgs), TMethodArgs...>>&& adc,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodFireForgetImpl<TMethodArgs...>>(
            context_,
            methodConfig,
            methodQueue,
            std::move(adc),
            UniquePtr<IE2EChecker>(getMethodChecker(static_cast<uint16_t>(context_.instanceId), name, processName)));
        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for Fire & Forget Method. */
    template<typename... TMethodArgs, typename... TArgs>
    void createObjects(MethodFireForget<TMethodArgs...>& method,
                       const char* const name,
                       binding::MethodQueue& methodQueue,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       TArgs&&... args)
    {
        // Create the method
        const auto methodConfig = instance_.serviceInterface->getMethod(name);
        method.pImpl            = std::make_unique<MethodFireForgetImpl<>>(
            context_,
            methodConfig,
            methodQueue,
            UniquePtr<IE2EChecker>(getMethodChecker(static_cast<uint16_t>(context_.instanceId), name, processName)));
        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Field with getter and setter. */
    // switch to this implementation later
    // template<typename T, bool hasGetter, bool hasSetter, bool hasNotifier, typename... TArgs>
    // void createObjects(Field<T, hasGetter, hasSetter, hasNotifier>& field,
    template<typename T, typename... TArgs>
    void createObjects(Field<T>& field,
                       const char* const name,
                       UniquePtr<ISerializer<T>>&& eventSerializer,
                       IE2EProtector* (*getProtector)(uint16_t instanceId, const ara::core::String& eventName),
                       UniquePtr<ISerializer<T>>&& getterOutputSerializer,
                       UniquePtr<ISerializer<T>>&& setterOutputSerializer,
                       UniquePtr<ADC<1, T>>&& setterAdc,
                       IE2EChecker* (*getMethodChecker)(uint16_t instanceId,
                                                        const ara::core::String& methodName,
                                                        const ara::core::String& processName),
                       IE2EProtector* (*getMethodProtector)(uint16_t instanceId,
                                                            const ara::core::String& methodName,
                                                            const ara::core::String& processName),
                       binding::MethodQueue& methodQueue,
                       TArgs&&... args)
    {
        // Create the field
        const auto fieldConfig = instance_.serviceInterface->getField(name);
        UniquePtr<e2e::IE2EChecker> getterChecker;
        UniquePtr<e2e::IE2EProtector> getterProtector;
        UniquePtr<e2e::IE2EChecker> setterChecker;
        UniquePtr<e2e::IE2EProtector> setterProtector;
        if (fieldConfig.getter.methodName != nullptr)
        {
            getterChecker.reset(getMethodChecker(static_cast<uint16_t>(context_.instanceId),
                                                 fieldConfig.getter.methodName,
                                                 processName));
            getterProtector.reset(getMethodProtector(static_cast<uint16_t>(context_.instanceId),
                                                     fieldConfig.getter.methodName,
                                                     processName));
        }
        if (fieldConfig.setter.methodName != nullptr)
        {
            setterChecker.reset(getMethodChecker(static_cast<uint16_t>(context_.instanceId),
                                                 fieldConfig.setter.methodName,
                                                 processName));
            setterProtector.reset(getMethodProtector(static_cast<uint16_t>(context_.instanceId),
                                                     fieldConfig.setter.methodName,
                                                     processName));
        }
        field.pImpl.reset(
            new FieldImpl<T>{context_,
                             fieldConfig,
                             std::move(eventSerializer),
                             UniquePtr<IE2EProtector>(getProtector(static_cast<uint16_t>(context_.instanceId), name)),
                             std::move(getterOutputSerializer),
                             std::move(setterOutputSerializer),
                             std::move(setterAdc),
                             std::move(getterChecker),
                             std::move(getterProtector),
                             std::move(setterChecker),
                             std::move(setterProtector),
                             methodQueue});

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

    /** @brief Parameter unrolling specialization for a Field without getter and setter, just a notifier. */
    // switch to this implementation later
    // template<typename T, bool hasGetter, bool hasSetter, bool hasNotifier, typename... TArgs>
    // void createObjects(Field<T, hasGetter, hasSetter, hasNotifier>& field,
    template<typename T, typename... TArgs>
    void createObjects(Field<T>& field,
                       const char* const name,
                       UniquePtr<ISerializer<T>>&& eventSerializer,
                       IE2EProtector* (*getProtector)(uint16_t instanceId, const ara::core::String& eventName),
                       TArgs&&... args)
    {
        // Create the field
        const auto fieldConfig = instance_.serviceInterface->getField(name);
        field.pImpl.reset(
            new FieldImpl<T>{context_,
                             fieldConfig,
                             std::move(eventSerializer),
                             UniquePtr<IE2EProtector>(getProtector(static_cast<uint16_t>(context_.instanceId), name))});

        // Get to the next object...
        createObjects(std::forward<TArgs>(args)...);
    }

private:
    /** @brief The provided service instance's config. */
    const config::ipc::ProvidedServiceInstance& instance_;
    /** @brief Deployment context (buffered due to frequent access). */
    const config::ipc::DeploymentContext context_; ///< Deployment context (buffered due to frequent access)
    /**
     * @brief Name of the process.
     *
     * @todo
     * The name is currently required for getting some process-specific config.
     * Remove it again later.
     */
    ara::core::String processName;
};

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_SKELETON_FACTORY_HPP
