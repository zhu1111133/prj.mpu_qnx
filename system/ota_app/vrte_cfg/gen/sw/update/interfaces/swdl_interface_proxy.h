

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
 * \\file  swdl_interface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Swdl_Interface
 *
 */ 
#ifndef SW_UPDATE_INTERFACES_SWDL_INTERFACE_PROXY_INCLUDED
#define SW_UPDATE_INTERFACES_SWDL_INTERFACE_PROXY_INCLUDED


#include "sw/update/interfaces/swdl_interface_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyMethod.hpp"

namespace sw 
{
namespace update 
{
namespace interfaces 
{
namespace proxy
{ 


namespace methods
{
using ReadDataById = ara::com::ProxyMethod<OutputReadDataById, uint16_t>;
using WriteDataById = ara::com::ProxyMethod<OutputWriteDataById, uint16_t, sw::update::interfaces::VectorUint8Type>;
using RoutineControl = ara::com::ProxyMethod<OutputRoutineControl, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>;
using TransferDataRequest = ara::com::ProxyMethod<OutputTransferDataRequest, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>;
using TransferData = ara::com::ProxyMethod<OutputTransferData, sw::update::interfaces::VectorUint8Type>;
using TransferExit = ara::com::ProxyMethod<OutputTransferExit>;
using FileTransferUpload = ara::com::ProxyMethod<OutputFileTransferUpload, string>;
using FileTransferDelete = ara::com::ProxyMethod<OutputFileTransferDelete, string>;
} // namespace methods



class Swdl_InterfaceProxy : private ::com::service_deployment::Proxy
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
    explicit Swdl_InterfaceProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~Swdl_InterfaceProxy() override;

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
        ara::com::FindServiceHandler<Swdl_InterfaceProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<Swdl_InterfaceProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Methods */ 
    methods::ReadDataById ReadDataById{};  
    methods::WriteDataById WriteDataById{};  
    methods::RoutineControl RoutineControl{};  
    methods::TransferDataRequest TransferDataRequest{};  
    methods::TransferData TransferData{};  
    methods::TransferExit TransferExit{};  
    methods::FileTransferUpload FileTransferUpload{};  
    methods::FileTransferDelete FileTransferDelete{};  

};

} // namespace proxy
} // namespace interfaces
} // namespace update
} // namespace sw


#endif
