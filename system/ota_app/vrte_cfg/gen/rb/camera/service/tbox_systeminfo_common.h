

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
 * \\file  tbox_systeminfo_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TBOX_SystemInfo
 *
 */
#ifndef RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_H_INCLUDED
#define RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_enum_antstate.h"
#include "impl_type_enum_kl15state.h"
#include "impl_type_enum_micstate.h"
#include "impl_type_enum_simcardregistraionstatus.h"
#include "impl_type_enum_spkstate.h"
#include "impl_type_enum_tspconnectionstate.h"
#include "impl_type_enum_vehiclediag.h"
#include "impl_type_enum_workmodel.h"
#include "impl_type_strvar_canconfig.h"
#include "impl_type_strvar_imeiinfo.h"
#include "impl_type_strvar_vin.h"
#include "impl_type_struct_certificateissuedmark.h"
#include "impl_type_struct_currenmonthtalktime.h"
#include "impl_type_struct_vehiclediagstatus.h"
#include "impl_type_struct_blemoduleinfo.h"
#include "impl_type_struct_cellinfo.h"
#include "impl_type_struct_ecuversion.h"
#include "impl_type_struct_networkstatus.h"
#include "impl_type_struct_setcallnumber1.h"
#include "impl_type_struct_setcallnumber2.h"
#include "impl_type_struct_simcardinfo.h"
#include "impl_type_struct_tboxversioninfo.h"
#include "impl_type_arrfix_callnumberlist.h"


namespace rb {
namespace camera {
namespace service {

/**
 * Definition of output structures for methods.
 */
/** Output structure for RR_TBoxVersionInfo. **/
using OutputRR_TBoxVersionInfo = struct OutputRR_TBoxVersionInfo {
	  Struct_TBOXVersionInfo ret{};
	};
/** Output structure for RR_BleModuleInfo. **/
using OutputRR_BleModuleInfo = struct OutputRR_BleModuleInfo {
	  Struct_BleModuleInfo ret{};
	};
/** Output structure for RR_VIN. **/
using OutputRR_VIN = struct OutputRR_VIN {
	  StrVar_VIN ret{};
	};
/** Output structure for RR_SIMCardinfo. **/
using OutputRR_SIMCardinfo = struct OutputRR_SIMCardinfo {
	  Struct_SIMCardinfo ret{};
	};
/** Output structure for RR_IMEIInfo. **/
using OutputRR_IMEIInfo = struct OutputRR_IMEIInfo {
	  StrVar_IMEIInfo ret{};
	};
/** Output structure for RR_CallNumberList. **/
using OutputRR_CallNumberList = struct OutputRR_CallNumberList {
	  ArrFix_CallNumberList ret{};
	};
/** Output structure for RR_WorkModel. **/
using OutputRR_WorkModel = struct OutputRR_WorkModel {
	  Enum_WorkModel ret{};
	};
/** Output structure for RR_CertificateIssuedMark. **/
using OutputRR_CertificateIssuedMark = struct OutputRR_CertificateIssuedMark {
	  Struct_CertificateIssuedMark ret{};
	};
/** Output structure for RR_SetCallNumber. **/
using OutputRR_SetCallNumber = struct OutputRR_SetCallNumber {
	  Struct_SetCallNumber2 ret{};
	};
/** Output structure for RR_Cellinfo. **/
using OutputRR_Cellinfo = struct OutputRR_Cellinfo {
	  Struct_Cellinfo ret{};
	};
/** Output structure for RR_VehicleDiag. **/
using OutputRR_VehicleDiag = struct OutputRR_VehicleDiag {
	  Enum_VehicleDiag ret{};
	};
/** Output structure for RR_CurrenMonthTalkTime. **/
using OutputRR_CurrenMonthTalkTime = struct OutputRR_CurrenMonthTalkTime {
	  Struct_CurrenMonthTalkTime ret{};
	};
/** Output structure for RR_TSPConnectionState. **/
using OutputRR_TSPConnectionState = struct OutputRR_TSPConnectionState {
	  Enum_TSPConnectionState ret{};
	};
/** Output structure for RR_MicState. **/
using OutputRR_MicState = struct OutputRR_MicState {
	  Enum_MicState ret{};
	};
/** Output structure for RR_ECUVersion. **/
using OutputRR_ECUVersion = struct OutputRR_ECUVersion {
	  Struct_ECUVersion ret{};
	};
/** Output structure for RR_CanConfig. **/
using OutputRR_CanConfig = struct OutputRR_CanConfig {
	  StrVar_CanConfig ret{};
	};
/** Output structure for RR_KL15State. **/
using OutputRR_KL15State = struct OutputRR_KL15State {
	  Enum_KL15State ret{};
	};
/** Output structure for RR_SPKState. **/
using OutputRR_SPKState = struct OutputRR_SPKState {
	  Enum_SPKState ret{};
	};
/** Output structure for RR_AntState. **/
using OutputRR_AntState = struct OutputRR_AntState {
	  Enum_AntState ret{};
	};
/** Output structure for RR_SimCardRegistraionSts. **/
using OutputRR_SimCardRegistraionSts = struct OutputRR_SimCardRegistraionSts {
	  Enum_SimCardRegistraionStatus ret{};
	};

class TBOX_SystemInfo
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.TBOX_SystemInfo")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
