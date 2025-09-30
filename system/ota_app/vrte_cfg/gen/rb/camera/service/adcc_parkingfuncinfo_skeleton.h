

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
 * \\file  adcc_parkingfuncinfo_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ADCC_ParkingFuncInfo
 *
 */
#ifndef RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_SKELETON_H_INCLUDED


#include "rb/camera/service/adcc_parkingfuncinfo_common.h"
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
     
     using EventNtfParkingGenaralInfo = ara::com::SkeletonEvent<ADAS_strt_ParkingGenaralInfo>;
     using EventNtfAPARPAInfo = ara::com::SkeletonEvent<ADAS_strt_APARPAInfo>;
     using EventNtfAdvanceParkingInfo = ara::com::SkeletonEvent<ADAS_strt_AdvanceParkingInfo>;
     using EventNtfHPAPathDetail = ara::com::SkeletonEvent<ADAS_arr_HPAPathDetail>;
     using EventNtfHPATrainigPathInfo = ara::com::SkeletonEvent<ADAS_strt_HPATrainingPathInfo>;
     using EventNtfVPASelfBuildMapDate = ara::com::SkeletonEvent<ADAS_strt_VPASelfBuildMapDate>;
     using EventNtfMRAInfo = ara::com::SkeletonEvent<ADAS_strt_MRAInfo>;
     using EventNtfMEBInfo = ara::com::SkeletonEvent<ADAS_enum_MEBSts>;
     using EventNtfMAAInfo = ara::com::SkeletonEvent<ADAS_enum_MAASts>;
     using EventNtfHPARepalyPathInfo = ara::com::SkeletonEvent<ADAS_strt_HPARepalyPathInfo>;
     
} // namespace events




class ADCC_ParkingFuncInfoSkeleton : private ::com::service_deployment::Skeleton {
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
    ADCC_ParkingFuncInfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    ADCC_ParkingFuncInfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    ADCC_ParkingFuncInfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~ADCC_ParkingFuncInfoSkeleton() override;
            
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
    events::EventNtfParkingGenaralInfo EventNtfParkingGenaralInfo{};
    events::EventNtfAPARPAInfo EventNtfAPARPAInfo{};
    events::EventNtfAdvanceParkingInfo EventNtfAdvanceParkingInfo{};
    events::EventNtfHPAPathDetail EventNtfHPAPathDetail{};
    events::EventNtfHPATrainigPathInfo EventNtfHPATrainigPathInfo{};
    events::EventNtfVPASelfBuildMapDate EventNtfVPASelfBuildMapDate{};
    events::EventNtfMRAInfo EventNtfMRAInfo{};
    events::EventNtfMEBInfo EventNtfMEBInfo{};
    events::EventNtfMAAInfo EventNtfMAAInfo{};
    events::EventNtfHPARepalyPathInfo EventNtfHPARepalyPathInfo{};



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
