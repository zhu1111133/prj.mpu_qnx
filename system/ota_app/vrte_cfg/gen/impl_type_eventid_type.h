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
                         * 2025-01-06 14:43NETCOM
                         * 2025-01-06 14:43NETCOM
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
                        /**********************************************
                         * NETCOME
                         */
                        Fault_CAN2AOS_netcom_VehicleBodyData_Out_E2E_Error = 68U, 
                        /**********************************************
                         * ARACOMGATEWAY
                         */
                        Fault_Offline_Calibration_Persistency_Data = 69U, 
                        Fault_Online_Calibration_Persistency_Data = 70U, 
                        Fault_Other_Persistency_Data = 71U, 
                        /**********************************************
                         * NETCOM
                         */
                        Fault_CAN2AOS_netcom_VehicleChassisData_Out_Alive_Error = 72U, 
                        Fault_CAN2AOS_netcom_VehicleChassisData_Out_CRC_Error = 73U, 
                        Fault_DADDY2AOS_netcom_FctSafetyEnvInfo_Out_Alive_Error = 74U, 
                        Fault_DADDY2AOS_netcom_FctSafetyEnvInfo_Out_CRC_Error = 75U, 
                        Fault_DADDY2AOS_netcom_HvmData_Out_Alive_Error = 76U, 
                        Fault_DADDY2AOS_netcom_HvmData_Out_CRC_Error = 77U, 
                        Fault_DADDY2AOS_netcom_McuToSocFunctionState_Out_Alive_Error = 78U, 
                        Fault_DADDY2AOS_netcom_McuToSocFunctionState_Out_CRC_Error = 79U, 
                        Fault_DADDY2AOS_netcom_RcoreUssMp_Out_Alive_Error = 80U, 
                        Fault_DADDY2AOS_netcom_RcoreUssMp_Out_CRC_Error = 81U, 
                        Fault_DADDY2AOS_netcom_uss_status_output_Alive_Error = 82U, 
                        Fault_DADDY2AOS_netcom_uss_status_output_CRC_Error = 83U, 
                        Fault_CAN2AOS_netcom_ImuCorrectionData_Out_Alive_Error = 84U, 
                        Fault_CAN2AOS_netcom_ImuCorrectionData_Out_CRC_Error = 85U, 
                        Fault_CAN2AOS_netcom_ImuRawData_Out_Alive_Error = 86U, 
                        Fault_CAN2AOS_netcom_ImuRawData_Out_CRC_Error = 87U, 
                        Fault_CAN2AOS_netcom_ImuRbvData_Out_Alive_Error = 88U, 
                        Fault_CAN2AOS_netcom_ImuRbvData_Out_CRC_Error = 89U, 
                        Fault_CAN2AOS_netcom_InsData_Out_Alive_Error = 90U, 
                        Fault_CAN2AOS_netcom_InsData_Out_CRC_Error = 91U, 
                        Fault_CAN2AOS_netcom_VehicleBodyData_Out_Alive_Error = 92U, 
                        Fault_CAN2AOS_netcom_VehicleBodyData_Out_CRC_Error = 93U, 
                        FAULT_BrkLightFaults = 94U, 
                        FAULT_DMSMonitorSts = 95U, 
                        FAULT_DoorStatus = 96U, 
                        FAULT_HighBeamFaults = 97U, 
                        FAULT_MFS_Customize = 98U, 
                        FAULT_SeatBeltStatus = 99U, 
                        Fault_TurnLightFaults = 100U, 
                        /**********************************************
                         * ESME
                         */
                        FAULT_AVM_Alive = 101U, 
                        FAULT_AVM_Error = 102U, 
                        FAULT_AraCom_Gateway_Alive = 103U, 
                        FAULT_Camera_Alive = 104U, 
                        FAULT_Camera_Error = 105U, 
                        FAULT_Dynamic_Fusion_Activity_Alive = 106U, 
                        FAULT_Fct_Activity_Alive = 107U, 
                        FAULT_GNSS_Activity_Alive = 108U, 
                        FAULT_Hdmapsrv_Activity_Alive = 109U, 
                        FAULT_Hpa_Map_Service_Activity_Alive = 110U, 
                        FAULT_IMU_Activity_Alive = 111U, 
                        FAULT_IMU_Calibration_Activity_Alive = 112U, 
                        FAULT_IMU_Gateway_Alive = 113U, 
                        FAULT_Local_Mapping_Gateway_Alive = 114U, 
                        FAULT_Local_Msf_Activity_Alive = 115U, 
                        FAULT_Map_Enhancement_Activity_Alive = 116U, 
                        FAULT_Map_Loc_Provider_Gateway_Alive = 117U, 
                        FAULT_Motion_Control_Activity_Alive = 118U, 
                        FAULT_NetCom_Gateway_Alive = 119U, 
                        FAULT_Offline_Calibration_Activity_Alive = 120U, 
                        FAULT_Onboard_Mapping_Gateway_Alive = 121U, 
                        FAULT_Online_Calibration_Activity_Alive = 122U, 
                        FAULT_Planning_Driving_Activity_Alive = 123U, 
                        FAULT_Planning_Hpa_Activity_Alive = 124U, 
                        FAULT_RaPathRecorder_Gateway_Alive = 125U, 
                        FAULT_RbpDvr_Gateway_Alive = 126U, 
                        FAULT_RbpDvr_Gateway_Error = 127U, 
                        FAULT_Rbp_Apa_Fct_Activity_Alive = 128U, 
                        FAULT_Rbp_Env_Per_Activity_Alive = 129U, 
                        FAULT_Rbp_Infra_Activity_Alive = 130U, 
                        FAULT_Rbp_Infra_Gateway_Alive = 131U, 
                        FAULT_Rbp_Mca_Activity_Alive = 132U, 
                        FAULT_Rbp_Mot_Core_Instance_Activity_Alive = 133U, 
                        FAULT_Rbp_Pmp_Psd_Ccp_Activity_Alive = 134U, 
                        FAULT_Shadow_Record_Gateway_Alive = 135U, 
                        FAULT_Someip_Gateway_Alive = 136U, 
                        FAULT_VMPS_Gateway_Alive = 137U, 
                        FAULT_Viper_Driving_Activity_Alive = 138U, 
                        FAULT_Viper_Parking_Activity_Alive = 139U, 
                        EVNET_MAXVALUE = 140U
                      };

#endif

