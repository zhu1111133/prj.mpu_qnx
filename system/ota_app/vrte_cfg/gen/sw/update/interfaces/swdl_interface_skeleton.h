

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
 * \\file  swdl_interface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Swdl_Interface
 *
 */
#ifndef SW_UPDATE_INTERFACES_SWDL_INTERFACE_SKELETON_H_INCLUDED
#define SW_UPDATE_INTERFACES_SWDL_INTERFACE_SKELETON_H_INCLUDED


#include "sw/update/interfaces/swdl_interface_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonMethod.hpp"

namespace sw 
{
namespace update 
{
namespace interfaces 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassReadDataById = ara::com::SkeletonMethod<OutputReadDataById, uint16_t>;
using ExecuterClassWriteDataById = ara::com::SkeletonMethod<OutputWriteDataById, uint16_t, sw::update::interfaces::VectorUint8Type>;
using ExecuterClassRoutineControl = ara::com::SkeletonMethod<OutputRoutineControl, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>;
using ExecuterClassTransferDataRequest = ara::com::SkeletonMethod<OutputTransferDataRequest, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>;
using ExecuterClassTransferData = ara::com::SkeletonMethod<OutputTransferData, sw::update::interfaces::VectorUint8Type>;
using ExecuterClassTransferExit = ara::com::SkeletonMethod<OutputTransferExit>;
using ExecuterClassFileTransferUpload = ara::com::SkeletonMethod<OutputFileTransferUpload, string>;
using ExecuterClassFileTransferDelete = ara::com::SkeletonMethod<OutputFileTransferDelete, string>;
} // namespace methods



class Swdl_InterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods<8> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<8>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using ReadDataByIdOutput = OutputReadDataById;
    using WriteDataByIdOutput = OutputWriteDataById;
    using RoutineControlOutput = OutputRoutineControl;
    using TransferDataRequestOutput = OutputTransferDataRequest;
    using TransferDataOutput = OutputTransferData;
    using TransferExitOutput = OutputTransferExit;
    using FileTransferUploadOutput = OutputFileTransferUpload;
    using FileTransferDeleteOutput = OutputFileTransferDelete;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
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
    Swdl_InterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Swdl_InterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Swdl_InterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~Swdl_InterfaceSkeleton() override;
            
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
 

    /**
     * @brief Method functions.
     *
     * A pure virtual method shall be defined inside the specific ServiceSkeleton class for each provided method of the service.
     * The name of this method and its parameters are derived from the signature of the provided service method.
     * The service method input parameters shall become input parameters of the respective method defined inside the ServiceSkeleton class.
     * An Output type combining the possible output parameters shall be provided inside the ServiceSkeleton class.
     *
     * @return The method shall return an ara::core::Future object wrapping the output parameters as result.
     * 
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputReadDataById> ReadDataById(const uint16_t did) = 0;
      virtual ara::core::Future<OutputWriteDataById> WriteDataById(const uint16_t did,  const sw::update::interfaces::VectorUint8Type data) = 0;
      virtual ara::core::Future<OutputRoutineControl> RoutineControl(const uint16_t routineId,  const uint8_t ssid,  const sw::update::interfaces::VectorUint8Type indata) = 0;
      virtual ara::core::Future<OutputTransferDataRequest> TransferDataRequest(const uint8_t data_format,  const uint8_t address_and_length_format,  const sw::update::interfaces::VectorUint8Type data) = 0;
      virtual ara::core::Future<OutputTransferData> TransferData(const sw::update::interfaces::VectorUint8Type transfer_data) = 0;
      virtual ara::core::Future<OutputTransferExit> TransferExit() = 0;
      virtual ara::core::Future<OutputFileTransferUpload> FileTransferUpload(const string filePath) = 0;
      virtual ara::core::Future<OutputFileTransferDelete> FileTransferDelete(const string filePath) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassReadDataById executerInstanceReadDataById{};
    methods::ExecuterClassWriteDataById executerInstanceWriteDataById{};
    methods::ExecuterClassRoutineControl executerInstanceRoutineControl{};
    methods::ExecuterClassTransferDataRequest executerInstanceTransferDataRequest{};
    methods::ExecuterClassTransferData executerInstanceTransferData{};
    methods::ExecuterClassTransferExit executerInstanceTransferExit{};
    methods::ExecuterClassFileTransferUpload executerInstanceFileTransferUpload{};
    methods::ExecuterClassFileTransferDelete executerInstanceFileTransferDelete{};
};

} // namespace skeleton
} // namespace interfaces
} // namespace update
} // namespace sw
#endif
