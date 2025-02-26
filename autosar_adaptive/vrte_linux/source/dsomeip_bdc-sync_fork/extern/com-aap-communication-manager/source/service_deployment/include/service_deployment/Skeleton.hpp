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
/// @file      Skeleton.hpp
/// @brief     Library part of the skeleton class
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef COM_SERVICE_DEPLOYMENT_SKELETON_HPP
#define COM_SERVICE_DEPLOYMENT_SKELETON_HPP

#include "SkeletonFactory.hpp"
#include "ara/core/abort.h"
#include "binding/MethodQueue.hpp"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace service_deployment
{
using Logger = ::com::utils::Logger;
/**
 * @brief Base class for a Skeleton.
 *
 * This class is the entry point for all generated skeleton classes, which shall inherit from it.
 * It offers an API for skeleton creation and can be extended later to provide other common
 * functions, which AUTOSAR demands (e.g. move semantics).
 *
 * @remark
 * Only one instance id is supported, which is checked by the constructors of this class.
 */
class Skeleton
{
public:
    /** @brief No copy or move operations allowed. */
    Skeleton(const Skeleton& other) = delete;
    Skeleton(Skeleton&& other)      = delete;

    /** @brief Constructor with an instance id. */
    Skeleton(const InstanceIdentifier& instanceIdentifier, MethodCallProcessingMode = MethodCallProcessingMode::kEvent)
        : instanceIdContainer_({instanceIdentifier})
    {
    }

    /** @brief Constructor with an instance specifier for testing. */
    Skeleton(const InstanceSpecifier& instanceSpecifier, MethodCallProcessingMode = MethodCallProcessingMode::kEvent)
    {
        constructSkeletonWithInstanceSpecifier(instanceSpecifier);
    }

    /**
     * @brief Constructor without an instance specifier.
     *
     * This constructor is used for the generated Skeletons to be able to
     * invoke the initialization of instance specifier mappings
     * before calling constructSkeletonWithInstanceSpecifier.
     */
    Skeleton(MethodCallProcessingMode = MethodCallProcessingMode::kEvent)
    {
    }

    /** @brief Constructor with an instance identifier container. */
    Skeleton(const InstanceIdentifierContainer& instanceIdContainer,
             MethodCallProcessingMode = MethodCallProcessingMode::kEvent)
        : instanceIdContainer_(instanceIdContainer)
    {
        checkInstanceIdContainer();
    }

    /** @brief Virtual Destructor. */
    virtual ~Skeleton()
    {
    }

    /** @brief Helper function to create a Skeleton with an Instance Specifier. */
    void constructSkeletonWithInstanceSpecifier(const ara::core::InstanceSpecifier& instanceSpec)
    {
        auto result = ara::com::runtime::ResolveInstanceIDs(instanceSpec);
        if (!result.HasValue())
        {
            throw std::runtime_error("Instance ID could not be found during Skeleton construction.");
        }
        instanceIdContainer_ = result.Value();
        checkInstanceIdContainer();
    }

protected:
    /** @brief Check the used instance id container for validity. */
    void checkInstanceIdContainer()
    {
        if (instanceIdContainer_.size() != 1U)
        {
            throw std::runtime_error("Only one instance id is supported for Skeleton construction.");
        }
    }

    /**
     * @brief Function for instantiating a static config-based skeleton.
     *
     * This function gets the instanceIdContainer, ConfigContainer and the actual events, field and methods
     * from the generated skeleton and creates the required impl objects for the instance id.
     *
     * @remark
     * We need to implement this as a function, it cannot be a constructor!
     * This function modifies objects of the base class, they have to be initialized first.
     */
    template<typename... TArgs>
    void createSkeleton(const config::Service& config, TArgs&&... args)
    {
        auto& instanceIdentifier = instanceIdContainer_[0U];
        switch (instanceIdentifier.getDeploymentType())
        {
        case DeploymentType::IPC:
        {
            auto providedInstance = config.getIpcProvidedServiceInstance();
            SkeletonFactory<NetworkBindingEnum::IPC> factory{*providedInstance,
                                                             config.getIpcDeploymentContext(instanceIdentifier)};
            factory.createObjects(std::forward<TArgs>(args)...);
            break;
        }
        case DeploymentType::SOME_IP:
        {
            auto providedInstance = config.getSomeIpProvidedServiceInstance(instanceIdentifier);
            if (!providedInstance)
            {
                Logger::GetInstance().LogError() << "No valid configuration found for SOME/IP provided instance id"
                                                 << static_cast<config::InstanceId>(instanceIdentifier);
                ara::com::ComErrorDomain{}.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
            }
            SkeletonFactory<NetworkBindingEnum::SOME_IP> factory{*providedInstance,
                                                                 config.getSomeIpDeploymentContext(*providedInstance)};
            factory.createObjects(std::forward<TArgs>(args)...);
            break;
        }
        case NetworkBindingEnum::UNKNOWN:
        default:
        {
            Logger::GetInstance().LogError()
                << "Failed to get configuration of instance ID "
                << static_cast<config::InstanceId>(instanceIdentifier);
            ara::com::ComErrorDomain{}.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
        }
        }
    }

    /** @brief Callback for initializing the Skeleton's components. */
    template<typename... TComponents>
    void init(TComponents&... components)
    {
        initComponents(components...);
    }

    /** @brief Callback for deinitializing the Skeleton's components. */
    template<typename TComponent, typename... TComponents>
    void deinit(TComponent& component, TComponents&... components)
    {
        deinitComponents(component, components...);
        // Thread sync to ensure the components are no longer accessed in other threads
        pipc::sd::Runtime::GetInstance().threadSync();
    }

    /** @brief Callback for deinitializing a Skeleton without components. */
    void deinit()
    {
    }

    /** @brief Callback to start offering the Skeleton's components. */
    template<typename... TComponents>
    ara::core::Result<void> startOffer(TComponents&... components)
    {
        return startOfferComponents(components...);
    }

    /** @brief Callback to stop offering the Skeleton's components. */
    template<typename... TComponents>
    void stopOffer(TComponents&... components)
    {
        stopOfferComponents(components...);
    }

private:
    /** @brief Template unrolling for component initialization. */
    template<typename TComponent, typename... TComponents>
    void initComponents(TComponent& component, TComponents&... components)
    {
        component.pImpl->init();
        initComponents(components...);
    }

    /** @brief End of template unrolling for component initialization. */
    void initComponents()
    {
    }

    /** @brief Template unrolling for component deinitialization. */
    template<typename TComponent, typename... TComponents>
    void deinitComponents(TComponent& component, TComponents&... components)
    {
        component.pImpl->deinit();
        deinitComponents(components...);
    }

    /** @brief End of template unrolling for component deinitialization. */
    void deinitComponents()
    {
    }

    /** @brief Template unrolling for component start offer. */
    template<typename TComponent, typename... TComponents>
    ara::core::Result<void> startOfferComponents(TComponent& component, TComponents&... components)
    {
        ara::core::Result<void> result = component.pImpl->Offer();
        if (!result.HasValue())
        {
            return result;
        }
        return startOfferComponents(components...);
    }

    /** @brief End of template unrolling for component start offer. */
    ara::core::Result<void> startOfferComponents()
    {
        return ara::core::Result<void>{};
    }

    /** @brief Template unrolling for component stop offer. */
    template<typename TComponent, typename... TComponents>
    void stopOfferComponents(TComponent& component, TComponents&... components)
    {
        component.pImpl->StopOffer();
        stopOfferComponents(components...);
    }

    /** @brief End of template unrolling for component stop offer. */
    void stopOfferComponents()
    {
    }

protected:
    /** @brief The instance identifier container used by the Skeleton. */
    InstanceIdentifierContainer instanceIdContainer_;
};

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_SKELETON_HPP
