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
 * \\file  svi_diagcleardtc_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_DiagClearDtc
 *
 */
#ifndef DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_SKELETON_H_INCLUDED
#define DIAG_CLEAR_DTC_SVI_DIAGCLEARDTC_SKELETON_H_INCLUDED


#include "diag/clear/dtc/svi_diagcleardtc_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonMethod.hpp"

namespace diag 
{
namespace clear 
{
namespace dtc 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassDiagClearDtc = ara::com::SkeletonMethod<OutputDiagClearDtc>;
} // namespace methods




class Svi_DiagClearDtcSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using DiagClearDtcOutput = OutputDiagClearDtc;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    Svi_DiagClearDtcSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    Svi_DiagClearDtcSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    Svi_DiagClearDtcSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~Svi_DiagClearDtcSkeleton();
            
    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService();
 

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputDiagClearDtc> DiagClearDtc(void) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassDiagClearDtc executerInstanceDiagClearDtc{};
};

} // namespace skeleton
} // namespace dtc
} // namespace clear
} // namespace diag
#endif
