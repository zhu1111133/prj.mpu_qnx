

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
 * \\file  esminterface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EsmInterface
 *
 */ 
#ifndef COM_BOSCH_WAVE3_ESM_ESMINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_ESM_ESMINTERFACE_PROXY_INCLUDED


#include "com/bosch/wave3/esm/esminterface_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace esm 
{
namespace proxy
{ 


namespace methods
{
using GetEsmSwitchFwVersion = ara::com::ProxyMethod<OutputGetEsmSwitchFwVersion>;
using GetSwitchEfuseStatus = ara::com::ProxyMethod<OutputGetSwitchEfuseStatus>;
using GetPortLinkStatus = ara::com::ProxyMethod<OutputGetPortLinkStatus, vector_uint8_t>;
using GetPortCurSqiValue = ara::com::ProxyMethod<OutputGetPortCurSqiValue, vector_uint8_t>;
using GetPortMinSqiValue = ara::com::ProxyMethod<OutputGetPortMinSqiValue, vector_uint8_t>;
using GetPortPolarityStatus = ara::com::ProxyMethod<OutputGetPortPolarityStatus, vector_uint8_t>;
using GetPortMode = ara::com::ProxyMethod<OutputGetPortMode, vector_uint8_t>;
using SetPortMode = ara::com::ProxyMethod<OutputSetPortMode, vector_uint8_t, vector_PortMode>;
using GetPortSpeed = ara::com::ProxyMethod<OutputGetPortSpeed, vector_uint8_t>;
using SetPortSpeed = ara::com::ProxyMethod<OutputSetPortSpeed, vector_uint8_t, vector_PortSpeed>;
using GetPortTestMode = ara::com::ProxyMethod<OutputGetPortTestMode, vector_uint8_t>;
using SetPortTestMode = ara::com::ProxyMethod<OutputSetPortTestMode, vector_uint8_t, vector_uint8_t>;
using GetPortLineStatus = ara::com::ProxyMethod<OutputGetPortLineStatus, vector_uint8_t>;
using GetPortDropPktNum = ara::com::ProxyMethod<OutputGetPortDropPktNum, vector_uint8_t>;
using EnableTcpdump = ara::com::ProxyMethod<OutputEnableTcpdump, uint8_t, uint16_t>;
using DisableTcpDump = ara::com::ProxyMethod<OutputDisableTcpDump>;
using EnableSwitchPortMirror = ara::com::ProxyMethod<OutputEnableSwitchPortMirror, uint8_t, uint16_t, uint16_t>;
using DisableSwitchPortMirror = ara::com::ProxyMethod<OutputDisableSwitchPortMirror>;
using GetPortMibStatistics = ara::com::ProxyMethod<OutputGetPortMibStatistics, uint8_t>;
using GetSwitchATU = ara::com::ProxyMethod<OutputGetSwitchATU>;
using GetMgbe0_0WorkState = ara::com::ProxyMethod<OutputGetMgbe0_0WorkState>;
using ReadSwitchReg = ara::com::ProxyMethod<OutputReadSwitchReg, uint8_t, uint16_t>;
using WriteSwitchReg = ara::com::ProxyMethod<OutputWriteSwitchReg, uint8_t, uint16_t, uint32_t>;
using ReadPhyReg = ara::com::ProxyMethod<OutputReadPhyReg, uint8_t, uint8_t, uint16_t>;
using WritePhyReg = ara::com::ProxyMethod<OutputWritePhyReg, uint8_t, uint8_t, uint16_t, uint32_t>;
using ReadPortFramLoseRate = ara::com::ProxyMethod<OutputReadPortFramLoseRate, vector_uint8_t>;
using EthWildcardCmd = ara::com::ProxyMethod<OutputEthWildcardCmd, string>;
using SwitchFwUpdate = ara::com::ProxyMethod<OutputSwitchFwUpdate, string>;
using GetSwitchFwUpdateState = ara::com::ProxyMethod<OutputGetSwitchFwUpdateState>;
} // namespace methods



class EsmInterfaceProxy : private ::com::service_deployment::Proxy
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
    explicit EsmInterfaceProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~EsmInterfaceProxy() override;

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
        ara::com::FindServiceHandler<EsmInterfaceProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<EsmInterfaceProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Methods */ 
    methods::GetEsmSwitchFwVersion GetEsmSwitchFwVersion{};  
    methods::GetSwitchEfuseStatus GetSwitchEfuseStatus{};  
    methods::GetPortLinkStatus GetPortLinkStatus{};  
    methods::GetPortCurSqiValue GetPortCurSqiValue{};  
    methods::GetPortMinSqiValue GetPortMinSqiValue{};  
    methods::GetPortPolarityStatus GetPortPolarityStatus{};  
    methods::GetPortMode GetPortMode{};  
    methods::SetPortMode SetPortMode{};  
    methods::GetPortSpeed GetPortSpeed{};  
    methods::SetPortSpeed SetPortSpeed{};  
    methods::GetPortTestMode GetPortTestMode{};  
    methods::SetPortTestMode SetPortTestMode{};  
    methods::GetPortLineStatus GetPortLineStatus{};  
    methods::GetPortDropPktNum GetPortDropPktNum{};  
    methods::EnableTcpdump EnableTcpdump{};  
    methods::DisableTcpDump DisableTcpDump{};  
    methods::EnableSwitchPortMirror EnableSwitchPortMirror{};  
    methods::DisableSwitchPortMirror DisableSwitchPortMirror{};  
    methods::GetPortMibStatistics GetPortMibStatistics{};  
    methods::GetSwitchATU GetSwitchATU{};  
    methods::GetMgbe0_0WorkState GetMgbe0_0WorkState{};  
    methods::ReadSwitchReg ReadSwitchReg{};  
    methods::WriteSwitchReg WriteSwitchReg{};  
    methods::ReadPhyReg ReadPhyReg{};  
    methods::WritePhyReg WritePhyReg{};  
    methods::ReadPortFramLoseRate ReadPortFramLoseRate{};  
    methods::EthWildcardCmd EthWildcardCmd{};  
    methods::SwitchFwUpdate SwitchFwUpdate{};  
    methods::GetSwitchFwUpdateState GetSwitchFwUpdateState{};  

};

} // namespace proxy
} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
