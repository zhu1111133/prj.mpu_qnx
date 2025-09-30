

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
 * \\file  svi_diagfiletransfer_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_DiagFileTransfer
 *
 */
#ifndef DIAG_FILE_TRANSFER_SVI_DIAGFILETRANSFER_SKELETON_H_INCLUDED
#define DIAG_FILE_TRANSFER_SVI_DIAGFILETRANSFER_SKELETON_H_INCLUDED


#include "diag/file/transfer/svi_diagfiletransfer_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonMethod.hpp"

namespace diag 
{
namespace file 
{
namespace transfer 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassFileTransferUpload = ara::com::SkeletonMethod<OutputFileTransferUpload, string>;
using ExecuterClassFileTransferDelete = ara::com::SkeletonMethod<OutputFileTransferDelete, string>;
using ExecuterClassFileTransferData = ara::com::SkeletonMethod<OutputFileTransferData, uint64_t>;
using ExecuterClassFileTransferExit = ara::com::SkeletonMethod<OutputFileTransferExit>;
} // namespace methods



class Svi_DiagFileTransferSkeleton : private ::com::service_deployment::SkeletonWithMethods<4> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<4>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using FileTransferUploadOutput = OutputFileTransferUpload;
    using FileTransferDeleteOutput = OutputFileTransferDelete;
    using FileTransferDataOutput = OutputFileTransferData;
    using FileTransferExitOutput = OutputFileTransferExit;
    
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
    Svi_DiagFileTransferSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Svi_DiagFileTransferSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Svi_DiagFileTransferSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~Svi_DiagFileTransferSkeleton() override;
            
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
      virtual ara::core::Future<OutputFileTransferUpload> FileTransferUpload(const string filePath) = 0;
      virtual ara::core::Future<OutputFileTransferDelete> FileTransferDelete(const string filePath) = 0;
      virtual ara::core::Future<OutputFileTransferData> FileTransferData(const uint64_t block_counter) = 0;
      virtual ara::core::Future<OutputFileTransferExit> FileTransferExit() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassFileTransferUpload executerInstanceFileTransferUpload{};
    methods::ExecuterClassFileTransferDelete executerInstanceFileTransferDelete{};
    methods::ExecuterClassFileTransferData executerInstanceFileTransferData{};
    methods::ExecuterClassFileTransferExit executerInstanceFileTransferExit{};
};

} // namespace skeleton
} // namespace transfer
} // namespace file
} // namespace diag
#endif
