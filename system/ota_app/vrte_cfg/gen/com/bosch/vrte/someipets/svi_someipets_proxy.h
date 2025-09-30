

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
 * \\file  svi_someipets_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_SomeipEts
 *
 */ 
#ifndef COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_PROXY_INCLUDED
#define COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_PROXY_INCLUDED


#include "com/bosch/vrte/someipets/svi_someipets_common.h"
#include "service_deployment/Proxy.hpp"

#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyField.hpp"
#include "ara/com/ProxyMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace vrte 
{
namespace someipets 
{
namespace proxy
{ 

namespace events
{
using TestEventUINT8 = ara::com::ProxyEvent<uint8_t>;

using TestEventUINT8Array = ara::com::ProxyEvent<UINT8_Vector>;

using TestEventUINT8E2E = ara::com::ProxyEvent<uint8_t>;

using TestEventUINT8Reliable = ara::com::ProxyEvent<uint8_t>;

using TestEventUINT8Multicast = ara::com::ProxyEvent<uint8_t>;

} // namespace events

namespace methods
{
using CheckByteOrder = ara::com::ProxyMethod<OutputcheckByteOrder, uint8_t, uint16_t>;
using ClientServiceActivate = ara::com::ProxyMethod<OutputclientServiceActivate, uint8_t>;
using ClientServiceDeactivate = ara::com::ProxyMethod<OutputclientServiceDeactivate, uint8_t>;
using ClientServiceSubscribeEventGroup = ara::com::ProxyMethod<OutputclientServiceSubscribeEventGroup, uint32_t, uint32_t>;
using EchoCommonDataTypes = ara::com::ProxyMethod<OutputechoCommonDataTypes, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>;
using EchoENUM = ara::com::ProxyMethod<OutputechoENUM, uint8_t>;
using EchoFLOAT64 = ara::com::ProxyMethod<OutputechoFLOAT64, double>;
using EchoINT64 = ara::com::ProxyMethod<OutputechoINT64, int64_t>;
using EchoINT8 = ara::com::ProxyMethod<OutputechoINT8, int8_t>;
using EchoStaticUINT8Array = ara::com::ProxyMethod<OutputechoStaticUINT8Array, UINT8_Array>;
using EchoUINT8 = ara::com::ProxyMethod<OutputechoUINT8, uint8_t>;
using EchoUINT8Array = ara::com::ProxyMethod<OutputechoUINT8Array, UINT8_Vector>;
using EchoUINT8Array8BitLength = ara::com::ProxyMethod<OutputechoUINT8Array8BitLength, UINT8_Vector>;
using EchoUINT8Array16BitLength = ara::com::ProxyMethod<OutputechoUINT8Array16BitLength, UINT8_Vector>;
using EchoUINT8Array2Dim = ara::com::ProxyMethod<OutputechoUINT8Array2Dim, UINT8_Vector2Dim>;
using EchoUINT8ArrayMinSize = ara::com::ProxyMethod<OutputechoUINT8ArrayMinSize, UINT8_Vector>;
using EchoUINT8E2E = ara::com::ProxyMethod<OutputechoUINT8E2E, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>;
using EchoUINT8RELIABLE = ara::com::ProxyMethod<OutputechoUINT8RELIABLE, uint8_t>;
using EchoUNION = ara::com::ProxyMethod<OutputechoUNION, UNION_Type>;
using EchoUTF16DYNAMIC = ara::com::ProxyMethod<OutputechoUTF16DYNAMIC, string>;
using EchoUTF16FIXED = ara::com::ProxyMethod<OutputechoUTF16FIXED, string>;
using EchoUTF8DYNAMIC = ara::com::ProxyMethod<OutputechoUTF8DYNAMIC, string>;
using EchoUTF8FIXED = ara::com::ProxyMethod<OutputechoUTF8FIXED, string>;
using ResetInterface = ara::com::ProxyMethod<OutputresetInterface>;
using SuspendInterface = ara::com::ProxyMethod<OutputsuspendInterface, uint32_t, uint32_t>;
using TriggerEventUINT8 = ara::com::ProxyMethod<OutputtriggerEventUINT8, uint32_t, uint32_t, uint32_t>;
using TriggerEventUINT8Array = ara::com::ProxyMethod<OutputtriggerEventUINT8Array, uint32_t, uint32_t, uint32_t>;
using TriggerEventUINT8E2E = ara::com::ProxyMethod<OutputtriggerEventUINT8E2E, uint32_t, uint32_t, uint32_t>;
using TriggerEventUINT8Reliable = ara::com::ProxyMethod<OutputtriggerEventUINT8Reliable, uint32_t, uint32_t, uint32_t>;
using TriggerEventUINT8Multicast = ara::com::ProxyMethod<OutputtriggerEventUINT8Multicast, uint32_t, uint32_t, uint32_t>;
using ClientServiceGetLastValueOfEventTCP = ara::com::ProxyMethod<OutputclientServiceGetLastValueOfEventTCP>;
using ClientServiceGetLastValueOfEventUDPUnicast = ara::com::ProxyMethod<OutputclientServiceGetLastValueOfEventUDPUnicast>;
using ClientServiceGetLastValueOfEventUDPMulticast = ara::com::ProxyMethod<OutputclientServiceGetLastValueOfEventUDPMulticast>;
using EchoBitfields = ara::com::ProxyMethod<OutputechoBitfields, uint8_t, uint16_t, uint32_t>;
} // namespace methods

namespace fields
{
// using InterfaceVersion = ara::com::ProxyField<uint8_t, true, false, true>;
using InterfaceVersion = ara::com::ProxyField<uint8_t>;
// using TestFieldUINT8 = ara::com::ProxyField<uint8_t, true, true, true>;
using TestFieldUINT8 = ara::com::ProxyField<uint8_t>;
// using TestFieldUINT8Array = ara::com::ProxyField<UINT8_Vector, true, true, true>;
using TestFieldUINT8Array = ara::com::ProxyField<UINT8_Vector>;
// using TestFieldUINT8Reliable = ara::com::ProxyField<uint8_t, true, true, true>;
using TestFieldUINT8Reliable = ara::com::ProxyField<uint8_t>;
} // namespace fields


class Svi_SomeipEtsProxy : private ::com::service_deployment::Proxy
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
    explicit Svi_SomeipEtsProxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~Svi_SomeipEtsProxy() override;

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
        ara::com::FindServiceHandler<Svi_SomeipEtsProxy::HandleType> handler,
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
        ara::com::FindServiceHandler<Svi_SomeipEtsProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    using BaseClass::StopFindService;
       
    /* Events */
    events::TestEventUINT8 TestEventUINT8{};  
    events::TestEventUINT8Array TestEventUINT8Array{};  
    events::TestEventUINT8E2E TestEventUINT8E2E{};  
    events::TestEventUINT8Reliable TestEventUINT8Reliable{};  
    events::TestEventUINT8Multicast TestEventUINT8Multicast{};  
    /* Methods */ 
    methods::CheckByteOrder checkByteOrder{};  
    methods::ClientServiceActivate clientServiceActivate{};  
    methods::ClientServiceDeactivate clientServiceDeactivate{};  
    methods::ClientServiceSubscribeEventGroup clientServiceSubscribeEventGroup{};  
    methods::EchoCommonDataTypes echoCommonDataTypes{};  
    methods::EchoENUM echoENUM{};  
    methods::EchoFLOAT64 echoFLOAT64{};  
    methods::EchoINT64 echoINT64{};  
    methods::EchoINT8 echoINT8{};  
    methods::EchoStaticUINT8Array echoStaticUINT8Array{};  
    methods::EchoUINT8 echoUINT8{};  
    methods::EchoUINT8Array echoUINT8Array{};  
    methods::EchoUINT8Array8BitLength echoUINT8Array8BitLength{};  
    methods::EchoUINT8Array16BitLength echoUINT8Array16BitLength{};  
    methods::EchoUINT8Array2Dim echoUINT8Array2Dim{};  
    methods::EchoUINT8ArrayMinSize echoUINT8ArrayMinSize{};  
    methods::EchoUINT8E2E echoUINT8E2E{};  
    methods::EchoUINT8RELIABLE echoUINT8RELIABLE{};  
    methods::EchoUNION echoUNION{};  
    methods::EchoUTF16DYNAMIC echoUTF16DYNAMIC{};  
    methods::EchoUTF16FIXED echoUTF16FIXED{};  
    methods::EchoUTF8DYNAMIC echoUTF8DYNAMIC{};  
    methods::EchoUTF8FIXED echoUTF8FIXED{};  
    methods::ResetInterface resetInterface{};  
    methods::SuspendInterface suspendInterface{};  
    methods::TriggerEventUINT8 triggerEventUINT8{};  
    methods::TriggerEventUINT8Array triggerEventUINT8Array{};  
    methods::TriggerEventUINT8E2E triggerEventUINT8E2E{};  
    methods::TriggerEventUINT8Reliable triggerEventUINT8Reliable{};  
    methods::TriggerEventUINT8Multicast triggerEventUINT8Multicast{};  
    methods::ClientServiceGetLastValueOfEventTCP clientServiceGetLastValueOfEventTCP{};  
    methods::ClientServiceGetLastValueOfEventUDPUnicast clientServiceGetLastValueOfEventUDPUnicast{};  
    methods::ClientServiceGetLastValueOfEventUDPMulticast clientServiceGetLastValueOfEventUDPMulticast{};  
    methods::EchoBitfields echoBitfields{};  
    /* Fields */ 
    fields::InterfaceVersion InterfaceVersion{}; 
    fields::TestFieldUINT8 TestFieldUINT8{}; 
    fields::TestFieldUINT8Array TestFieldUINT8Array{}; 
    fields::TestFieldUINT8Reliable TestFieldUINT8Reliable{}; 

};

} // namespace proxy
} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com


#endif
