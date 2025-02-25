#include <iostream>
#include <tuple>
#include <vector>


#include "ara/core/promise.h"

#include "gtest/gtest.h"
#include "evmDispacther.h"
#include "eventHandlerforAsw.h"
#include "Dem_Cfg_EventId.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using ::testing::AllArgs;
using ::testing::Eq;
using namespace Diag::EvM;

std::map<EFaultEventId,uint16_t> evtAsw2McuMap=
{
    // A CORE CAMERA
    {EFaultEventId::FAULT_FRONT_TELE_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Front_Tele_Conn_Fault},
    {EFaultEventId::FAULT_FRONT_TELE_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Front_Tele_Init_Error},
    {EFaultEventId::FAULT_FRONT_TELE_PMIC_ERROR,        DemConf_DemEventParameter_FAULT_Front_Tele_PMIC_error},
    {EFaultEventId::FAULT_FRONT_TELE_STB,        DemConf_DemEventParameter_FAULT_Front_Tele_STB},
    {EFaultEventId::FAULT_FRONT_TELE_STG,        DemConf_DemEventParameter_FAULT_Front_Tele_STG},
    {EFaultEventId::FAULT_FRONT_TELE_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Front_Tele_Sensor_Error},
    {EFaultEventId::FAULT_FRONT_TELE_SERIALIZER_ERROR,        DemConf_DemEventParameter_FAULT_Front_Tele_Serializer_Error},
    {EFaultEventId::FAULT_FRONT_TELE_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Front_Tele_Video_Conn_Fault},
    {EFaultEventId::FAULT_FRONT_TELE_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Front_Tele_Voltage_High},
    {EFaultEventId::FAULT_FRONT_TELE_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Front_Tele_Voltage_Low},
    {EFaultEventId::FAULT_FRONT_WIDE_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Front_Wide_Conn_Fault},
    {EFaultEventId::FAULT_FRONT_WIDE_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Front_Wide_Init_Error},
    {EFaultEventId::FAULT_FRONT_WIDE_PMIC_ERROR,        DemConf_DemEventParameter_FAULT_Front_Wide_PMIC_error},
    {EFaultEventId::FAULT_FRONT_WIDE_STB,        DemConf_DemEventParameter_FAULT_Front_Wide_STB},
    {EFaultEventId::FAULT_FRONT_WIDE_STG,        DemConf_DemEventParameter_FAULT_Front_Wide_STG},
    {EFaultEventId::FAULT_FRONT_WIDE_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Front_Wide_Sensor_Error},
    {EFaultEventId::FAULT_FRONT_WIDE_SERIALIZER_ERROR,        DemConf_DemEventParameter_FAULT_Front_Wide_Serializer_Error},
    {EFaultEventId::FAULT_FRONT_WIDE_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Front_Wide_Video_Conn_Fault},
    {EFaultEventId::FAULT_FRONT_WIDE_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Front_Wide_Voltage_High},
    {EFaultEventId::FAULT_FRONT_WIDE_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Front_Wide_Voltage_Low},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Front_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Front_Init_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_STB,        DemConf_DemEventParameter_FAULT_Near_Range_Front_STB},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_STG,        DemConf_DemEventParameter_FAULT_Near_Range_Front_STG},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Front_Sensor_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Front_Video_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Near_Range_Front_Voltage_High},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Near_Range_Front_Voltage_Low},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Left_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Left_Init_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_STB,        DemConf_DemEventParameter_FAULT_Near_Range_Left_STB},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_STG,        DemConf_DemEventParameter_FAULT_Near_Range_Left_STG},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Left_Sensor_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Left_Video_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Near_Range_Left_Voltage_High},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Near_Range_Left_Voltage_Low},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_Init_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_STB,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_STB},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_STG,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_STG},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_Sensor_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_Video_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_Voltage_High},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_Voltage_Low},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Right_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Right_Init_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_STB,        DemConf_DemEventParameter_FAULT_Near_Range_Right_STB},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_STG,        DemConf_DemEventParameter_FAULT_Near_Range_Right_STG},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Near_Range_Right_Sensor_Error},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Right_Video_Conn_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Near_Range_Right_Voltage_High},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Near_Range_Right_Voltage_Low},
    {EFaultEventId::FAULT_REAR_CENTER_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Rear_Center_Conn_Fault},
    {EFaultEventId::FAULT_REAR_CENTER_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Rear_Center_Init_Error},
    {EFaultEventId::FAULT_REAR_CENTER_PMIC_ERROR,        DemConf_DemEventParameter_FAULT_Rear_Center_PMIC_error},
    {EFaultEventId::FAULT_REAR_CENTER_STB,        DemConf_DemEventParameter_FAULT_Rear_Center_STB},
    {EFaultEventId::FAULT_REAR_CENTER_STG,        DemConf_DemEventParameter_FAULT_Rear_Center_STG},
    {EFaultEventId::FAULT_REAR_CENTER_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Rear_Center_Sensor_Error},
    {EFaultEventId::FAULT_REAR_CENTER_SERIALIZER_ERROR,        DemConf_DemEventParameter_FAULT_Rear_Center_Serializer_Error},
    {EFaultEventId::FAULT_REAR_CENTER_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Rear_Center_Video_Conn_Fault},
    {EFaultEventId::FAULT_REAR_CENTER_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Rear_Center_Voltage_High},
    {EFaultEventId::FAULT_REAR_CENTER_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Rear_Center_Voltage_Low},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Conn_Fault},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Init_Error},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_PMIC_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_PMIC_error},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_STB,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_STB},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_STG,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_STG},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Sensor_Error},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_SERIALIZER_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Serializer_Error},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Video_Conn_Fault},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Voltage_High},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Voltage_Low},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Conn_Fault},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Init_Error},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_PMIC_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_PMIC_error},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_STB,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_STB},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_STG,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_STG},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Sensor_Error},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_SERIALIZER_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Serializer_Error},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Video_Conn_Fault},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Voltage_High},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Voltage_Low},
    {EFaultEventId::FAULT_WING_REAR_LEFT_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Conn_Fault},
    {EFaultEventId::FAULT_WING_REAR_LEFT_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Init_Error},
    {EFaultEventId::FAULT_WING_REAR_LEFT_PMIC_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_PMIC_error},
    {EFaultEventId::FAULT_WING_REAR_LEFT_STB,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_STB},
    {EFaultEventId::FAULT_WING_REAR_LEFT_STG,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_STG},
    {EFaultEventId::FAULT_WING_REAR_LEFT_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Sensor_Error},
    {EFaultEventId::FAULT_WING_REAR_LEFT_SERIALIZER_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Serializer_Error},
    {EFaultEventId::FAULT_WING_REAR_LEFT_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Video_Conn_Fault},
    {EFaultEventId::FAULT_WING_REAR_LEFT_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Voltage_High},
    {EFaultEventId::FAULT_WING_REAR_LEFT_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Voltage_Low},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Conn_Fault},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_INIT_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Init_Error},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_PMIC_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_PMIC_error},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_STB,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_STB},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_STG,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_STG},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_SENSOR_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Sensor_Error},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_SERIALIZER_ERROR,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Serializer_Error},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_VIDEO_CONN_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Video_Conn_Fault},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_VOLTAGE_HIGH,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Voltage_High},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_VOLTAGE_LOW,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Voltage_Low},
    {EFaultEventId::FAULT_MAX96717_SERIALIZER_1,        DemConf_DemEventParameter_Fault_MAX96717_Serializer_1},
    // A CORE CAMERA SERVICE
    {EFaultEventId::FAULT_FRONT_TELE_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Front_Tele_Video_Data_Fault},
    {EFaultEventId::FAULT_FRONT_WIDE_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Front_Wide_Video_Data_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_FRONT_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Front_Video_Data_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_LEFT_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Left_Video_Data_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_REAR_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Rear_Video_Data_Fault},
    {EFaultEventId::FAULT_NEAR_RANGE_RIGHT_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Near_Range_Right_Video_Data_Fault},
    {EFaultEventId::FAULT_REAR_CENTER_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Rear_Center_Video_Data_Fault},
    {EFaultEventId::FAULT_WING_FRONT_LEFT_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Front_Left_Video_Data_Fault},
    {EFaultEventId::FAULT_WING_FRONT_RIGHT_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Front_Right_Video_Data_Fault},
    {EFaultEventId::FAULT_WING_REAR_LEFT_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Rear_Left_Video_Data_Fault},
    {EFaultEventId::FAULT_WING_REAR_RIGHT_VIDEO_DATA_FAULT,        DemConf_DemEventParameter_FAULT_Wing_Rear_Right_Video_Data_Fault},
    // A CORE GNSS
    {EFaultEventId::RBMON_CDHDL_GNSSCONSTELLATIONALERT,        DemConf_DemEventParameter_RBMON_CdHdl_GnssConstellationAlert},
    {EFaultEventId::RBMON_GNSS_IOSTAT_ME1,        DemConf_DemEventParameter_RBMON_GNSS_IOStat_ME1},
    {EFaultEventId::RBMON_GNSS_IOSTAT_ME2,        DemConf_DemEventParameter_RBMON_GNSS_IOStat_ME2},
    {EFaultEventId::RBMON_GNSS_MESSAGECHECK_ME1,        DemConf_DemEventParameter_RBMON_GNSS_MessageCheck_ME1},
    {EFaultEventId::RBMON_GNSS_MESSAGECHECK_ME2,        DemConf_DemEventParameter_RBMON_GNSS_MessageCheck_ME2},
    {EFaultEventId::RBMON_GNSS_SM001ERROR_ME1,        DemConf_DemEventParameter_RBMON_GNSS_SM001ERROR_ME1},
    {EFaultEventId::RBMON_GNSS_SM001ERROR_ME2,        DemConf_DemEventParameter_RBMON_GNSS_SM001ERROR_ME2},
    {EFaultEventId::RBMON_GNSS_SM031ERROR_ME1,        DemConf_DemEventParameter_RBMON_GNSS_SM031ERROR_ME1},
    {EFaultEventId::RBMON_GNSS_SM031ERROR_ME2,        DemConf_DemEventParameter_RBMON_GNSS_SM031ERROR_ME2},
    {EFaultEventId::RBMON_GNSS_SAFETYFLAG_ME1,        DemConf_DemEventParameter_RBMON_GNSS_SafetyFlag_ME1},
    {EFaultEventId::RBMON_GNSS_SAFETYFLAG_ME2,        DemConf_DemEventParameter_RBMON_GNSS_SafetyFlag_ME2},
    {EFaultEventId::RBMON_GNSS_TCXOFREQUENCY_ME1,        DemConf_DemEventParameter_RBMON_GNSS_TCXOFrequency_ME1},
    {EFaultEventId::RBMON_GNSS_TCXOFREQUENCY_ME2,        DemConf_DemEventParameter_RBMON_GNSS_TCXOFrequency_ME2},
    {EFaultEventId::RBMON_GNSS_TIMETAG_ME1,        DemConf_DemEventParameter_RBMON_GNSS_TimeTag_ME1},
    {EFaultEventId::RBMON_GNSS_TIMETAG_ME2,        DemConf_DemEventParameter_RBMON_GNSS_TimeTag_ME2},
    // A CORE VMPS GATEWAY
    {EFaultEventId::RBL_GNSSMGR_DEM_BOOTSCREEN_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_BOOTSCREEN_U8},
    {EFaultEventId::RBL_GNSSMGR_DEM_COMM_INIT_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_COMM_INIT_U8},
    {EFaultEventId::RBL_GNSSMGR_DEM_CONFIG_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_CONFIG_U8},
    {EFaultEventId::RBL_GNSSMGR_DEM_FWUPLOAD,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_FWUPLOAD},
    {EFaultEventId::RBL_GNSSMGR_DEM_FW_COMPATIBILITY_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_FW_COMPATIBILITY_U8},
    {EFaultEventId::RBL_GNSSMGR_DEM_LBAND_MSGMONITOR_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_LBAND_MSGMONITOR_U8},
    {EFaultEventId::RBL_GNSSMGR_DEM_MSG_INTEGRITY_CHECKSUM_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_MSG_INTEGRITY_CHECKSUM_U8},
    {EFaultEventId::RBL_GNSSMGR_DEM_RFPGA_MONITOR_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_RFPGA_MONITOR_U8},
    {EFaultEventId::RBL_GNSSMGR_DEM_SELF_RESET_U8,        DemConf_DemEventParameter_RBL_GNSSMGR_DEM_SELF_RESET_U8},
    {EFaultEventId::RBMON_GNSS_BOOTSCREEN_ME1,        DemConf_DemEventParameter_RBMON_GNSS_BootScreen_ME1},
    {EFaultEventId::RBMON_GNSS_BOOTSCREEN_ME2,        DemConf_DemEventParameter_RBMON_GNSS_BootScreen_ME2},
    {EFaultEventId::RBMON_GNSS_BUSBUSYFAILURE_ME1,        DemConf_DemEventParameter_RBMON_GNSS_BusBusyFailure_ME1},
    {EFaultEventId::RBMON_GNSS_BUSBUSYFAILURE_ME2,        DemConf_DemEventParameter_RBMON_GNSS_BusBusyFailure_ME2},
    {EFaultEventId::RBMON_GNSS_CKSMFAILURE_ME1,        DemConf_DemEventParameter_RBMON_GNSS_CksmFailure_ME1},
    {EFaultEventId::RBMON_GNSS_CKSMFAILURE_ME2,        DemConf_DemEventParameter_RBMON_GNSS_CksmFailure_ME2},
    {EFaultEventId::RBMON_GNSS_CONFIG_ME1,        DemConf_DemEventParameter_RBMON_GNSS_Config_ME1},
    {EFaultEventId::RBMON_GNSS_CONFIG_ME2,        DemConf_DemEventParameter_RBMON_GNSS_Config_ME2},
    {EFaultEventId::RBMON_GNSS_CRCFAILURE_ME1,        DemConf_DemEventParameter_RBMON_GNSS_CrcFailure_ME1},
    {EFaultEventId::RBMON_GNSS_CRCFAILURE_ME2,        DemConf_DemEventParameter_RBMON_GNSS_CrcFailure_ME2},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_EXTERROR_ME1,        DemConf_DemEventParameter_RBMON_GNSS_ERRORPIN_EXTERROR_ME1},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_EXTERROR_ME2,        DemConf_DemEventParameter_RBMON_GNSS_ERRORPIN_EXTERROR_ME2},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_HWERROR_ME1,        DemConf_DemEventParameter_RBMON_GNSS_ERRORPIN_HWERROR_ME1},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_HWERROR_ME2,        DemConf_DemEventParameter_RBMON_GNSS_ERRORPIN_HWERROR_ME2},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_SWERROR_ME1,        DemConf_DemEventParameter_RBMON_GNSS_ERRORPIN_SWERROR_ME1},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_SWERROR_ME2,        DemConf_DemEventParameter_RBMON_GNSS_ERRORPIN_SWERROR_ME2},
    {EFaultEventId::RBMON_GNSS_ERRORPININITFAIL_ME1,        DemConf_DemEventParameter_RBMON_GNSS_ErrorPinInitFail_ME1},
    {EFaultEventId::RBMON_GNSS_ERRORPININITFAIL_ME2,        DemConf_DemEventParameter_RBMON_GNSS_ErrorPinInitFail_ME2},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_ME1,        DemConf_DemEventParameter_RBMON_GNSS_ErrorPin_ME1},
    {EFaultEventId::RBMON_GNSS_ERRORPIN_ME2,        DemConf_DemEventParameter_RBMON_GNSS_ErrorPin_ME2},
    {EFaultEventId::RBMON_GNSS_FIRMWAREUPLOAD_ME1,        DemConf_DemEventParameter_RBMON_GNSS_FirmwareUpload_ME1},
    {EFaultEventId::RBMON_GNSS_FIRMWAREUPLOAD_ME2,        DemConf_DemEventParameter_RBMON_GNSS_FirmwareUpload_ME2},
    {EFaultEventId::RBMON_GNSS_FWIMGCOMPATABILITY_ME1,        DemConf_DemEventParameter_RBMON_GNSS_FwImgCompatability_ME1},
    {EFaultEventId::RBMON_GNSS_FWIMGCOMPATABILITY_ME2,        DemConf_DemEventParameter_RBMON_GNSS_FwImgCompatability_ME2},
    {EFaultEventId::RBMON_GNSS_MEASPULSE_ME1,        DemConf_DemEventParameter_RBMON_GNSS_MeasPulse_ME1},
    {EFaultEventId::RBMON_GNSS_OVERTEMPERATURE_DCS,        DemConf_DemEventParameter_RBMON_GNSS_OverTemperature_DCS},
    {EFaultEventId::RBMON_GNSS_OVERTEMPERATURE_ME1,        DemConf_DemEventParameter_RBMON_GNSS_OverTemperature_ME1},
    {EFaultEventId::RBMON_GNSS_OVERTEMPERATURE_ME2,        DemConf_DemEventParameter_RBMON_GNSS_OverTemperature_ME2},
    {EFaultEventId::RBMON_GNSS_RFPGA_ME1,        DemConf_DemEventParameter_RBMON_GNSS_RFPGA_ME1},
    {EFaultEventId::RBMON_GNSS_RFPGA_ME2,        DemConf_DemEventParameter_RBMON_GNSS_RFPGA_ME2},
    {EFaultEventId::RBMON_GNSS_SELFRESET_ME1,        DemConf_DemEventParameter_RBMON_GNSS_SelfReset_ME1},
    {EFaultEventId::RBMON_GNSS_SELFRESET_ME2,        DemConf_DemEventParameter_RBMON_GNSS_SelfReset_ME2},
    {EFaultEventId::RBMON_GNSS_SEQUENCEMISMATCH_ME1,        DemConf_DemEventParameter_RBMON_GNSS_SequenceMismatch_ME1},
    {EFaultEventId::RBMON_GNSS_SEQUENCEMISMATCH_ME2,        DemConf_DemEventParameter_RBMON_GNSS_SequenceMismatch_ME2},
    {EFaultEventId::RBMON_GNSS_TXREADY_ME1,        DemConf_DemEventParameter_RBMON_GNSS_TxReady_ME1},
    {EFaultEventId::RBMON_GNSS_TXREADY_ME2,        DemConf_DemEventParameter_RBMON_GNSS_TxReady_ME2},
    // EOL-CALIBRATION ONLINE-CALIBRATION
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FCSVC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FCSVC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FLC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FLC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FNC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FNC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FRC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FRC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FWC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FWC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_LSSVC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_LSSVC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RCSVC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RCSVC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RLC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RLC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RRC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RRC},
    {EFaultEventId::FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RSSVC,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RSSVC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_FCSVC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FCSVC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_FLC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FLC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_FNC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FNC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_FRC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FRC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_FWC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FWC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_LSSVC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_LSSVC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_RC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_RCSVC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RCSVC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_RLC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RLC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_RRC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RRC},
    {EFaultEventId::FAULT_CALIB_DATA_INVALID_RSSVC,        DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RSSVC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_FCSVC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_FCSVC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_FLC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_FLC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_FNC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_FNC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_FRC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_FRC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_FWC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_FWC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_LSSVC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_LSSVC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_RC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_RC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_RCSVC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_RCSVC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_RLC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_RLC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_RRC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_RRC},
    {EFaultEventId::FAULT_CALIB_DIFF_LARGE_RSSVC,        DemConf_DemEventParameter_FAULT_CALIB_DIFF_LARGE_RSSVC},
    {EFaultEventId::FAULT_CALIB_PRE_CONDITION_NOT_MEET,        DemConf_DemEventParameter_FAULT_CALIB_PRE_CONDITION_NOT_MEET},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_FCSVC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_FCSVC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_FLC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_FLC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_FNC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_FNC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_FRC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_FRC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_FWC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_FWC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_LSSVC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_LSSVC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_RC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_RC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_RCSVC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_RCSVC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_RLC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_RLC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_RRC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_RRC},
    {EFaultEventId::FAULT_CALIB_RESULT_INVALID_RSSVC,        DemConf_DemEventParameter_FAULT_CALIB_RESULT_INVALID_RSSVC},
    {EFaultEventId::FAULT_CALIB_SENSOR_INSTALL_UNKNOWN,        DemConf_DemEventParameter_FAULT_CALIB_SENSOR_INSTALL_UNKNOWN},
    {EFaultEventId::FAULT_CALIB_VEHICLE_INFO_NOT_EXIST,        DemConf_DemEventParameter_FAULT_CALIB_VEHICLE_INFO_NOT_EXIST},
    // M-SOC WR PLANNER
    {EFaultEventId::FAULT_PLANNING_INPUT_FRAME_DROP,        DemConf_DemEventParameter_Fault_Planning_input_frame_drop},
    {EFaultEventId::FAULT_PREDICTION_INPUT_FRAME_DROP,        DemConf_DemEventParameter_Fault_Prediction_input_frame_drop},
    // M_SOC DYNAMIC FUSION
    {EFaultEventId::FAULT_LOCAL_LOC_TIMEOUT,        DemConf_DemEventParameter_FAULT_LOCAL_LOC_TIMEOUT},
    {EFaultEventId::FAULT_RADAR_FC_TIMEOUT,        DemConf_DemEventParameter_FAULT_RADAR_FC_TIMEOUT},
    {EFaultEventId::FAULT_RADAR_FL_TIMEOUT,        DemConf_DemEventParameter_FAULT_RADAR_FL_TIMEOUT},
    {EFaultEventId::FAULT_RADAR_FR_TIMEOUT,        DemConf_DemEventParameter_FAULT_RADAR_FR_TIMEOUT},
    {EFaultEventId::FAULT_RADAR_RL_TIMEOUT,        DemConf_DemEventParameter_FAULT_RADAR_RL_TIMEOUT},
    {EFaultEventId::FAULT_RADAR_RR_TIMEOUT,        DemConf_DemEventParameter_FAULT_RADAR_RR_TIMEOUT},
    {EFaultEventId::FAULT_VIPER_DRIVING_BEV_TIMEOUT,        DemConf_DemEventParameter_FAULT_VIPER_DRIVING_BEV_TIMEOUT},
    {EFaultEventId::FAULT_VIPER_DRIVING_FV_TIMEOUT,        DemConf_DemEventParameter_FAULT_VIPER_DRIVING_FV_TIMEOUT},
    {EFaultEventId::FAULT_VIPER_PARKING_TIMEOUT,        DemConf_DemEventParameter_FAULT_VIPER_PARKING_TIMEOUT},
    {EFaultEventId::FAULT_ZERO_ID_TRACK_EXISTS,        DemConf_DemEventParameter_FAULT_ZERO_ID_TRACK_EXISTS},
    // ONLINE-CALIBRATION
    {EFaultEventId::FAULT_CALIB_CAMERA_FCSVC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_FCSVC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_FLC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_FLC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_FNC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_FNC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_FRC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_FRC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_FWC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_FWC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_LSSVC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_LSSVC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_RCSVC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_RCSVC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_RC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_RC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_RLC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_RLC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_RRC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_RRC_OVERTIME},
    {EFaultEventId::FAULT_CALIB_CAMERA_RSSVC_OVERTIME,        DemConf_DemEventParameter_FAULT_CALIB_CAMERA_RSSVC_OVERTIME},
    // SOC DRIVING VIPER
    {EFaultEventId::FAULT_DRV_VIPER_CALIBRATION_DATA_ERROR,        DemConf_DemEventParameter_FAULT_Drv_Viper_Calibration_Data_Error},
    {EFaultEventId::FAULT_FRONT_LEFT_WINGCMRA_BLINDNESS,        DemConf_DemEventParameter_FAULT_Front_Left_WingCmra_Blindness},
    {EFaultEventId::FAULT_FRONT_LONGCMRA_BLINDNESS,        DemConf_DemEventParameter_FAULT_Front_LongCmra_Blindness},
    {EFaultEventId::FAULT_FRONT_RIGHT_WINGCMRA_BLINDNESS,        DemConf_DemEventParameter_FAULT_Front_Right_WingCmra_Blindness},
    {EFaultEventId::FAULT_FRONT_WIDECMRA_BLINDNESS,        DemConf_DemEventParameter_FAULT_Front_WideCmra_Blindness},
    {EFaultEventId::FAULT_REAR_CENTER_WINGCMRA_BLINDNESS,        DemConf_DemEventParameter_FAULT_Rear_Center_WingCmra_Blindness},
    {EFaultEventId::FAULT_REAR_LEFT_WINGCMRA_BLINDNESS,        DemConf_DemEventParameter_FAULT_Rear_Left_WingCmra_Blindness},
    {EFaultEventId::FAULT_REAR_RIGHT_WINGCMRA_BLINDNESS,        DemConf_DemEventParameter_FAULT_Rear_Right_WingCmra_Blindness},
    {EFaultEventId::FAULT_DRV_VIPER_BEV_MODULE_ABNORMAL,        DemConf_DemEventParameter_Fault_Drv_Viper_Bev_module_abnormal},
    {EFaultEventId::FAULT_DRV_VIPER_FV_NET_MODULE_ABNORMAL,        DemConf_DemEventParameter_Fault_Drv_Viper_Fv_Net_module_abnormal},
    {EFaultEventId::FAULT_DRV_VIPER_ODD_MODULE_ABNORMAL,        DemConf_DemEventParameter_Fault_Drv_Viper_ODD_module_abnormal},
    {EFaultEventId::FAULT_DRV_VIPER_IMAGE_INPUT_ABNORMAL,        DemConf_DemEventParameter_Fault_Drv_Viper_image_input_abnormal},
    {EFaultEventId::FAULT_DRV_VIPER_LOCAL_LOC_INPUT_ERROR,        DemConf_DemEventParameter_Fault_Drv_Viper_local_loc_input_error},
    // SOC LOCAL_MSF
    {EFaultEventId::FAULT_IMU_ERROR,        DemConf_DemEventParameter_Fault_IMU_Error},
    {EFaultEventId::FAULT_LOCALFILTERERROR,        DemConf_DemEventParameter_Fault_LocalFilterError},
    {EFaultEventId::FAULT_LOCALINPUTERROR,        DemConf_DemEventParameter_Fault_LocalInputError},
    // SOC LOCMAPPROXY
    {EFaultEventId::FAULT_GLOBALPOSENOTINIT,        DemConf_DemEventParameter_Fault_GlobalposeNotInit},
    {EFaultEventId::FAULT_GLOBALPOSEOUTPUTERROR,        DemConf_DemEventParameter_Fault_GlobalposeOutputError},
    {EFaultEventId::FAULT_INSINPUTERROR,        DemConf_DemEventParameter_Fault_INSInputError},
    {EFaultEventId::FAULT_LOCALPOSEINPUTERROR,        DemConf_DemEventParameter_Fault_LocalPoseInputError},
    // SOC MOTION CONTROL
    {EFaultEventId::FAULT_LOCAL_LOC_INPUT_ERROR,        DemConf_DemEventParameter_FAULT_LOCAL_LOC_INPUT_ERROR},
    {EFaultEventId::FAULT_PLANNING_INPUT_ERROR,        DemConf_DemEventParameter_FAULT_PLANNING_INPUT_ERROR},
    {EFaultEventId::FAULT_TIME_LANTENCY_ERROR,        DemConf_DemEventParameter_FAULT_TIME_LANTENCY_ERROR},
    {EFaultEventId::FAULT_VMC_INIT_ERROR,        DemConf_DemEventParameter_FAULT_VMC_INIT_ERROR},
    // SOC ODOM
    {EFaultEventId::FAULT_ODOM_INPUT_ERROR,        DemConf_DemEventParameter_Fault_ODOM_INPUT_ERROR},
    // SOC PARKING VIPER
    {EFaultEventId::FAULT_PARKINGVIPER_CALIBRATION_DATA_ERROR,        DemConf_DemEventParameter_FAULT_ParkingViper_Calibration_Data_Error},
    {EFaultEventId::FAULT_PARKINGVIPER_FRONT_NRC_BLOCK,        DemConf_DemEventParameter_FAULT_ParkingViper_Front_NRC_block},
    {EFaultEventId::FAULT_PARKINGVIPER_FRONT_WIDE_BLOCK,        DemConf_DemEventParameter_FAULT_ParkingViper_Front_Wide_block},
    {EFaultEventId::FAULT_PARKINGVIPER_LEFT_NRC_BLOCK,        DemConf_DemEventParameter_FAULT_ParkingViper_Left_NRC_block},
    {EFaultEventId::FAULT_PARKINGVIPER_REAR_NRC_BLOCK,        DemConf_DemEventParameter_FAULT_ParkingViper_Rear_NRC_block},
    {EFaultEventId::FAULT_PARKINGVIPER_RIGHT_NRC_BLOCK,        DemConf_DemEventParameter_FAULT_ParkingViper_Right_NRC_block},
    {EFaultEventId::FAULT_PARKINGVIPER_IMAGE_INPUT_ABNORMAL,        DemConf_DemEventParameter_FAULT_ParkingViper_image_Input_Abnormal},
    {EFaultEventId::FAULT_PARKINGVIPER_LOCAL_LOC_INPUT_ERROR,        DemConf_DemEventParameter_FAULT_ParkingViper_local_loc_input_Error},
    {EFaultEventId::FAULT_PARKINGVIPER_BEV_MODULE_ABNORMAL,        DemConf_DemEventParameter_Fault_ParkingViper_BEV_module_abnormal},
    {EFaultEventId::FAULT_PARKINGVIPER_ODD_MODULE_ABNORMAL,        DemConf_DemEventParameter_Fault_ParkingViper_ODD_module_abnormal},
    {EFaultEventId::FAULT_PARKINGVIPER_VPR_MODULE_ABNORMAL,        DemConf_DemEventParameter_Fault_ParkingViper_VPR_module_abnormal},
    // SOC PLANNING
    {EFaultEventId::FAULT_ASW_ALC_CONF_FILE_READ_ERROR,        DemConf_DemEventParameter_FAULT_ASW_ALC_CONF_FILE_READ_ERROR},
    {EFaultEventId::FAULT_ASW_MOTION_INPUT_FAULT,        DemConf_DemEventParameter_FAULT_ASW_MOTION_INPUT_FAULT},
    {EFaultEventId::FAULT_ASW_OCP_INVALID_INPUT,        DemConf_DemEventParameter_FAULT_ASW_OCP_INVALID_INPUT},
    {EFaultEventId::FAULT_ASW_SCE_MGR_CONF_FILE_PARSE_ERROR,        DemConf_DemEventParameter_FAULT_ASW_SCE_MGR_CONF_FILE_PARSE_ERROR}
};

class eventHandlerforAswTest: public ::testing::Test
{
protected:
    void SetUp() override {
        eventHandlerforAsw::instance.reset();
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }

};


TEST_F(eventHandlerforAswTest, SingletonBehavior) {
    // Create an instance
    eventHandlerforAsw::createInstance(evtAsw2McuMap);

    // Verify that the same instance is returned
    eventHandlerforAsw& instance1 = eventHandlerforAsw::getInstance();
    eventHandlerforAsw& instance2 = eventHandlerforAsw::getInstance();
    EXPECT_EQ(&instance1, &instance2);

    // Attempt to create another instance should log an error
    eventHandlerforAsw::createInstance(evtAsw2McuMap);
}

// Test case for getInstance without calling createInstance
TEST_F(eventHandlerforAswTest, GetInstance_WithoutCreateInstance_ShouldThrow) {
    // Ensure getInstance throws an error if createInstance hasn't been called
    EXPECT_THROW(eventHandlerforAsw::getInstance(), std::runtime_error);
}

TEST_F(eventHandlerforAswTest, addEventList)
{
    // mpTestee->mMatureEvtList.clear();
    // std::vector<uint8_t> expect_result;
    // expect_result.push_back(0x00);
    // expect_result.push_back(0x01);
    // expect_result.push_back(0x00);
    // EXPECT_TRUE(mpTestee->addEventList(0x0001, EVENT_STATUS::PASSED));
    // EXPECT_EQ(expect_result.size(), mpTestee->mMatureEvtList.size());
    // for(int i = 0; i < expect_result.size(); i++)
    // {
    //     EXPECT_EQ(expect_result[i], mpTestee->mMatureEvtList[i]);
    // }
    // expect_result.push_back(0x00);
    // expect_result.push_back(0x01);
    // expect_result.push_back(0x00);
    // EXPECT_TRUE(mpTestee->addEventList(0x0001, EVENT_STATUS::PASSED));
    // EXPECT_EQ(expect_result.size(), mpTestee->mMatureEvtList.size());
    // for(int i = 0; i < expect_result.size(); i++)
    // {
    //     EXPECT_EQ(expect_result[i], mpTestee->mMatureEvtList[i]);
    // }

}

TEST_F(eventHandlerforAswTest, test_helper)
{
    eventHandlerforAsw::createInstance(evtAsw2McuMap);

    // Verify that the same instance is returned
    eventHandlerforAsw& mpTestee = eventHandlerforAsw::getInstance();

    EXPECT_FALSE(mpTestee.isEventValid(EFaultEventId::EFAULTEVENTID_MAX_COUNT));
    EXPECT_TRUE(mpTestee.isEventValid(EFaultEventId::FAULT_ASW_SCE_MGR_CONF_FILE_PARSE_ERROR));

    EXPECT_FALSE(mpTestee.isEventStatusValid(EFaultEventStatus::FAULT_STATUS_INVALID));
    EXPECT_TRUE(mpTestee.isEventStatusValid(EFaultEventStatus::FAULT_STATUS_FAILED));

    for(const auto c : mpTestee.mMapEventStatus)
    {
        EXPECT_EQ(c.first, mpTestee.convert(c.second));
        EXPECT_EQ(c.second, mpTestee.convert(c.first));
    }

    EXPECT_EQ(EVENT_STATUS::INVALID, mpTestee.convert(EFaultEventStatus::FAULT_STATUS_INVALID));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_INVALID, mpTestee.convert(EVENT_STATUS::INVALID));

    // // test function stop
    // mpTestee->stop();

    // EXPECT_CALL(evmDispacther::getInstance(), sendIncMsg).Times(1);
    // mpTestee->mMatureEvtList.clear();
    // std::vector<uint8_t> v1{1,2,3};
    // mpTestee->mMatureEvtList.push(v1);
    // mpTestee->mMatureEvtList.push(v1.data(), v1.size());
    // mpTestee->sendEvtToMcu();
}

TEST_F(eventHandlerforAswTest, getEventStatus)
{
    eventHandlerforAsw::createInstance(evtAsw2McuMap);

    // Verify that the same instance is returned
    eventHandlerforAsw& mpTestee = eventHandlerforAsw::getInstance();
    auto evt = EFaultEventId::EFAULTEVENTID_MAX_COUNT;
    mpTestee.getEventStatus(evt);
    evt = EFaultEventId::FAULT_ASW_OCP_INVALID_INPUT;
    EXPECT_CALL(evmDebounce::getInstance(), getEventStatus(Eq(mpTestee.mEvtAsw2Mcu[evt])))
    .WillOnce(::testing::Return(EVENT_STATUS::FAILED));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_FAILED, mpTestee.getEventStatus(evt));
}

TEST_F(eventHandlerforAswTest, processGwMsg)
{
    eventHandlerforAsw::createInstance(evtAsw2McuMap);

    // Verify that the same instance is returned
    eventHandlerforAsw& mpTestee = eventHandlerforAsw::getInstance();
    vector_FaultEventListItem faults{
        {.FAULTEVENT_ID = EFaultEventId::FAULT_ASW_MOTION_INPUT_FAULT, .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED}
    };

    VFaultEvent faults_mcu{
        {.m_evtId = DemConf_DemEventParameter_FAULT_ASW_MOTION_INPUT_FAULT, .m_status = EVENT_STATUS::PASSED}
    };
    EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(faults_mcu)));
    mpTestee.processGwMsg(faults);
}

TEST_F(eventHandlerforAswTest, processGwMsg_long)
{
    eventHandlerforAsw::createInstance(evtAsw2McuMap);

    // Verify that the same instance is returned
    eventHandlerforAsw& mpTestee = eventHandlerforAsw::getInstance();

    vector_FaultEventListItem faults{
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_FCSVC, .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_FLC,   .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_FNC,   .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_FRC,   .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_FWC,          .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_LSSVC,    .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_RC,  .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_RCSVC,  .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_RLC,  .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_RRC,  .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_CALIB_DATA_INVALID_RSSVC,  .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED}
    };

    VFaultEvent faults_mcu{
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FCSVC,   .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FLC, .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FNC,  .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FRC,       .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_FWC,         .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_LSSVC,   .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RC, .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RCSVC, .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RLC, .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RRC, .m_status = EVENT_STATUS::PASSED},
        {.m_evtId = DemConf_DemEventParameter_FAULT_CALIB_DATA_INVALID_RSSVC, .m_status = EVENT_STATUS::PASSED}
    };

    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_PAS_System_State_all), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_PAS_System_State_front), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_PAS_System_State_rear), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_TimeStamp_Status), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_EPB_R_1_FltLvl), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_AVHFailSts), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_LHFPulseCounterFailSts), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_LHRPulseCounterFailSts), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_RHFPulseCounterFailSts), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_RHRPulseCounterFailSts), Eq(EVENT_STATUS::PASSED)));
    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_STAT_ShifterLeverFault), Eq(EVENT_STATUS::PASSED)));
    EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(faults_mcu)));
    mpTestee.processGwMsg(faults);
}

TEST_F(eventHandlerforAswTest, processGwMsg_invalid)
{
    eventHandlerforAsw::createInstance(evtAsw2McuMap);

    // Verify that the same instance is returned
    eventHandlerforAsw& mpTestee = eventHandlerforAsw::getInstance();

    vector_FaultEventListItem faults{
        {.FAULTEVENT_ID = EFaultEventId::FAULT_PARKINGVIPER_CALIBRATION_DATA_ERROR, .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_PASSED},
        {.FAULTEVENT_ID = EFaultEventId::FAULT_PARKINGVIPER_CALIBRATION_DATA_ERROR, .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_INVALID},
        {.FAULTEVENT_ID = EFaultEventId::EFAULTEVENTID_MAX_COUNT, .FAULTEVENT_STATUS = EFaultEventStatus::FAULT_STATUS_INVALID}
    };

    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_PAS_System_State_all), Eq(EVENT_STATUS::PASSED)));
    VFaultEvent faults_mcu{
        {.m_evtId = DemConf_DemEventParameter_FAULT_ParkingViper_Calibration_Data_Error, .m_status = EVENT_STATUS::PASSED}
    };
    EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(faults_mcu)));
    mpTestee.processGwMsg(faults);
    mpTestee.mEvtAsw2Mcu.clear();
    mpTestee.processGwMsg(faults);
}
