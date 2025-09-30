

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
 * \\file  svi_someipets_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_SomeipEts
 *
 */
#ifndef COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_SKELETON_H_INCLUDED
#define COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_SKELETON_H_INCLUDED


#include "com/bosch/vrte/someipets/svi_someipets_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonField.hpp"
#include "ara/com/SkeletonMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace vrte 
{
namespace someipets 
{
namespace skeleton {

/** 
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     using TestEventUINT8 = ara::com::SkeletonEvent<uint8_t>;
     using TestEventUINT8Array = ara::com::SkeletonEvent<UINT8_Vector>;
     using TestEventUINT8E2E = ara::com::SkeletonEvent<uint8_t>;
     using TestEventUINT8Reliable = ara::com::SkeletonEvent<uint8_t>;
     using TestEventUINT8Multicast = ara::com::SkeletonEvent<uint8_t>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClasscheckByteOrder = ara::com::SkeletonMethod<OutputcheckByteOrder, uint8_t, uint16_t>;
using ExecuterClassclientServiceActivate = ara::com::SkeletonMethod<OutputclientServiceActivate, uint8_t>;
using ExecuterClassclientServiceDeactivate = ara::com::SkeletonMethod<OutputclientServiceDeactivate, uint8_t>;
using ExecuterClassclientServiceSubscribeEventGroup = ara::com::SkeletonMethod<OutputclientServiceSubscribeEventGroup, uint32_t, uint32_t>;
using ExecuterClassechoCommonDataTypes = ara::com::SkeletonMethod<OutputechoCommonDataTypes, bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float, double>;
using ExecuterClassechoENUM = ara::com::SkeletonMethod<OutputechoENUM, uint8_t>;
using ExecuterClassechoFLOAT64 = ara::com::SkeletonMethod<OutputechoFLOAT64, double>;
using ExecuterClassechoINT64 = ara::com::SkeletonMethod<OutputechoINT64, int64_t>;
using ExecuterClassechoINT8 = ara::com::SkeletonMethod<OutputechoINT8, int8_t>;
using ExecuterClassechoStaticUINT8Array = ara::com::SkeletonMethod<OutputechoStaticUINT8Array, UINT8_Array>;
using ExecuterClassechoUINT8 = ara::com::SkeletonMethod<OutputechoUINT8, uint8_t>;
using ExecuterClassechoUINT8Array = ara::com::SkeletonMethod<OutputechoUINT8Array, UINT8_Vector>;
using ExecuterClassechoUINT8Array8BitLength = ara::com::SkeletonMethod<OutputechoUINT8Array8BitLength, UINT8_Vector>;
using ExecuterClassechoUINT8Array16BitLength = ara::com::SkeletonMethod<OutputechoUINT8Array16BitLength, UINT8_Vector>;
using ExecuterClassechoUINT8Array2Dim = ara::com::SkeletonMethod<OutputechoUINT8Array2Dim, UINT8_Vector2Dim>;
using ExecuterClassechoUINT8ArrayMinSize = ara::com::SkeletonMethod<OutputechoUINT8ArrayMinSize, UINT8_Vector>;
using ExecuterClassechoUINT8E2E = ara::com::SkeletonMethod<OutputechoUINT8E2E, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t>;
using ExecuterClassechoUINT8RELIABLE = ara::com::SkeletonMethod<OutputechoUINT8RELIABLE, uint8_t>;
using ExecuterClassechoUNION = ara::com::SkeletonMethod<OutputechoUNION, UNION_Type>;
using ExecuterClassechoUTF16DYNAMIC = ara::com::SkeletonMethod<OutputechoUTF16DYNAMIC, string>;
using ExecuterClassechoUTF16FIXED = ara::com::SkeletonMethod<OutputechoUTF16FIXED, string>;
using ExecuterClassechoUTF8DYNAMIC = ara::com::SkeletonMethod<OutputechoUTF8DYNAMIC, string>;
using ExecuterClassechoUTF8FIXED = ara::com::SkeletonMethod<OutputechoUTF8FIXED, string>;
using ExecuterClassresetInterface = ara::com::SkeletonMethod<OutputresetInterface>;
using ExecuterClasssuspendInterface = ara::com::SkeletonMethod<OutputsuspendInterface, uint32_t, uint32_t>;
using ExecuterClasstriggerEventUINT8 = ara::com::SkeletonMethod<OutputtriggerEventUINT8, uint32_t, uint32_t, uint32_t>;
using ExecuterClasstriggerEventUINT8Array = ara::com::SkeletonMethod<OutputtriggerEventUINT8Array, uint32_t, uint32_t, uint32_t>;
using ExecuterClasstriggerEventUINT8E2E = ara::com::SkeletonMethod<OutputtriggerEventUINT8E2E, uint32_t, uint32_t, uint32_t>;
using ExecuterClasstriggerEventUINT8Reliable = ara::com::SkeletonMethod<OutputtriggerEventUINT8Reliable, uint32_t, uint32_t, uint32_t>;
using ExecuterClasstriggerEventUINT8Multicast = ara::com::SkeletonMethod<OutputtriggerEventUINT8Multicast, uint32_t, uint32_t, uint32_t>;
using ExecuterClassclientServiceGetLastValueOfEventTCP = ara::com::SkeletonMethod<OutputclientServiceGetLastValueOfEventTCP>;
using ExecuterClassclientServiceGetLastValueOfEventUDPUnicast = ara::com::SkeletonMethod<OutputclientServiceGetLastValueOfEventUDPUnicast>;
using ExecuterClassclientServiceGetLastValueOfEventUDPMulticast = ara::com::SkeletonMethod<OutputclientServiceGetLastValueOfEventUDPMulticast>;
using ExecuterClassechoBitfields = ara::com::SkeletonMethod<OutputechoBitfields, uint8_t, uint16_t, uint32_t>;
} // namespace methods

/** 
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
     // using InterfaceVersion = ara::com::SkeletonField<uint8_t, true, false, true>;
       
     
     using InterfaceVersion = ara::com::SkeletonField<uint8_t>;
     // using TestFieldUINT8 = ara::com::SkeletonField<uint8_t, true, true, true>;
       
       
     using TestFieldUINT8 = ara::com::SkeletonField<uint8_t>;
     // using TestFieldUINT8Array = ara::com::SkeletonField<UINT8_Vector, true, true, true>;
       
       
     using TestFieldUINT8Array = ara::com::SkeletonField<UINT8_Vector>;
     // using TestFieldUINT8Reliable = ara::com::SkeletonField<uint8_t, true, true, true>;
       
       
     using TestFieldUINT8Reliable = ara::com::SkeletonField<uint8_t>;
     
} // namespace fields


class Svi_SomeipEtsSkeleton : private ::com::service_deployment::SkeletonWithMethods<41> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<41>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using checkByteOrderOutput = OutputcheckByteOrder;
    using echoCommonDataTypesOutput = OutputechoCommonDataTypes;
    using echoENUMOutput = OutputechoENUM;
    using echoFLOAT64Output = OutputechoFLOAT64;
    using echoINT64Output = OutputechoINT64;
    using echoINT8Output = OutputechoINT8;
    using echoStaticUINT8ArrayOutput = OutputechoStaticUINT8Array;
    using echoUINT8Output = OutputechoUINT8;
    using echoUINT8ArrayOutput = OutputechoUINT8Array;
    using echoUINT8Array8BitLengthOutput = OutputechoUINT8Array8BitLength;
    using echoUINT8Array16BitLengthOutput = OutputechoUINT8Array16BitLength;
    using echoUINT8Array2DimOutput = OutputechoUINT8Array2Dim;
    using echoUINT8ArrayMinSizeOutput = OutputechoUINT8ArrayMinSize;
    using echoUINT8E2EOutput = OutputechoUINT8E2E;
    using echoUINT8RELIABLEOutput = OutputechoUINT8RELIABLE;
    using echoUNIONOutput = OutputechoUNION;
    using echoUTF16DYNAMICOutput = OutputechoUTF16DYNAMIC;
    using echoUTF16FIXEDOutput = OutputechoUTF16FIXED;
    using echoUTF8DYNAMICOutput = OutputechoUTF8DYNAMIC;
    using echoUTF8FIXEDOutput = OutputechoUTF8FIXED;
    using clientServiceGetLastValueOfEventTCPOutput = OutputclientServiceGetLastValueOfEventTCP;
    using clientServiceGetLastValueOfEventUDPUnicastOutput = OutputclientServiceGetLastValueOfEventUDPUnicast;
    using clientServiceGetLastValueOfEventUDPMulticastOutput = OutputclientServiceGetLastValueOfEventUDPMulticast;
    using echoBitfieldsOutput = OutputechoBitfields;
    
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
    Svi_SomeipEtsSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Svi_SomeipEtsSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Svi_SomeipEtsSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~Svi_SomeipEtsSkeleton() override;
            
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
    events::TestEventUINT8 TestEventUINT8{};
    events::TestEventUINT8Array TestEventUINT8Array{};
    events::TestEventUINT8E2E TestEventUINT8E2E{};
    events::TestEventUINT8Reliable TestEventUINT8Reliable{};
    events::TestEventUINT8Multicast TestEventUINT8Multicast{};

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
      virtual ara::core::Future<OutputcheckByteOrder> checkByteOrder(const uint8_t req_arg1,  const uint16_t req_arg2) = 0;
      virtual ara::core::Future<OutputclientServiceActivate> clientServiceActivate(const uint8_t delay) = 0;
      virtual ara::core::Future<OutputclientServiceDeactivate> clientServiceDeactivate(const uint8_t delay) = 0;
      virtual ara::core::Future<OutputclientServiceSubscribeEventGroup> clientServiceSubscribeEventGroup(const uint32_t delay,  const uint32_t duration) = 0;
      virtual ara::core::Future<OutputechoCommonDataTypes> echoCommonDataTypes(const bool req_arg1,  const uint8_t req_arg2,  const uint16_t req_arg3,  const uint32_t req_arg4,  const int8_t req_arg5,  const int16_t req_arg6,  const int32_t req_arg7,  const float req_arg8,  const double req_arg9) = 0;
      virtual ara::core::Future<OutputechoENUM> echoENUM(const uint8_t req_arg1) = 0;
      virtual ara::core::Future<OutputechoFLOAT64> echoFLOAT64(const double req_arg1) = 0;
      virtual ara::core::Future<OutputechoINT64> echoINT64(const int64_t req_arg1) = 0;
      virtual ara::core::Future<OutputechoINT8> echoINT8(const int8_t req_arg1) = 0;
      virtual ara::core::Future<OutputechoStaticUINT8Array> echoStaticUINT8Array(const UINT8_Array req_arg1) = 0;
      virtual ara::core::Future<OutputechoUINT8> echoUINT8(const uint8_t req_arg1) = 0;
      virtual ara::core::Future<OutputechoUINT8Array> echoUINT8Array(const UINT8_Vector req_arg1) = 0;
      virtual ara::core::Future<OutputechoUINT8Array8BitLength> echoUINT8Array8BitLength(const UINT8_Vector req_arg1) = 0;
      virtual ara::core::Future<OutputechoUINT8Array16BitLength> echoUINT8Array16BitLength(const UINT8_Vector req_arg1) = 0;
      virtual ara::core::Future<OutputechoUINT8Array2Dim> echoUINT8Array2Dim(const UINT8_Vector2Dim req_arg1) = 0;
      virtual ara::core::Future<OutputechoUINT8ArrayMinSize> echoUINT8ArrayMinSize(const UINT8_Vector req_arg1) = 0;
      virtual ara::core::Future<OutputechoUINT8E2E> echoUINT8E2E(const uint32_t req_len,  const uint32_t req_counter,  const uint32_t req_dataID,  const uint32_t req_crc,  const uint8_t req_value) = 0;
      virtual ara::core::Future<OutputechoUINT8RELIABLE> echoUINT8RELIABLE(const uint8_t req_arg1) = 0;
      virtual ara::core::Future<OutputechoUNION> echoUNION(const UNION_Type req_arg1) = 0;
      virtual ara::core::Future<OutputechoUTF16DYNAMIC> echoUTF16DYNAMIC(const string req_arg1) = 0;
      virtual ara::core::Future<OutputechoUTF16FIXED> echoUTF16FIXED(const string req_arg1) = 0;
      virtual ara::core::Future<OutputechoUTF8DYNAMIC> echoUTF8DYNAMIC(const string req_arg1) = 0;
      virtual ara::core::Future<OutputechoUTF8FIXED> echoUTF8FIXED(const string req_arg1) = 0;
      virtual ara::core::Future<OutputresetInterface> resetInterface() = 0;
      virtual ara::core::Future<OutputsuspendInterface> suspendInterface(const uint32_t delay,  const uint32_t duration) = 0;
      virtual ara::core::Future<OutputtriggerEventUINT8> triggerEventUINT8(const uint32_t delay,  const uint32_t duration,  const uint32_t debounceTime) = 0;
      virtual ara::core::Future<OutputtriggerEventUINT8Array> triggerEventUINT8Array(const uint32_t delay,  const uint32_t duration,  const uint32_t debounceTime) = 0;
      virtual ara::core::Future<OutputtriggerEventUINT8E2E> triggerEventUINT8E2E(const uint32_t delay,  const uint32_t duration,  const uint32_t debounceTime) = 0;
      virtual ara::core::Future<OutputtriggerEventUINT8Reliable> triggerEventUINT8Reliable(const uint32_t delay,  const uint32_t duration,  const uint32_t debounceTime) = 0;
      virtual ara::core::Future<OutputtriggerEventUINT8Multicast> triggerEventUINT8Multicast(const uint32_t delay,  const uint32_t duration,  const uint32_t debounceTime) = 0;
      virtual ara::core::Future<OutputclientServiceGetLastValueOfEventTCP> clientServiceGetLastValueOfEventTCP() = 0;
      virtual ara::core::Future<OutputclientServiceGetLastValueOfEventUDPUnicast> clientServiceGetLastValueOfEventUDPUnicast() = 0;
      virtual ara::core::Future<OutputclientServiceGetLastValueOfEventUDPMulticast> clientServiceGetLastValueOfEventUDPMulticast() = 0;
      virtual ara::core::Future<OutputechoBitfields> echoBitfields(const uint8_t req_arg1,  const uint16_t req_arg2,  const uint32_t req_arg3) = 0;

    /* Fields */
    fields::InterfaceVersion InterfaceVersion{};  
    fields::TestFieldUINT8 TestFieldUINT8{};  
    fields::TestFieldUINT8Array TestFieldUINT8Array{};  
    fields::TestFieldUINT8Reliable TestFieldUINT8Reliable{};  

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClasscheckByteOrder executerInstancecheckByteOrder{};
    methods::ExecuterClassclientServiceActivate executerInstanceclientServiceActivate{};
    methods::ExecuterClassclientServiceDeactivate executerInstanceclientServiceDeactivate{};
    methods::ExecuterClassclientServiceSubscribeEventGroup executerInstanceclientServiceSubscribeEventGroup{};
    methods::ExecuterClassechoCommonDataTypes executerInstanceechoCommonDataTypes{};
    methods::ExecuterClassechoENUM executerInstanceechoENUM{};
    methods::ExecuterClassechoFLOAT64 executerInstanceechoFLOAT64{};
    methods::ExecuterClassechoINT64 executerInstanceechoINT64{};
    methods::ExecuterClassechoINT8 executerInstanceechoINT8{};
    methods::ExecuterClassechoStaticUINT8Array executerInstanceechoStaticUINT8Array{};
    methods::ExecuterClassechoUINT8 executerInstanceechoUINT8{};
    methods::ExecuterClassechoUINT8Array executerInstanceechoUINT8Array{};
    methods::ExecuterClassechoUINT8Array8BitLength executerInstanceechoUINT8Array8BitLength{};
    methods::ExecuterClassechoUINT8Array16BitLength executerInstanceechoUINT8Array16BitLength{};
    methods::ExecuterClassechoUINT8Array2Dim executerInstanceechoUINT8Array2Dim{};
    methods::ExecuterClassechoUINT8ArrayMinSize executerInstanceechoUINT8ArrayMinSize{};
    methods::ExecuterClassechoUINT8E2E executerInstanceechoUINT8E2E{};
    methods::ExecuterClassechoUINT8RELIABLE executerInstanceechoUINT8RELIABLE{};
    methods::ExecuterClassechoUNION executerInstanceechoUNION{};
    methods::ExecuterClassechoUTF16DYNAMIC executerInstanceechoUTF16DYNAMIC{};
    methods::ExecuterClassechoUTF16FIXED executerInstanceechoUTF16FIXED{};
    methods::ExecuterClassechoUTF8DYNAMIC executerInstanceechoUTF8DYNAMIC{};
    methods::ExecuterClassechoUTF8FIXED executerInstanceechoUTF8FIXED{};
    methods::ExecuterClassresetInterface executerInstanceresetInterface{};
    methods::ExecuterClasssuspendInterface executerInstancesuspendInterface{};
    methods::ExecuterClasstriggerEventUINT8 executerInstancetriggerEventUINT8{};
    methods::ExecuterClasstriggerEventUINT8Array executerInstancetriggerEventUINT8Array{};
    methods::ExecuterClasstriggerEventUINT8E2E executerInstancetriggerEventUINT8E2E{};
    methods::ExecuterClasstriggerEventUINT8Reliable executerInstancetriggerEventUINT8Reliable{};
    methods::ExecuterClasstriggerEventUINT8Multicast executerInstancetriggerEventUINT8Multicast{};
    methods::ExecuterClassclientServiceGetLastValueOfEventTCP executerInstanceclientServiceGetLastValueOfEventTCP{};
    methods::ExecuterClassclientServiceGetLastValueOfEventUDPUnicast executerInstanceclientServiceGetLastValueOfEventUDPUnicast{};
    methods::ExecuterClassclientServiceGetLastValueOfEventUDPMulticast executerInstanceclientServiceGetLastValueOfEventUDPMulticast{};
    methods::ExecuterClassechoBitfields executerInstanceechoBitfields{};
};

} // namespace skeleton
} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com
#endif
