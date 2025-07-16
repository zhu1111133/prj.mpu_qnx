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
 * This class extends the Skeleton base class with members and functions required
 * for Skeletons with methods.
 */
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

    /** @brief Virtual Destructor. */
    virtual ~SkeletonWithMethods()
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
     * @ID{[SWS_CM_10470]}
     */
    virtual void E2EErrorHandler(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter)
    {
    }

    /** @brief Callback for initializing the Skeleton. */
    template<typename... TComponents>
    void init(TComponents&... components)
    {
        methodQueue_.start();
        Skeleton::init(components...);
    }

    /** @brief Callback for deinitializing the Skeleton. */
    template<typename... TComponents>
    void deinit(TComponents&... components)
    {
        methodQueue_.stop();
        Skeleton::deinit(components...);
    }

protected:
    /** @brief The method queue for executing method requests. */
    ::com::binding::MethodQueue methodQueue_;
};

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_SKELETONWITHMETHODS_HPP
