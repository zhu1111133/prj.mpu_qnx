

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
 * \\file  psisinterface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PsisInterface
 *
 */ 
#ifndef COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_PROXY_INCLUDED


#include "com/bosch/wave3/psis/psisinterface_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace psis 
{
namespace proxy
{ 

namespace events
{
using KeyUpdateEvent = ara::com::ProxyEvent<PsisKeyUpdate>;

} // namespace events

namespace methods
{
using PsisWriteKey = ara::com::ProxyMethod<OutputPsisWriteKey, PsisKeyWriteReq>;
using PsisReadKey = ara::com::ProxyMethod<OutputPsisReadKey, PsisKeyReadReq>;
using PsisResetKey = ara::com::ProxyMethod<OutputPsisResetKey, PsisKeyResetReq>;
using PsisResetModule = ara::com::ProxyMethod<OutputPsisResetModule, string>;
using PsisResetLevel = ara::com::ProxyMethod<OutputPsisResetLevel, PsisResetType>;
using PsisProgKey = ara::com::ProxyMethod<OutputPsisProgKey, PsisKeyWriteReq>;
using PsisOpenFile = ara::com::ProxyMethod<OutputPsisOpenFile, PsisFileOpenReq>;
using PsisDeleteFile = ara::com::ProxyMethod<OutputPsisDeleteFile, PsisFileCommonReq>;
using PsisResetFile = ara::com::ProxyMethod<OutputPsisResetFile, PsisFileCommonReq>;
using PsisFileExists = ara::com::ProxyMethod<OutputPsisFileExists, PsisFileCommonReq>;
using PsisGetFilePosition = ara::com::ProxyMethod<OutputPsisGetFilePosition, PsisFileCommonReq>;
using PsisGetFileSize = ara::com::ProxyMethod<OutputPsisGetFileSize, PsisFileCommonReq>;
using PsisFileWriteText = ara::com::ProxyMethod<OutputPsisFileWriteText, PsisFileWriteTextReq>;
using PsisFileReadText = ara::com::ProxyMethod<OutputPsisFileReadText, PsisFileReadReq>;
using PsisFileWriteBinary = ara::com::ProxyMethod<OutputPsisFileWriteBinary, PsisFileWriteBinaryReq>;
using PsisFileReadBinary = ara::com::ProxyMethod<OutputPsisFileReadBinary, PsisFileReadReq>;
using PsisFileSync = ara::com::ProxyMethod<OutputPsisFileSync, PsisFileCommonReq>;
} // namespace methods



class PsisInterfaceProxy : private ::com::service_deployment::Proxy
{
    using BaseClass = ::com::service_deployment::Proxy;

public: 
    /**
     * @brief The Proxy's HandleType.
     */
    using HandleType = ::com::ServiceHandle;
    
    /**
     * @brief Construct the proxy with a handle.
     *
     * @param handle The identification of the service the proxy should represent,
     * obtained via (Start-)FindService.
     * 
     * @remark
     * @ID{[SWS_CM_00131]}
     */
    explicit PsisInterfaceProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~PsisInterfaceProxy() override;

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a list of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00122]}
     */
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::com::InstanceIdentifier instance);

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a list of of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00622]}
     */
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::core::InstanceSpecifier instance);

    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00123]}
     */
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<PsisInterfaceProxy::HandleType> handler,
        ara::com::InstanceIdentifier instance);
       
    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00623]}
     */
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<PsisInterfaceProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::KeyUpdateEvent KeyUpdateEvent{};  
    /* Methods */ 
    methods::PsisWriteKey PsisWriteKey{};  
    methods::PsisReadKey PsisReadKey{};  
    methods::PsisResetKey PsisResetKey{};  
    methods::PsisResetModule PsisResetModule{};  
    methods::PsisResetLevel PsisResetLevel{};  
    methods::PsisProgKey PsisProgKey{};  
    methods::PsisOpenFile PsisOpenFile{};  
    methods::PsisDeleteFile PsisDeleteFile{};  
    methods::PsisResetFile PsisResetFile{};  
    methods::PsisFileExists PsisFileExists{};  
    methods::PsisGetFilePosition PsisGetFilePosition{};  
    methods::PsisGetFileSize PsisGetFileSize{};  
    methods::PsisFileWriteText PsisFileWriteText{};  
    methods::PsisFileReadText PsisFileReadText{};  
    methods::PsisFileWriteBinary PsisFileWriteBinary{};  
    methods::PsisFileReadBinary PsisFileReadBinary{};  
    methods::PsisFileSync PsisFileSync{};  

};

} // namespace proxy
} // namespace psis
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
