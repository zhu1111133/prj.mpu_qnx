#ifndef IMPL_TYPE_EVENTID_TYPE_H
#define IMPL_TYPE_EVENTID_TYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_eventid_type.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using EventID_type = enum class EventID_type:uint16_t {
                        /**********************************************
                         * 2025-01-06 14:43A CORE NETCOM
                         * 2025-01-06 14:43A CORE NETCOM
                         */
                        FAULT_FRL_LCR_Hdr_BlockCount = 0U, 
                        FAULT_FRR_RCR_Hdr_BlockCount = 1U, 
                        FAULT_RFC_LocHdr_BlockCounter = 2U, 
                        FAULT_RFC_ObjHdr_BlockCounter = 3U, 
                        FAULT_RRL_LCR_Hdr_BlockCount = 4U, 
                        FAULT_RRR_RCR_Hdr_BlockCount = 5U, 
                        Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error = 6U, 
                        Fault_DADDY2AOS_netcom_FctSafetyEnvInfo_Out_E2E_Error = 7U, 
                        Fault_DADDY2AOS_netcom_HvmData_Out_E2E_Error = 8U, 
                        Fault_DADDY2AOS_netcom_McuToSocFunctionState_Out_E2E_Error = 9U, 
                        Fault_DADDY2AOS_netcom_RcoreUssMp_Out_E2E_Error = 10U, 
                        /**********************************************
                         * A CORE VALIN
                         */
                        FAULT_ASU_1_ASUSysFailrSts = 11U, 
                        FAULT_BNCM_4_BLEErrStatus = 12U, 
                        FAULT_FRL_LCR_Hdr_Radar_status = 13U, 
                        FAULT_FRL_LCR_Hdr_TimeStampStatus = 14U, 
                        FAULT_FRR_RCR_Hdr_Radar_status = 15U, 
                        FAULT_FRR_RCR_Hdr_TimeStampStatus = 16U, 
                        FAULT_FrontLeft_Radar_Timesync_Error = 17U, 
                        FAULT_FrontRight_Radar_Timesync_Error = 18U, 
                        FAULT_Front_Radar_Timesync_Error = 19U, 
                        FAULT_LHFPulseCounterFailSts = 20U, 
                        FAULT_LHRPulseCounterFailSts = 21U, 
                        FAULT_RFC_LocHdr_TimeStampStatus = 22U, 
                        FAULT_RFC_ObjHdr_TimeStampStatus = 23U, 
                        FAULT_RFC_Status_ModulationStatus = 24U, 
                        FAULT_RFC_Status_SensorState = 25U, 
                        FAULT_RHFPulseCounterFailSts = 26U, 
                        FAULT_RHRPulseCounterFailSts = 27U, 
                        FAULT_RRL_LCR_Hdr_Radar_status = 28U, 
                        FAULT_RRL_LCR_Hdr_TimeStampStatus = 29U, 
                        FAULT_RRR_RCR_Hdr_Radar_status = 30U, 
                        FAULT_RRR_RCR_Hdr_TimeStampStatus = 31U, 
                        FAULT_RearLeft_Radar_Timesync_Error = 32U, 
                        FAULT_RearRight_Radar_Timesync_Error = 33U, 
                        FAULT_TosionBarTorqueValid = 34U, 
                        /**********************************************
                         * ESME
                         */
                        FAULT_AraCom_Gateway_Error = 35U, 
                        FAULT_Dynamic_Fusion_Activity_Error = 36U, 
                        FAULT_Fct_Activity_Error = 37U, 
                        FAULT_GNSS_Activity_Error = 38U, 
                        FAULT_Hdmapsrv_Activity_Error = 39U, 
                        FAULT_Hpa_Map_Service_Activity_Error = 40U, 
                        FAULT_IMU_Activity_Error = 41U, 
                        FAULT_IMU_Calibration_Activity_Error = 42U, 
                        FAULT_IMU_Gateway_Error = 43U, 
                        FAULT_Local_Mapping_Gateway_Error = 44U, 
                        FAULT_Local_Msf_Activity_Error = 45U, 
                        FAULT_Map_Enhancement_Activity_Error = 46U, 
                        FAULT_Map_Loc_Provider_Gateway_Error = 47U, 
                        FAULT_Motion_Control_Activity_Error = 48U, 
                        FAULT_NetCom_Gateway_Error = 49U, 
                        FAULT_Offline_Calibration_Activity_Error = 50U, 
                        FAULT_Onboard_Mapping_Gateway_Error = 51U, 
                        FAULT_Online_Calibration_Activity_Error = 52U, 
                        FAULT_Planning_Driving_Activity_Error = 53U, 
                        FAULT_Planning_Hpa_Activity_Error = 54U, 
                        FAULT_RaPathRecorder_Gateway_Error = 55U, 
                        FAULT_Rbp_Apa_Fct_Activity_Error = 56U, 
                        FAULT_Rbp_Env_Per_Activity_Error = 57U, 
                        FAULT_Rbp_Infra_Activity_Error = 58U, 
                        FAULT_Rbp_Infra_Gateway_Error = 59U, 
                        FAULT_Rbp_Mca_Activity_Error = 60U, 
                        FAULT_Rbp_Mot_Core_Instance_Activity_Error = 61U, 
                        FAULT_Rbp_Pmp_Psd_Ccp_Activity_Error = 62U, 
                        FAULT_Shadow_Record_Gateway_Error = 63U, 
                        FAULT_Someip_Gateway_Error = 64U, 
                        FAULT_VMPS_Gateway_Error = 65U, 
                        FAULT_Viper_Driving_Activity_Error = 66U, 
                        FAULT_Viper_Parking_Activity_Error = 67U, 
                        EVNET_MAXVALUE = 68U
                      };

#endif

