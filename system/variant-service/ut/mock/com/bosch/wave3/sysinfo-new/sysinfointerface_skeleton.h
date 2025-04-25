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
 * \\file  sysinfointerface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for SysInfoInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_SKELETON_H_INCLUDED


#include "com/bosch/wave3/sysinfo/sysinfointerface_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sysinfo 
{
namespace skeleton {

/** 
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     using SysInfoEvent = ara::com::SkeletonEvent<SysInfo>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassGetSysInfo = ara::com::SkeletonMethod<OutputGetSysInfo>;
     using ExecuterClassGetSparePartNumber = ara::com::SkeletonMethod<OutputGetSparePartNumber>;
     using ExecuterClassSetSparePartNumber = ara::com::SkeletonMethod<OutputSetSparePartNumber,string>;
     using ExecuterClassGetSoftwarePartNumber = ara::com::SkeletonMethod<OutputGetSoftwarePartNumber>;
     using ExecuterClassSetSoftwarePartNumber = ara::com::SkeletonMethod<OutputSetSoftwarePartNumber,string>;
     using ExecuterClassGetEcuSerialNumber = ara::com::SkeletonMethod<OutputGetEcuSerialNumber>;
     using ExecuterClassSetEcuSerialNumber = ara::com::SkeletonMethod<OutputSetEcuSerialNumber,string>;
     using ExecuterClassGetVinDataIdentifier = ara::com::SkeletonMethod<OutputGetVinDataIdentifier>;
     using ExecuterClassSetVinDataIdentifier = ara::com::SkeletonMethod<OutputSetVinDataIdentifier,string>;
     using ExecuterClassGetProductPartNumber = ara::com::SkeletonMethod<OutputGetProductPartNumber>;
     using ExecuterClassSetProductPartNumber = ara::com::SkeletonMethod<OutputSetProductPartNumber,string>;
     using ExecuterClassGetProductSerialNumber = ara::com::SkeletonMethod<OutputGetProductSerialNumber>;
     using ExecuterClassSetProductSerialNumber = ara::com::SkeletonMethod<OutputSetProductSerialNumber,string>;
     using ExecuterClassGetHardwareNumber = ara::com::SkeletonMethod<OutputGetHardwareNumber>;
     using ExecuterClassSetHardwareNumber = ara::com::SkeletonMethod<OutputSetHardwareNumber,string>;
     using ExecuterClassGetByDID = ara::com::SkeletonMethod<OutputGetByDID,string>;
     using ExecuterClassSetByDID = ara::com::SkeletonMethod<OutputSetByDID,string,UNION_Type>;
     using ExecuterClassGetUpdateInfo = ara::com::SkeletonMethod<OutputGetUpdateInfo>;
} // namespace methods




class SysInfoInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using GetSysInfoOutput = OutputGetSysInfo;
    using GetSparePartNumberOutput = OutputGetSparePartNumber;
    using SetSparePartNumberOutput = OutputSetSparePartNumber;
    using GetSoftwarePartNumberOutput = OutputGetSoftwarePartNumber;
    using SetSoftwarePartNumberOutput = OutputSetSoftwarePartNumber;
    using GetEcuSerialNumberOutput = OutputGetEcuSerialNumber;
    using SetEcuSerialNumberOutput = OutputSetEcuSerialNumber;
    using GetVinDataIdentifierOutput = OutputGetVinDataIdentifier;
    using SetVinDataIdentifierOutput = OutputSetVinDataIdentifier;
    using GetProductPartNumberOutput = OutputGetProductPartNumber;
    using SetProductPartNumberOutput = OutputSetProductPartNumber;
    using GetProductSerialNumberOutput = OutputGetProductSerialNumber;
    using SetProductSerialNumberOutput = OutputSetProductSerialNumber;
    using GetHardwareNumberOutput = OutputGetHardwareNumber;
    using SetHardwareNumberOutput = OutputSetHardwareNumber;
    using GetByDIDOutput = OutputGetByDID;
    using SetByDIDOutput = OutputSetByDID;
    using GetUpdateInfoOutput = OutputGetUpdateInfo;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    SysInfoInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    SysInfoInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    SysInfoInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~SysInfoInterfaceSkeleton();
            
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
 
    /* Events */
    events::SysInfoEvent SysInfoEvent{};

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputGetSysInfo> GetSysInfo(void) = 0;
      virtual ara::core::Future<OutputGetSparePartNumber> GetSparePartNumber(void) = 0;
      virtual ara::core::Future<OutputSetSparePartNumber> SetSparePartNumber(const string input0) = 0;
      virtual ara::core::Future<OutputGetSoftwarePartNumber> GetSoftwarePartNumber(void) = 0;
      virtual ara::core::Future<OutputSetSoftwarePartNumber> SetSoftwarePartNumber(const string input0) = 0;
      virtual ara::core::Future<OutputGetEcuSerialNumber> GetEcuSerialNumber(void) = 0;
      virtual ara::core::Future<OutputSetEcuSerialNumber> SetEcuSerialNumber(const string input0) = 0;
      virtual ara::core::Future<OutputGetVinDataIdentifier> GetVinDataIdentifier(void) = 0;
      virtual ara::core::Future<OutputSetVinDataIdentifier> SetVinDataIdentifier(const string input0) = 0;
      virtual ara::core::Future<OutputGetProductPartNumber> GetProductPartNumber(void) = 0;
      virtual ara::core::Future<OutputSetProductPartNumber> SetProductPartNumber(const string input0) = 0;
      virtual ara::core::Future<OutputGetProductSerialNumber> GetProductSerialNumber(void) = 0;
      virtual ara::core::Future<OutputSetProductSerialNumber> SetProductSerialNumber(const string input0) = 0;
      virtual ara::core::Future<OutputGetHardwareNumber> GetHardwareNumber(void) = 0;
      virtual ara::core::Future<OutputSetHardwareNumber> SetHardwareNumber(const string input0) = 0;
      virtual ara::core::Future<OutputGetByDID> GetByDID(const string input0) = 0;
      virtual ara::core::Future<OutputSetByDID> SetByDID(const string input0, const UNION_Type input1) = 0;
      virtual ara::core::Future<OutputGetUpdateInfo> GetUpdateInfo(void) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassGetSysInfo executerInstanceGetSysInfo{};
    methods::ExecuterClassGetSparePartNumber executerInstanceGetSparePartNumber{};
    methods::ExecuterClassSetSparePartNumber executerInstanceSetSparePartNumber{};
    methods::ExecuterClassGetSoftwarePartNumber executerInstanceGetSoftwarePartNumber{};
    methods::ExecuterClassSetSoftwarePartNumber executerInstanceSetSoftwarePartNumber{};
    methods::ExecuterClassGetEcuSerialNumber executerInstanceGetEcuSerialNumber{};
    methods::ExecuterClassSetEcuSerialNumber executerInstanceSetEcuSerialNumber{};
    methods::ExecuterClassGetVinDataIdentifier executerInstanceGetVinDataIdentifier{};
    methods::ExecuterClassSetVinDataIdentifier executerInstanceSetVinDataIdentifier{};
    methods::ExecuterClassGetProductPartNumber executerInstanceGetProductPartNumber{};
    methods::ExecuterClassSetProductPartNumber executerInstanceSetProductPartNumber{};
    methods::ExecuterClassGetProductSerialNumber executerInstanceGetProductSerialNumber{};
    methods::ExecuterClassSetProductSerialNumber executerInstanceSetProductSerialNumber{};
    methods::ExecuterClassGetHardwareNumber executerInstanceGetHardwareNumber{};
    methods::ExecuterClassSetHardwareNumber executerInstanceSetHardwareNumber{};
    methods::ExecuterClassGetByDID executerInstanceGetByDID{};
    methods::ExecuterClassSetByDID executerInstanceSetByDID{};
    methods::ExecuterClassGetUpdateInfo executerInstanceGetUpdateInfo{};
};

} // namespace skeleton
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
