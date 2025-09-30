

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
 * \\file  svi_someipets_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_SomeipEts
 *
 */
#ifndef COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_H_INCLUDED
#define COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_string.h"
#include "impl_type_uint8_array.h"
#include "impl_type_uint8_vector.h"
#include "impl_type_uint8_vector2dim.h"
#include "impl_type_union_type.h"


namespace com {
namespace bosch {
namespace vrte {
namespace someipets {

/**
 * Definition of output structures for methods.
 */
/** Output structure for checkByteOrder. **/
using OutputcheckByteOrder = struct OutputcheckByteOrder {
	  uint32_t res_arg1{};
	};
/** Output structure for clientServiceActivate. **/
using OutputclientServiceActivate = void;
/** Output structure for clientServiceDeactivate. **/
using OutputclientServiceDeactivate = void;
/** Output structure for clientServiceSubscribeEventGroup. **/
using OutputclientServiceSubscribeEventGroup = void;
/** Output structure for echoCommonDataTypes. **/
using OutputechoCommonDataTypes = struct OutputechoCommonDataTypes {
	  double res_arg1{};
	  float res_arg2{};
	  int32_t res_arg3{};
	  int16_t res_arg4{};
	  int8_t res_arg5{};
	  uint32_t res_arg6{};
	  uint16_t res_arg7{};
	  uint8_t res_arg8{};
	  bool res_arg9{};
	};
/** Output structure for echoENUM. **/
using OutputechoENUM = struct OutputechoENUM {
	  uint8_t res_arg1{};
	};
/** Output structure for echoFLOAT64. **/
using OutputechoFLOAT64 = struct OutputechoFLOAT64 {
	  double res_arg1{};
	};
/** Output structure for echoINT64. **/
using OutputechoINT64 = struct OutputechoINT64 {
	  int64_t res_arg1{};
	};
/** Output structure for echoINT8. **/
using OutputechoINT8 = struct OutputechoINT8 {
	  int8_t res_arg1{};
	};
/** Output structure for echoStaticUINT8Array. **/
using OutputechoStaticUINT8Array = struct OutputechoStaticUINT8Array {
	  UINT8_Array res_arg1{};
	};
/** Output structure for echoUINT8. **/
using OutputechoUINT8 = struct OutputechoUINT8 {
	  uint8_t res_arg1{};
	};
/** Output structure for echoUINT8Array. **/
using OutputechoUINT8Array = struct OutputechoUINT8Array {
	  UINT8_Vector res_arg1{};
	};
/** Output structure for echoUINT8Array8BitLength. **/
using OutputechoUINT8Array8BitLength = struct OutputechoUINT8Array8BitLength {
	  UINT8_Vector res_arg1{};
	};
/** Output structure for echoUINT8Array16BitLength. **/
using OutputechoUINT8Array16BitLength = struct OutputechoUINT8Array16BitLength {
	  UINT8_Vector res_arg1{};
	};
/** Output structure for echoUINT8Array2Dim. **/
using OutputechoUINT8Array2Dim = struct OutputechoUINT8Array2Dim {
	  UINT8_Vector2Dim res_arg1{};
	};
/** Output structure for echoUINT8ArrayMinSize. **/
using OutputechoUINT8ArrayMinSize = struct OutputechoUINT8ArrayMinSize {
	  UINT8_Vector res_arg1{};
	};
/** Output structure for echoUINT8E2E. **/
using OutputechoUINT8E2E = struct OutputechoUINT8E2E {
	  uint32_t res_len{};
	  uint32_t res_counter{};
	  uint32_t res_dataID{};
	  uint32_t res_crc{};
	  uint8_t res_value{};
	};
/** Output structure for echoUINT8RELIABLE. **/
using OutputechoUINT8RELIABLE = struct OutputechoUINT8RELIABLE {
	  uint8_t res_arg1{};
	};
/** Output structure for echoUNION. **/
using OutputechoUNION = struct OutputechoUNION {
	  UNION_Type res_arg1{};
	};
/** Output structure for echoUTF16DYNAMIC. **/
using OutputechoUTF16DYNAMIC = struct OutputechoUTF16DYNAMIC {
	  string res_arg1{};
	};
/** Output structure for echoUTF16FIXED. **/
using OutputechoUTF16FIXED = struct OutputechoUTF16FIXED {
	  string res_arg1{};
	};
/** Output structure for echoUTF8DYNAMIC. **/
using OutputechoUTF8DYNAMIC = struct OutputechoUTF8DYNAMIC {
	  string res_arg1{};
	};
/** Output structure for echoUTF8FIXED. **/
using OutputechoUTF8FIXED = struct OutputechoUTF8FIXED {
	  string res_arg1{};
	};
/** Output structure for resetInterface. **/
using OutputresetInterface = void;
/** Output structure for suspendInterface. **/
using OutputsuspendInterface = void;
/** Output structure for triggerEventUINT8. **/
using OutputtriggerEventUINT8 = void;
/** Output structure for triggerEventUINT8Array. **/
using OutputtriggerEventUINT8Array = void;
/** Output structure for triggerEventUINT8E2E. **/
using OutputtriggerEventUINT8E2E = void;
/** Output structure for triggerEventUINT8Reliable. **/
using OutputtriggerEventUINT8Reliable = void;
/** Output structure for triggerEventUINT8Multicast. **/
using OutputtriggerEventUINT8Multicast = void;
/** Output structure for clientServiceGetLastValueOfEventTCP. **/
using OutputclientServiceGetLastValueOfEventTCP = struct OutputclientServiceGetLastValueOfEventTCP {
	  uint8_t res_arg1{};
	};
/** Output structure for clientServiceGetLastValueOfEventUDPUnicast. **/
using OutputclientServiceGetLastValueOfEventUDPUnicast = struct OutputclientServiceGetLastValueOfEventUDPUnicast {
	  uint8_t res_arg1{};
	};
/** Output structure for clientServiceGetLastValueOfEventUDPMulticast. **/
using OutputclientServiceGetLastValueOfEventUDPMulticast = struct OutputclientServiceGetLastValueOfEventUDPMulticast {
	  uint8_t res_arg1{};
	};
/** Output structure for echoBitfields. **/
using OutputechoBitfields = struct OutputechoBitfields {
	  uint8_t res_arg1{};
	  uint16_t res_arg2{};
	  uint32_t res_arg3{};
	};

class Svi_SomeipEts
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.vrte.someipets.Svi_SomeipEts")};
        return identifier;
    }
};

} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com

#endif
