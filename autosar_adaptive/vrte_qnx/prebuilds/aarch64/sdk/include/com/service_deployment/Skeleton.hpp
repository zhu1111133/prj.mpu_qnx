//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
    /** @brief Constructor with an instance id. */
    Skeleton(const InstanceIdentifier& instanceIdentifier, MethodCallProcessingMode = MethodCallProcessingMode::kEvent)
        : instanceIdContainer_({instanceIdentifier}), implicitInstance_{}, providedInstance_{}
    {
    }

    /** @brief Constructor with an instance specifier for testing. */
    Skeleton(const InstanceSpecifier& instanceSpecifier, MethodCallProcessingMode = MethodCallProcessingMode::kEvent)
        : instanceIdContainer_({}), implicitInstance_{}, providedInstance_{}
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
        : instanceIdContainer_({}), implicitInstance_{}, providedInstance_{}
    {
    }

    /** @brief Constructor with an instance identifier container. */
    Skeleton(const InstanceIdentifierContainer& instanceIdContainer,
             MethodCallProcessingMode = MethodCallProcessingMode::kEvent)
        : instanceIdContainer_(instanceIdContainer), implicitInstance_{}, providedInstance_{}
    {
        checkSizeOfInstanceIdContainer(instanceIdContainer_.size());
    }

    /** @brief Copy constructor not allowed. */
    Skeleton(const Skeleton&) = delete;

    /** @brief Move constructor not allowed. */
    Skeleton(Skeleton&&) = delete;

    /** @brief Virtual Destructor. */
    virtual ~Skeleton() = default;

    /** @brief Copy assignment operator not allowed. */
    Skeleton& operator=(const Skeleton&) = delete;

    /** @brief Move assignment operator not allowed. */
    Skeleton& operator=(Skeleton&&) = delete;

    /** @brief Helper function to create a Skeleton with an Instance Specifier. */
    void constructSkeletonWithInstanceSpecifier(const ara::core::InstanceSpecifier& instanceSpec)
    {
        auto result{ara::com::runtime::ResolveInstanceIDs(instanceSpec)};
        if (!result.HasValue())
        {
            Logger::GetInstance().LogWarn() << "Instance ID for Instance Specifier "
                                                   + std::string(instanceSpec.ToString().data())
                                                   + " could not be found during Skeleton construction.";
            result.Error().ThrowAsException();
        }
        checkSizeOfInstanceIdContainer(result.Value().size());
        instanceIdContainer_ = result.Value();
    }

    /**
     * @brief Initialize a component.
     */
    template<typename TComponent>
    static void initComponent(TComponent& component)
    {
        component.pImpl->init();
    }

    /**
     * @brief Deinitialize a component.
     */
    template<typename TComponent>
    static void deinitComponent(TComponent& component)
    {
        component.pImpl->deinit();
    }

    /**
     * @brief Start offering a component.
     */
    template<typename TComponent>
    static ara::core::Result<void> offerComponent(TComponent& component)
    {
        return component.pImpl->Offer();
    }

    /**
     * @brief Stop offering a component.
     */
    template<typename TComponent>
    static void stopOfferComponent(TComponent& component)
    {
        component.pImpl->StopOffer();
    }

    /**
     * @brief Extra initialization steps.
     */
    // coverity[autosar_cpp14_m0_1_8_violation] Prepare an init() method to match the SkeletonWithMethods class, as serviceSkeleton_cpp.ftl is designed to generate the same code whether the user chooses the Skeleton or SkeletonWithMethods class as a base class.
    static void init()
    {
    }

    /**
     * @brief Extra deinitialization steps.
     */
    // coverity[autosar_cpp14_m0_1_8_violation] Prepare an deinit() method to match the SkeletonWithMethods class, as serviceSkeleton_cpp.ftl is designed to generate the same code whether the user chooses the Skeleton or SkeletonWithMethods class as a base class.
    static void deinit()
    {
    }

protected:
    /** @brief Check whether the instance ID container used is valid by checking the value of the argument size. */
    void checkSizeOfInstanceIdContainer(std::size_t size) const
    {
        if (size != 1U)
        {
            // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
            throw std::runtime_error("Only one instance id is supported for Skeleton construction.");
        }
    }

    /** @brief The instance identifier container used by the Skeleton. */
    InstanceIdentifierContainer instanceIdContainer_;
    /** @brief Implicit instance configurations. */
    // RULECHECKER_comment(2, 1, check_scattered_data_member_initialization, "wi 43652 - Initialized in the construction initializer according to the A12-1-2 rule.", false);
    ::com::config::implicit::ProvidedServiceInstance implicitInstance_;
    /** @brief Variant containting the actual provided instance configuration. */
    ::com::config::ProvidedInstance providedInstance_;
};

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_SKELETON_HPP
