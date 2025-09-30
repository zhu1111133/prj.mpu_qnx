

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
 * \\file  eincinterface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EincInterface
 *
 */ 
#ifndef COM_BOSCH_WAVE3_EINC_EINCINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_EINC_EINCINTERFACE_PROXY_INCLUDED


#include "com/bosch/wave3/einc/eincinterface_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace einc 
{
namespace proxy
{ 

namespace events
{
using EventIncData = ara::com::ProxyEvent<IncData>;

using EventIncStatus = ara::com::ProxyEvent<IncStatus>;

using EventIncStatusMasterMcuInd = ara::com::ProxyEvent<IncStatusMasterMcuInd>;

using EventIncStatusSlaveMcuInd = ara::com::ProxyEvent<IncStatusSlaveMcuInd>;

using EventCyclicMsgTimeoutInd = ara::com::ProxyEvent<CyclicMsgTimeoutInd>;

} // namespace events

namespace methods
{
using MethodSendIncDataAsync = ara::com::ProxyMethod<OutputMethodSendIncDataAsync, uint8_t, string, uint8_t, vector_uint8_t>;
using MethodSendIncDataSync = ara::com::ProxyMethod<OutputMethodSendIncDataSync, uint8_t, string, uint8_t, vector_uint8_t>;
} // namespace methods



class EincInterfaceProxy : private ::com::service_deployment::Proxy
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
    explicit EincInterfaceProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~EincInterfaceProxy() override;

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
        ara::com::FindServiceHandler<EincInterfaceProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<EincInterfaceProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::EventIncData EventIncData{};  
    events::EventIncStatus EventIncStatus{};  
    events::EventIncStatusMasterMcuInd EventIncStatusMasterMcuInd{};  
    events::EventIncStatusSlaveMcuInd EventIncStatusSlaveMcuInd{};  
    events::EventCyclicMsgTimeoutInd EventCyclicMsgTimeoutInd{};  
    /* Methods */ 
    methods::MethodSendIncDataAsync MethodSendIncDataAsync{};  
    methods::MethodSendIncDataSync MethodSendIncDataSync{};  

};

} // namespace proxy
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
