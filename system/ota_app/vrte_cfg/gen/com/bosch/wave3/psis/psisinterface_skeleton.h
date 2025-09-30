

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
 * \\file  psisinterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PsisInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_SKELETON_H_INCLUDED


#include "com/bosch/wave3/psis/psisinterface_common.h"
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
namespace psis 
{
namespace skeleton {

/** 
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     using KeyUpdateEvent = ara::com::SkeletonEvent<PsisKeyUpdate>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassPsisWriteKey = ara::com::SkeletonMethod<OutputPsisWriteKey, PsisKeyWriteReq>;
using ExecuterClassPsisReadKey = ara::com::SkeletonMethod<OutputPsisReadKey, PsisKeyReadReq>;
using ExecuterClassPsisResetKey = ara::com::SkeletonMethod<OutputPsisResetKey, PsisKeyResetReq>;
using ExecuterClassPsisResetModule = ara::com::SkeletonMethod<OutputPsisResetModule, string>;
using ExecuterClassPsisResetLevel = ara::com::SkeletonMethod<OutputPsisResetLevel, PsisResetType>;
using ExecuterClassPsisProgKey = ara::com::SkeletonMethod<OutputPsisProgKey, PsisKeyWriteReq>;
using ExecuterClassPsisOpenFile = ara::com::SkeletonMethod<OutputPsisOpenFile, PsisFileOpenReq>;
using ExecuterClassPsisDeleteFile = ara::com::SkeletonMethod<OutputPsisDeleteFile, PsisFileCommonReq>;
using ExecuterClassPsisResetFile = ara::com::SkeletonMethod<OutputPsisResetFile, PsisFileCommonReq>;
using ExecuterClassPsisFileExists = ara::com::SkeletonMethod<OutputPsisFileExists, PsisFileCommonReq>;
using ExecuterClassPsisGetFilePosition = ara::com::SkeletonMethod<OutputPsisGetFilePosition, PsisFileCommonReq>;
using ExecuterClassPsisGetFileSize = ara::com::SkeletonMethod<OutputPsisGetFileSize, PsisFileCommonReq>;
using ExecuterClassPsisFileWriteText = ara::com::SkeletonMethod<OutputPsisFileWriteText, PsisFileWriteTextReq>;
using ExecuterClassPsisFileReadText = ara::com::SkeletonMethod<OutputPsisFileReadText, PsisFileReadReq>;
using ExecuterClassPsisFileWriteBinary = ara::com::SkeletonMethod<OutputPsisFileWriteBinary, PsisFileWriteBinaryReq>;
using ExecuterClassPsisFileReadBinary = ara::com::SkeletonMethod<OutputPsisFileReadBinary, PsisFileReadReq>;
using ExecuterClassPsisFileSync = ara::com::SkeletonMethod<OutputPsisFileSync, PsisFileCommonReq>;
} // namespace methods



class PsisInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods<17> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<17>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using PsisWriteKeyOutput = OutputPsisWriteKey;
    using PsisReadKeyOutput = OutputPsisReadKey;
    using PsisResetKeyOutput = OutputPsisResetKey;
    using PsisResetModuleOutput = OutputPsisResetModule;
    using PsisResetLevelOutput = OutputPsisResetLevel;
    using PsisProgKeyOutput = OutputPsisProgKey;
    using PsisOpenFileOutput = OutputPsisOpenFile;
    using PsisDeleteFileOutput = OutputPsisDeleteFile;
    using PsisResetFileOutput = OutputPsisResetFile;
    using PsisFileExistsOutput = OutputPsisFileExists;
    using PsisGetFilePositionOutput = OutputPsisGetFilePosition;
    using PsisGetFileSizeOutput = OutputPsisGetFileSize;
    using PsisFileWriteTextOutput = OutputPsisFileWriteText;
    using PsisFileReadTextOutput = OutputPsisFileReadText;
    using PsisFileWriteBinaryOutput = OutputPsisFileWriteBinary;
    using PsisFileReadBinaryOutput = OutputPsisFileReadBinary;
    using PsisFileSyncOutput = OutputPsisFileSync;
    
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
    PsisInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    PsisInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    PsisInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~PsisInterfaceSkeleton() override;
            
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
    events::KeyUpdateEvent KeyUpdateEvent{};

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
      virtual ara::core::Future<OutputPsisWriteKey> PsisWriteKey(const PsisKeyWriteReq key_write_req) = 0;
      virtual ara::core::Future<OutputPsisReadKey> PsisReadKey(const PsisKeyReadReq key_read_req) = 0;
      virtual ara::core::Future<OutputPsisResetKey> PsisResetKey(const PsisKeyResetReq key_reset_req) = 0;
      virtual ara::core::Future<OutputPsisResetModule> PsisResetModule(const string module_name) = 0;
      virtual ara::core::Future<OutputPsisResetLevel> PsisResetLevel(const PsisResetType reset_type) = 0;
      virtual ara::core::Future<OutputPsisProgKey> PsisProgKey(const PsisKeyWriteReq key_prog_req) = 0;
      virtual ara::core::Future<OutputPsisOpenFile> PsisOpenFile(const PsisFileOpenReq file_open_req) = 0;
      virtual ara::core::Future<OutputPsisDeleteFile> PsisDeleteFile(const PsisFileCommonReq common_req) = 0;
      virtual ara::core::Future<OutputPsisResetFile> PsisResetFile(const PsisFileCommonReq common_req) = 0;
      virtual ara::core::Future<OutputPsisFileExists> PsisFileExists(const PsisFileCommonReq common_req) = 0;
      virtual ara::core::Future<OutputPsisGetFilePosition> PsisGetFilePosition(const PsisFileCommonReq common_req) = 0;
      virtual ara::core::Future<OutputPsisGetFileSize> PsisGetFileSize(const PsisFileCommonReq common_req) = 0;
      virtual ara::core::Future<OutputPsisFileWriteText> PsisFileWriteText(const PsisFileWriteTextReq file_w_txt_req) = 0;
      virtual ara::core::Future<OutputPsisFileReadText> PsisFileReadText(const PsisFileReadReq file_read_req) = 0;
      virtual ara::core::Future<OutputPsisFileWriteBinary> PsisFileWriteBinary(const PsisFileWriteBinaryReq file_write_req) = 0;
      virtual ara::core::Future<OutputPsisFileReadBinary> PsisFileReadBinary(const PsisFileReadReq file_read_req) = 0;
      virtual ara::core::Future<OutputPsisFileSync> PsisFileSync(const PsisFileCommonReq common_req) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassPsisWriteKey executerInstancePsisWriteKey{};
    methods::ExecuterClassPsisReadKey executerInstancePsisReadKey{};
    methods::ExecuterClassPsisResetKey executerInstancePsisResetKey{};
    methods::ExecuterClassPsisResetModule executerInstancePsisResetModule{};
    methods::ExecuterClassPsisResetLevel executerInstancePsisResetLevel{};
    methods::ExecuterClassPsisProgKey executerInstancePsisProgKey{};
    methods::ExecuterClassPsisOpenFile executerInstancePsisOpenFile{};
    methods::ExecuterClassPsisDeleteFile executerInstancePsisDeleteFile{};
    methods::ExecuterClassPsisResetFile executerInstancePsisResetFile{};
    methods::ExecuterClassPsisFileExists executerInstancePsisFileExists{};
    methods::ExecuterClassPsisGetFilePosition executerInstancePsisGetFilePosition{};
    methods::ExecuterClassPsisGetFileSize executerInstancePsisGetFileSize{};
    methods::ExecuterClassPsisFileWriteText executerInstancePsisFileWriteText{};
    methods::ExecuterClassPsisFileReadText executerInstancePsisFileReadText{};
    methods::ExecuterClassPsisFileWriteBinary executerInstancePsisFileWriteBinary{};
    methods::ExecuterClassPsisFileReadBinary executerInstancePsisFileReadBinary{};
    methods::ExecuterClassPsisFileSync executerInstancePsisFileSync{};
};

} // namespace skeleton
} // namespace psis
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
