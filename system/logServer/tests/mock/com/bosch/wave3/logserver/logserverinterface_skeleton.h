/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/
/**
 * \\file  logserverinterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for logServerInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_SKELETON_H_INCLUDED


#include "com/bosch/wave3/logserver/logserverinterface_common.h"
#include "ara/runtime.h"
#include "ara/core/instance_specifier.h"
#include <ara/core/future.h>
#include <ara/core/promise.h>
// #include "service_deployment/SkeletonWithMethods.hpp"
// #include "ara/com/e2e/types.h"

// #include "ara/com/SkeletonMethod.hpp"

namespace com
{
namespace bosch
{
namespace wave3
{
namespace logserver
{
namespace skeleton {


/**
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassclearLog = ara::com::SkeletonMethod<OutputclearLog>;
     using ExecuterClassgetClearLogResult = ara::com::SkeletonMethod<OutputgetClearLogResult>;
} // namespace methods




class LogServerInterfaceSkeleton
{
    // using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using clearLogOutput = OutputclearLog;
    using getClearLogResultOutput = OutputgetClearLogResult;

    /** @brief Default error handler with no functionality. */
    // using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    // using BaseClass::ProcessNextMethodCall;

    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    LogServerInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent){}

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    LogServerInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent){}

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    // LogServerInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~LogServerInterfaceSkeleton(){}

    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    ara::core::Result<void> OfferService()
    {
        return ara::core::Result<void>();
    }

     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService()
    {
    }

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputclearLog> clearLog(void) = 0;
      virtual ara::core::Future<OutputgetClearLogResult> getClearLogResult(void) = 0;
      virtual ara::core::Future<OutputgatherLog> gatherLog(const orinInfo input0) = 0;
      virtual ara::core::Future<OutputgetGatherLogResult> getGatherLogResult(void) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();

    /* Method executers */
    methods::ExecuterClassclearLog executerInstanceclearLog{};
    methods::ExecuterClassgetClearLogResult executerInstancegetClearLogResult{};
};

} // namespace skeleton
} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
