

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
 * \\file  icc_sdmapinfo_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ICC_SDmapInfo
 *
 */
#ifndef RB_CAMERA_SERVICE_ICC_SDMAPINFO_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_ICC_SDMAPINFO_SKELETON_H_INCLUDED


#include "rb/camera/service/icc_sdmapinfo_common.h"
#include "ara/runtime.h"
#include "service_deployment/Skeleton.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonEvent.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace skeleton {

/** 
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     using EventNtfSDmapInfo = ara::com::SkeletonEvent<ADAS_strt_SDmapInfo>;
     using EventNotifyNOA_SDMapPosInfo = ara::com::SkeletonEvent<Struct_NOA_SDMapPosInfo>;
     using EventNotifyNOA_SDMapStubInfo = ara::com::SkeletonEvent<Struct_NOA_SDMapStubInfo>;
     using EventNotifyNOA_SDMapSegmentInfo = ara::com::SkeletonEvent<Struct_NOA_SDMapSegmentInfo>;
     using EventNotifyNOA_SDMapShortInfo = ara::com::SkeletonEvent<Struct_NOA_SDMapShortInfo>;
     using EventNotifyNOA_SDMapLongInfo = ara::com::SkeletonEvent<Struct_NOA_SDMapLongInfo>;
     using EventNotifyNOA_SDMapMetaInfo = ara::com::SkeletonEvent<Struct_NOA_SDMapMetaInfo>;
     using EventNtfSDmapInfo_international = ara::com::SkeletonEvent<ADAS_strt_SDmapInfo_international>;
     using EventNtfSDmapLaneInfo = ara::com::SkeletonEvent<ICC_strt_SDmapLaneInfo>;
     
} // namespace events




class ICC_SDmapInfoSkeleton : private ::com::service_deployment::Skeleton {
    using BaseClass = ::com::service_deployment::Skeleton;
public:
    
    
    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifier
     *
     * @param instanceID Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00130]}
     */
    ICC_SDmapInfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceSpecifier
     *
     * @param instanceSpec Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00152]}
     */
    ICC_SDmapInfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifierContainer
     *
     * @param instanceIDs The container holds a list of InstanceIdentifier. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00153]}
     */
    ICC_SDmapInfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~ICC_SDmapInfoSkeleton() override;
            
    /**
     * @brief Offer the service instance.
     *
     * Offers a service to the applications. Method is idempotent - could be called repeatedly.
     *
     * @return A ComErrc::kFieldValueIsNotValid error is returned if the offered service contains a Field, and the field value is not valid.
     * Additionally, the service shall not be offered.
     *
     * @ID{[SWS_CM_00101]}
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Stops offering a service to the applications. Method is idempotent - could be called repeatedly.
      *
      * @ID{[SWS_CM_00111]}
      */
    void StopOfferService();
 
    /* Events */
    events::EventNtfSDmapInfo EventNtfSDmapInfo{};
    events::EventNotifyNOA_SDMapPosInfo EventNotifyNOA_SDMapPosInfo{};
    events::EventNotifyNOA_SDMapStubInfo EventNotifyNOA_SDMapStubInfo{};
    events::EventNotifyNOA_SDMapSegmentInfo EventNotifyNOA_SDMapSegmentInfo{};
    events::EventNotifyNOA_SDMapShortInfo EventNotifyNOA_SDMapShortInfo{};
    events::EventNotifyNOA_SDMapLongInfo EventNotifyNOA_SDMapLongInfo{};
    events::EventNotifyNOA_SDMapMetaInfo EventNotifyNOA_SDMapMetaInfo{};
    events::EventNtfSDmapInfo_international EventNtfSDmapInfo_international{};
    events::EventNtfSDmapLaneInfo EventNtfSDmapLaneInfo{};



private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
