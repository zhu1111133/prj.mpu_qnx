//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// Copyright (c) 2022, Robert Bosch GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
//==================================================================================================
//
/// @file      Skeleton.hpp
/// @brief     Library part of the skeleton class
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef COM_SERVICE_DEPLOYMENT_SKELETONWITHMETHODS_HPP
#define COM_SERVICE_DEPLOYMENT_SKELETONWITHMETHODS_HPP

#include "Skeleton.hpp"

namespace com
{
namespace service_deployment
{
/**
 * @brief Skeleton with methods.
 *
 * @tparam TMethodQueue The type of the method queue.
 *
 * This class extends the Skeleton base class with members and functions required
 * for Skeletons with methods.
 */
template<size_t NMethods>
// coverity[autosar_cpp14_a12_1_6_violation:FALSE] Inheriting constructors are used.
class SkeletonWithMethods : public Skeleton
{
public:
    /** @brief Constructor with an instance id. */
    SkeletonWithMethods(const InstanceIdentifier& instanceIdentifier, ara::com::MethodCallProcessingMode mode)
        : Skeleton(instanceIdentifier), methodQueue_(mode)
    {
    }

    /** @brief Constructor without an instance specifier.
     *
     * This constructor is used for the generated Skeletons to be able to
     * invoke the initialization of instance specifier mappings
     * before calling constructSkeletonWithInstanceSpecifier.
     */
    SkeletonWithMethods(ara::com::MethodCallProcessingMode mode) : Skeleton(), methodQueue_(mode)
    {
    }

    /** @brief Constructor with instance specifier for testing. */
    SkeletonWithMethods(const InstanceSpecifier& instanceSpecifier, ara::com::MethodCallProcessingMode mode)
        : Skeleton(instanceSpecifier), methodQueue_(mode)
    {
    }

    /** @brief Constructor with an instance identifier container. */
    SkeletonWithMethods(const InstanceIdentifierContainer& instanceIdContainer, ara::com::MethodCallProcessingMode mode)
        : Skeleton(instanceIdContainer), methodQueue_(mode)
    {
    }

    /**
     * @brief Fetch the next call from the Communication Management and execute it.
     *
     * A returned value true indicates that there is at least one pending invocation, returning false indicates the
     * opposite. In case of an Application Error, an ara::core::ErrorCode is stored in the ara::core::Promise from which
     * the ara::core::Future is returned to the caller.
     *
     * Only available in polling mode.
     */
    ara::core::Future<bool> ProcessNextMethodCall()
    {
        return methodQueue_.ProcessNextMethodCall();
    }

    /**
     * @brief E2E Error Handler.
     *
     * E2EErrorHandler is invoked in case E2E_check of the request message reports an E2E error.
     * This function has an empty implementation which may be overridden by the actual ServiceSkeleton implementation.
     *
     * @param errorCode The result of the E2E check.
     * @param dataID The configured data ID.
     * @param messageCounter The E2E counter of the received request message.
     *
     * @remark
     * @ID{[SWS_CM_EXT_10470_1]}
     */
    // RULECHECKER_comment(1, 1, check_member_function_missing_static, "static doesn't work with virtual", false);
    virtual void E2EErrorHandler(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter)
    {
    }

    /**
     * @brief Extra initialization steps.
     */
    // RULECHECKER_comment(1, 5, check_inherited_member_function_hidden, "The method is being used in the base class.", true);
    void init()
    {
        methodQueue_.start();
        Skeleton::init();
    }

    /**
     * @brief Extra deinitialization steps.
     */
    // RULECHECKER_comment(1, 5, check_inherited_member_function_hidden, "The method is being used in the base class.", true);
    void deinit()
    {
        methodQueue_.stop();
        Skeleton::deinit();
    }

    /** @brief Number of methods in the service interface */
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "This variable is required for component tests.", true);
    static constexpr size_t Methods{NMethods};

protected:
    /** @brief The method queue for executing method requests. */
    ::com::binding::MethodQueue<NMethods> methodQueue_;
};

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_SKELETONWITHMETHODS_HPP
