
#ifndef VALIN_DRIVING_PARKING_CHASSIS_HPP
#define VALIN_DRIVING_PARKING_CHASSIS_HPP

#include "vfc/core/vfc_types.hpp"

namespace valin
{
enum class E_ABSActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_ABSFault : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_TCSActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_TCSFault : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_VDCActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_VDCFault : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_EBDFault : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_HHCActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_HHCFailSts : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT_LAMP_ON = 0x1
};

enum class E_HDCActiveSts : vfc::uint8_t
{
    OFF = 0x0,
    NOT_ACTIVE_BRAKING = 0x1,
    ACTIVE_BRAKING = 0x2,
    NOT_USED = 0x3
};

enum class E_HDCFailSts : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT_LAMP_ON = 0x1
};

enum class E_AVHSts : vfc::uint8_t
{
    OFF = 0x0,
    STANDBY = 0x1,
    ACTIVE = 0x2,
    NOT_USED = 0x3
};

enum class E_AVHFailSts : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT_LAMP_ON = 0x1
};

enum class E_CDPActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_CDPFailSts : vfc::uint8_t
{
    FAIL_NOT_PRESENT = 0x0,
    FAIL_PRESENT_LAMP_ON = 0x1
};


enum class E_DTCAvailable : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_DTCActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_VehicleStandstill : vfc::uint8_t
{
    NOT_STANDSTILL = 0x0,
    STANDSTILL = 0x1,
    INVALID = 0x2,
    RESERVED = 0x3
};

enum class E_VehicleSpeed_Vld : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_ESPdisabled : vfc::uint8_t
{
    ENABLE = 0x0,
    DISABLE = 0x1
};

enum class E_TCSdisabled : vfc::uint8_t
{
    ENABLE = 0x0,
    DISABLE = 0x1
};

enum class E_MasterCylinderPressureVD : vfc::uint8_t
{
    NOT_VALID = 0x0,
    VALID = 0x1
};

enum class E_AEBdecActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_AEBdecAvailable : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_NoBrakeForce : vfc::uint8_t
{
    EXIST_BRAKE_FORCE = 0x0,
    NO_BRAKE_FORCE = 0x1
};

enum class E_IPB_InputRodStrokeStatus : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_LHFPulseCounterFailSts : vfc::uint8_t
{
    FAIL_NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_LHFWheelDriveDirection : vfc::uint8_t
{
    INIT = 0x0,
    FORWARD = 0x1,
    BACKWARD = 0x2,
    STOP = 0x3,
    INVALID = 0x4,
    RESERVED = 0x5
};

enum class E_LHFWheelSpeedRawValidData : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_RHFPulseCounterFailSts : vfc::uint8_t
{
    FAIL_NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_RHFWheelDriveDirection : vfc::uint8_t
{
    INIT = 0x0,
    FORWARD = 0x1,
    BACKWARD = 0x2,
    STOP = 0x3,
    INVALID = 0x4,
    RESERVED = 0x5
};

enum class E_RHFWheelSpeedRawValidData : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_LHRPulseCounterFailSts : vfc::uint8_t
{
    FAIL_NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_LHRWheelDriveDirection : vfc::uint8_t
{
    INIT = 0x0,
    FORWARD = 0x1,
    BACKWARD = 0x2,
    STOP = 0x3,
    INVALID = 0x4,
    RESERVED = 0x5
};

enum class E_LHRWheelSpeedRawValidData : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_RHRPulseCounterFailSts : vfc::uint8_t
{
    FAIL_NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_RHRWheelDriveDirection : vfc::uint8_t
{
    INIT = 0x0,
    FORWARD = 0x1,
    BACKWARD = 0x2,
    STOP = 0x3,
    INVALID = 0x4,
    RESERVED = 0x5
};

enum class E_RHRWheelSpeedRawValidData : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_DrivingDecCtlAvl : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_DrivingDecActSts : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE_L12 = 0x1,
    RESERVED = 0x2
};

enum class E_DrivingActiveVehHld : vfc::uint8_t
{
    NOT_HOLD = 0x0,
    HOLD = 0x1
};

enum class E_ParkActiveVehHld : vfc::uint8_t
{
    NOT_HOLD = 0x0,
    HOLD = 0x1
};

enum class E_ParkFailureSts : vfc::uint8_t
{
    NO_ERROR = 0x0,
    APA_DRIVER_NOT_PRESENT = 0x1,
    AVP_TOO_HIGH_SLOPE = 0x2,
    TOO_HIGH_SPEED = 0x3,
    UNEXPECT_EPB_APPLY = 0x4,
    RESERVED = 0x5,
    VEHICLEBLOCK = 0x6,
    ERROR = 0x7,
    AVP_TRIGGER_NOT_SECURE = 0x8
};

enum class E_ParkDecActSts : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    APA = 0x1,
    RPA = 0x2,
    AVP_HPA_VPA = 0x3,
    MEB = 0x4,
    RESERVED = 0x5
};

enum class E_ApaAvl : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_RpaAvl : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_MebAvl : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};


enum class E_AbpActSts : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_AbpAvlSts : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_AwbActSts : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_AwbAvlSts : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_AbaActSts : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_AbaAvlSts : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_AbaLvlSts : vfc::uint8_t
{
    NO_LEVEL = 0x0,
    LEVEL1 = 0x1,
    LEVEL2 = 0x2,
    LEVEL3 = 0x3
};

enum class E_DiscTempHigh : vfc::uint8_t
{
    NOT_HIGH = 0x0,
    TEMP_TOO_HIGH = 0x1
};

enum class E_BrakesystemFailSts : vfc::uint8_t
{
    FAIL_NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1
};

enum class E_SCMActive : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_SCMAvalable : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_EpbStatus : vfc::uint8_t
{
    EPB_STATUS_UNKNOWN = 0x0,
    EPB_STATUS_ENGAGED = 0x1,
    EPB_STATUS_DISENGAGED = 0x2,
    EPB_STATUS_APPLYING = 0x3,
    EPB_STATUS_RELEASING = 0x4,
    EPB_STATUS_FAULT = 0x5
};

enum class E_EPB_DynBrkgSt : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    CDP_ACTIVE = 0x1,
    RWU_ACTIVE = 0x2,
    LIMP_HOME = 0x3
};

enum class E_EPB_AvlSt : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_EPB_FltLvl : vfc::uint8_t
{
    NO_FAULT = 0x0,
    ONE_CALIPER_FAULTL = 0x1,
    ONE_CALIPER_FAULTR = 0x2,
    TWO_CALIPER_FAULT = 0x3
};

enum class E_EPB_ParkBrkCpby : vfc::uint8_t
{
    NONE = 0x0,
    REDUCED = 0x1,
    FULL = 0x2,
    RESERVED = 0x3
};

enum class E_EPB_DrvrRqParkBrk : vfc::uint8_t
{
    NOREQUEST = 0x0,
    RELEASE = 0x1,
    APPLY = 0x2,
    RESERVED = 0x3
};

enum class E_EPB_DrvrRqParkBrkVld : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_GasPedalPosition_Vld : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_BrkPedlState : vfc::uint8_t
{
    NOT_APPLIED = 0x0,
    APPLIED = 0x1
};

enum class E_VCU_BrakePedalStsValidData : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_DrivingMode : vfc::uint8_t
{
    DRIVINGMODEECO = 0x0,
    DRIVINGMODECOMFORT = 0x1,
    DRIVINGMODEDYNAMIC = 0x2,
    DRIVINGMODESPECIAL = 0x3,
    NOTDISPLAY = 0x4
};

enum class E_HVReady : vfc::uint8_t
{
    LMPOFF = 0x0,
    LMPON = 0x1
};

enum class E_GearStatus : vfc::uint8_t
{
    NOREQUEST = 0x0,
    GEARP = 0x1,
    GEARR = 0x2,
    GEARN = 0x3,
    GEARD = 0x4,
    RESERVED1 = 0x5,
    RESERVED2 = 0x6,
    INVALID = 0x7
};

enum class E_ActualGear_Vld : vfc::uint8_t
{
    NOT_VALID = 0x0,
    VALID = 0x1
};

enum class E_VCU_TargetGear : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    TARGET_GEAR_P = 0x1,
    TARGET_GEAR_R = 0x2,
    TARGET_GEAR_N = 0x3,
    TARGET_GEAR_D = 0x4,
    INVALID_GEAR = 0x5
};

enum class E_VCU_TargetGearValidData : vfc::uint8_t
{
    NOT_VALID = 0x0,
    VALID = 0x1
};

enum class E_VCU_DrvrGearIntervention : vfc::uint8_t
{
    NO_INTERVENTION = 0x0,
    INTERVENTION = 0x1
};

enum class E_VCU_ActWheelTorqueStsFA : vfc::uint8_t
{
    NO_FAILURE = 0x0,
    FAILURE = 0x1
};

enum class E_VCU_ActWheelSpdStsFA : vfc::uint8_t
{
    NO_FAILURE = 0x0,
    FAILURE = 0x1
};

enum class E_VCU_ActWheelSpdStsRA : vfc::uint8_t
{
    NO_FAILURE = 0x0,
    FAILURE = 0x1
};

enum class E_VCU_ActWheelTorqueStsRA : vfc::uint8_t
{
    NO_FAILURE = 0x0,
    FAILURE = 0x1
};

enum class E_VCU_AcceleratorPosRawIVD : vfc::uint8_t
{
    VALID = 0x1,
    NOT_VALID = 0x0
};

enum class E_VCU_PtTqAvl : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1,
    AVAILABLE_DEGRADED = 0x2,
    FAULT = 0x3
};

enum class E_VCU_PtTqActvSts : vfc::uint8_t
{
    NOT_RESPONSE = 0x0,
    RESPONSED = 0x1
};

enum class E_VCU_DrvrAccrPedlOvrd : vfc::uint8_t
{
    NOT_OVERRIDE = 0x0,
    OVERRIDE = 0x1
};

enum class E_VCU_VehWhlActTqVld : vfc::uint8_t
{
    NO_FAILURE = 0x0,
    FAILURE = 0x1
};

enum class E_VCU_PtTqMaxVld : vfc::uint8_t
{
    NO_FAILURE = 0x0,
    FAILURE = 0x1
};

enum class E_VCU_GasPedalInhabition : vfc::uint8_t
{
    NOT_INTERVENTION = 0x0,
    INTERVENTION = 0x1
};

enum class E_VCU_VehWhlActTqADSVld : vfc::uint8_t
{
    NO_FAILURE = 0x0,
    FAILURE = 0x1
};

enum class E_YawrateSigValidData : vfc::uint8_t
{
    INVALID = 0x0,
    INITIALIZE = 0x1,
    VALID = 0x2,
    RESERVED = 0x3
};

enum class E_LateralAccelerationSigVD : vfc::uint8_t
{
    INVALID = 0x0,
    INITIALIZE = 0x1,
    VALID = 0x2,
    RESERVED = 0x3
};

enum class E_LongitudinalAccelerationVD : vfc::uint8_t
{
    INVALID = 0x0,
    INITIALIZE = 0x1,
    VALID = 0x2,
    RESERVED = 0x3
};

enum class E_ACU_YASCalibrationSts : vfc::uint8_t
{
    SENSOR_NOT_CALIBRATED = 0x0,
    SENSOR_CALIBRATED = 0x1
};

enum class E_ACU_CrashOutputSts : vfc::uint8_t
{
    NO_CRASH = 0x00,
    BELT_CRASH = 0x01,
    FRONT_CRASH = 0x02,
    LEFT_SIDE_CRASH = 0x04,
    RIGHT_SIDE_CRASH = 0x08,
    REAR_CRASH = 0x10,
    ROLL_CRASH = 0x20
};

enum class E_ACU_SCMRequest : vfc::uint8_t
{
    NO_CRASH = 0x0,
    FRONT_CRASH = 0x1,
    SIDE_CRASH = 0x2,
    REAR_CRASH = 0x3,
    ROLL_CRASH = 0x4,
    RESERVED1 = 0x5,
    RESERVED2 = 0x6,
    RESERVED3 = 0x7
};

enum class E_SteeringAngleVld : vfc::uint8_t
{
    NOT_VALID = 0x0,
    VALID = 0x1
};

enum class E_SteeringAngleSpeedVld : vfc::uint8_t
{
    NOT_VALID = 0x0,
    VALID = 0x1
};

enum class E_TorsionBarTorqueDir : vfc::uint8_t
{
    POSTIVE = 0x0,
    NEGATIVE = 0x1
};

enum class E_TosionBarTorqueVld : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_EPS_AgParkCtrlAvl : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_EPS_AgParkCtrlSts : vfc::uint8_t
{
    NO_ACTIVE = 0x0,
    READY = 0x1,
    ACTIVE = 0x2
};

enum class E_EPS_AgPilotCtrlAvl : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_EPS_AgPilotCtrlSts : vfc::uint8_t
{
    NO_ACTIVE = 0x0,
    RESERVED = 0x1,
    ACTIVE = 0x2
};

enum class E_EPS_TqCtrlAvl : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    AVAILABLE = 0x1
};

enum class E_EPS_TqCtrlSts : vfc::uint8_t
{
    DISABLE = 0x0,
    ENABLE = 0x1,
    ACTIVE = 0x2
};

enum class E_EPS_LdwWarnSts : vfc::uint8_t
{
    NOTACTIVE = 0x0,
    ACTIVE_LEVEL_HIGH = 0x1,
    ACTIVE_LEVEL_LOW = 0x2,
    RESERVED = 0x3
};

enum class E_EPS_LdwWarnStsVD : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_EPS_SteerPinionTqVld : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_EPS_SteerDrvrOvrd : vfc::uint8_t
{
    NOT_OVERRIDE = 0x0,
    OVERRIDE = 0x1
};

enum class E_EPS_SteerDrvrOvrdVld : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_EPS_SteerMod : vfc::uint8_t
{
    NO_FUNCTION = 0x0,
    PARKING_MODE = 0x1,
    DRIVING_MODE = 0x2,
    EMERGENCY_MODE = 0x3
};

enum class E_EPS_OverrangeFeedback : vfc::uint8_t
{
    NOT_OVERRANGE = 0x0,
    ANGLE_OVERRANGE = 0x1,
    ANGLESPEED_OVERRANGE = 0x2,
    TORQUE_OVERRANGE = 0x3,
    RESERVED = 0x4
};

enum class E_EPS_OverrangeFeedbackVD : vfc::uint8_t
{
    NOT_VALID = 0x0,
    VALID = 0x1
};

enum class E_EPSFailSts : vfc::uint8_t
{
    NOT_PRESENT = 0x0,
    FAIL_PRESENT = 0x1,
    RESERVED1 = 0x2,
    RESERVED2 = 0x3
};

enum class E_ASU_SysFailSts : vfc::uint8_t
{
    NO_FAIL = 0x0,
    LIMPUPMODE = 0x1,
    FAIL = 0x2,
    RESERVED = 0x3
};

enum class E_ASU_SuspCurrentLvl : vfc::uint8_t
{
    INVALID = 0x0,
    VERY_HIGH = 0x1,
    BETWEEN_VERY_HIGH_HIGH = 0x2,
    HIGH = 0x3,
    BETWEEN_HIGH_NORMAL = 0x4,
    NORMAL = 0x5,
    BETWEEN_NORMAL_LOW = 0x6,
    LOW = 0x7,
    BETWEEN_LOW_VERY_LOW = 0x8,
    VERY_LOW = 0x9,
    EASY_ENTRY_ENABLE = 0xA,
    EASY_LOADING = 0xB,
    RESERVED1 = 0xC,
    RESERVED2 = 0xD,
    RESERVED3 = 0xE,
    RESERVED4 = 0xF
};

enum class E_ASU_SuspTarLvl : vfc::uint8_t
{
    NO_REQUIREMENT = 0x0,
    VERY_HIGH = 0x1,
    HIGH = 0x2,
    NORMAL = 0x3,
    LOW = 0x4,
    VERY_LOW = 0x5,
    EASY_ENTRY_ENABLE = 0x6,
    EASY_LOADING = 0x7
};

enum class E_ASU_ECASSysSts : vfc::uint8_t
{
    INVALID = 0x0,
    AXISLIFTING = 0x1,
    AXISLOWERING = 0x2,
    AXISHOLDING = 0x3,
    FUNCTION_SHUTDOWN = 0x4
};

enum class E_ASU_SensorErrorSts : vfc::uint8_t
{
    ALL_FOUR_NO_FAULT = 0x0,
    RR_FAULTY = 0x1,
    LR_FAULTY = 0x2,
    RR_LR_FAULT = 0x3,
    RF_FAULTY = 0x4,
    RF_RR_FAULT = 0x5,
    RF_LR_FAULT = 0x6,
    RF_LR_RR_FAULT = 0x7,
    LF_FAULT = 0x8,
    LF_RR_FAULT = 0x9,
    LF_LR_FAULT = 0xA,
    LF_LR_RR_FAULT = 0xB,
    LF_RF_FAULT = 0xC,
    LF_RF_RR_FAULT = 0xD,
    LF_RF_LR_FAULT = 0xE,
    FOUR_SENSORS_FAULT = 0xF
};

enum class E_BMS_ChgWireConnect_LightSts : vfc::uint8_t
{
    DISCONNECT = 0x0,
    CONNECT = 0x1
};

enum class E_OBC_ChargeConnectSts : vfc::uint8_t
{
    NOT_CONNECTED = 0x0,
    CHARGE_CONNECTED = 0x1,
    V2V = 0x2,
    V2L = 0x3,
    HALF_CONNECTION = 0x4,
    ERROR = 0x5,
    RESERVED1 = 0x6,
    RESERVED2 = 0x7
};

enum class E_FLCR_FCTAWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};

enum class E_FLCR_FCTBWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};

enum class E_FRCR_FCTAWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};

enum class E_FRCR_FCTBWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};

enum class E_RLCR_RCTAWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};

enum class E_RLCR_RCTBWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};

enum class E_RRCR_RCTAWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};

enum class E_RRCR_RCTBWarn : vfc::uint8_t
{
    NO_WARNING = 0x0,
    WARNING = 0x1
};
enum class E_AEBStatus : vfc::uint8_t
{
    OFF = 0x0,
    ON = 0x1,
    FAILURE = 0x2,
    NO_ACTIVE = 0x3,
    ACTIVE = 0x4,
    PRE_FILL = 0x5
};
enum class E_FCWStatus : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    LOW = 0x1,
    MIDDLE = 0x2,
    HIGH = 0x3,
    RESERVED = 0x4
};
struct port_driving_parking_chassis
{
    E_ABSActive m_ABSActive{E_ABSActive::NOT_ACTIVE};
    E_ABSFault m_ABSFault{E_ABSFault::NOT_PRESENT};
    E_TCSActive m_TCSActive{E_TCSActive::NOT_ACTIVE};
    E_TCSFault m_TCSFault{E_TCSFault::NOT_PRESENT};
    E_VDCActive m_VDCActive{E_VDCActive::NOT_ACTIVE};
    E_VDCFault m_VDCFault{E_VDCFault::NOT_PRESENT};
    E_EBDFault m_EBDFault{E_EBDFault::NOT_PRESENT};
    E_HHCActive m_HHCActive{E_HHCActive::NOT_ACTIVE};
    E_HHCFailSts m_HHCFailSts{E_HHCFailSts::NOT_PRESENT};
    E_HDCActiveSts m_HDCActiveSts{E_HDCActiveSts::OFF};
    E_HDCFailSts m_HDCFailSts{E_HDCFailSts::NOT_PRESENT};
    E_AVHSts m_AVHSts{E_AVHSts::OFF};
    E_AVHFailSts m_AVHFailSts{E_AVHFailSts::NOT_PRESENT};
    E_CDPActive m_CDPActive{E_CDPActive::NOT_ACTIVE};
    E_CDPFailSts m_CDPFailSts{E_CDPFailSts::FAIL_NOT_PRESENT};
    E_DTCAvailable m_DTCAvailable{E_DTCAvailable::NOT_AVAILABLE};
    E_DTCActive m_DTCActive{E_DTCActive::NOT_ACTIVE};
    E_VehicleStandstill m_VehicleStandstill{E_VehicleStandstill::NOT_STANDSTILL};
    vfc::float32_t m_VehicleSpeed{0.0f}; // km/h
    E_VehicleSpeed_Vld m_VehicleSpeed_Vld{E_VehicleSpeed_Vld::NOT_VALID};
    E_ESPdisabled m_ESPdisabled{E_ESPdisabled::ENABLE};
    E_TCSdisabled m_TCSdisabled{E_TCSdisabled::ENABLE};
    vfc::uint32_t m_MasterCylinderPressure{0u}; // Bar
    E_MasterCylinderPressureVD m_MasterCylinderPressureVD{E_MasterCylinderPressureVD::NOT_VALID};
    E_AEBdecActive m_AEBdecActive{E_AEBdecActive::NOT_ACTIVE};
    E_AEBdecAvailable m_AEBdecAvailable{E_AEBdecAvailable::NOT_AVAILABLE};
    E_NoBrakeForce m_NoBrakeForce{E_NoBrakeForce::EXIST_BRAKE_FORCE};
    vfc::float32_t m_IPB_InputRodStroke{0.0f}; // mm
    E_IPB_InputRodStrokeStatus m_IPB_InputRodStrokeStatus{E_IPB_InputRodStrokeStatus::VALID};
    vfc::float32_t m_LHFWheelSpeedRPM{0.0f}; // rpm
    vfc::uint32_t m_LHFPulseCounter{0u};     // pulse
    E_LHFPulseCounterFailSts m_LHFPulseCounterFailSts{E_LHFPulseCounterFailSts::FAIL_NOT_PRESENT};
    E_LHFWheelDriveDirection m_LHFWheelDriveDirection{E_LHFWheelDriveDirection::INIT};
    vfc::float32_t m_LHFWheelSpeedRaw{0.0f}; // m/s
    E_LHFWheelSpeedRawValidData m_LHFWheelSpeedRawValidData{E_LHFWheelSpeedRawValidData::NOT_VALID};
    vfc::float32_t m_RHFWheelSpeedRPM{0.0f}; // rpm
    vfc::uint32_t m_RHFPulseCounter{0u};
    E_RHFPulseCounterFailSts m_RHFPulseCounterFailSts{E_RHFPulseCounterFailSts::FAIL_NOT_PRESENT};
    E_RHFWheelDriveDirection m_RHFWheelDriveDirection{E_RHFWheelDriveDirection::INIT};
    vfc::float32_t m_RHFWheelSpeedRaw{0.0f};
    E_RHFWheelSpeedRawValidData m_RHFWheelSpeedRawValidData{E_RHFWheelSpeedRawValidData::NOT_VALID};
    vfc::float32_t m_LHRWheelSpeedRPM{0.0f};
    vfc::uint32_t m_LHRPulseCounter{0u};
    E_LHRPulseCounterFailSts m_LHRPulseCounterFailSts{E_LHRPulseCounterFailSts::FAIL_NOT_PRESENT};
    E_LHRWheelDriveDirection m_LHRWheelDriveDirection{E_LHRWheelDriveDirection::INIT};
    vfc::float32_t m_LHRWheelSpeedRaw{0.0f};
    E_LHRWheelSpeedRawValidData m_LHRWheelSpeedRawValidData{E_LHRWheelSpeedRawValidData::NOT_VALID};
    vfc::float32_t m_RHRWheelSpeedRPM{0.0f};
    vfc::uint32_t m_RHRPulseCounter{0u};
    E_RHRPulseCounterFailSts m_RHRPulseCounterFailSts{E_RHRPulseCounterFailSts::FAIL_NOT_PRESENT};
    E_RHRWheelDriveDirection m_RHRWheelDriveDirection{E_RHRWheelDriveDirection::INIT};
    vfc::float32_t m_RHRWheelSpeedRaw{0.0f};
    E_RHRWheelSpeedRawValidData m_RHRWheelSpeedRawValidData{E_RHRWheelSpeedRawValidData::NOT_VALID};
    E_DrivingDecCtlAvl m_DrivingDecCtlAvl{E_DrivingDecCtlAvl::VALID};
    E_DrivingDecActSts m_DrivingDecActSts{E_DrivingDecActSts::ACTIVE_L12};
    E_DrivingActiveVehHld m_DrivingActiveVehHld{E_DrivingActiveVehHld::NOT_HOLD};
    E_ParkActiveVehHld m_ParkActiveVehHld{E_ParkActiveVehHld::NOT_HOLD};
    E_ParkFailureSts m_ParkFailureSts{E_ParkFailureSts::NO_ERROR};
    E_ParkDecActSts m_ParkDecActSts{E_ParkDecActSts::NOT_ACTIVE};
    E_ApaAvl m_ApaAvl{E_ApaAvl::NOT_AVAILABLE};
    E_RpaAvl m_RpaAvl{E_RpaAvl::NOT_AVAILABLE};
    E_MebAvl m_MebAvl{E_MebAvl::NOT_AVAILABLE};
    E_AbpActSts m_AbpActSts{E_AbpActSts::NOT_ACTIVE};
    E_AbpAvlSts m_AbpAvlSts{E_AbpAvlSts::NOT_AVAILABLE};
    E_AwbActSts m_AwbActSts{E_AwbActSts::NOT_ACTIVE};
    E_AwbAvlSts m_AwbAvlSts{E_AwbAvlSts::NOT_AVAILABLE};
    E_AbaActSts m_AbaActSts{E_AbaActSts::NOT_ACTIVE};
    E_AbaAvlSts m_AbaAvlSts{E_AbaAvlSts::NOT_AVAILABLE};
    E_AbaLvlSts m_AbaLvlSts{E_AbaLvlSts::NO_LEVEL};
    E_DiscTempHigh m_DiscTempHigh{E_DiscTempHigh::NOT_HIGH};
    E_BrakesystemFailSts m_BrakesystemFailSts{E_BrakesystemFailSts::FAIL_NOT_PRESENT};
    E_SCMActive m_SCMActive{E_SCMActive::NOT_ACTIVE};
    E_SCMAvalable m_SCMAvalable{E_SCMAvalable::NOT_AVAILABLE};
    E_EpbStatus m_EpbStatus{E_EpbStatus::EPB_STATUS_UNKNOWN};
    E_EPB_DynBrkgSt m_EPB_DynBrkgSt{E_EPB_DynBrkgSt::NOT_ACTIVE};
    E_EPB_AvlSt m_EPB_AvlSt{E_EPB_AvlSt::NOT_AVAILABLE};
    E_EPB_FltLvl m_EPB_FltLvl{E_EPB_FltLvl::NO_FAULT};
    E_EPB_ParkBrkCpby m_EPB_ParkBrkCpby{E_EPB_ParkBrkCpby::NONE};
    E_EPB_DrvrRqParkBrk m_EPB_DrvrRqParkBrk{E_EPB_DrvrRqParkBrk::NOREQUEST};
    E_EPB_DrvrRqParkBrkVld m_EPB_DrvrRqParkBrkVld{E_EPB_DrvrRqParkBrkVld::INVALID};
    vfc::float32_t m_GasPedalRealPosition{0.0f}; // Unit: % , [0-100]
    E_GasPedalPosition_Vld m_GasPedalRealPosition_Vld{E_GasPedalPosition_Vld::VALID};
    E_BrkPedlState m_BrkPedlState{E_BrkPedlState::NOT_APPLIED};
    E_VCU_BrakePedalStsValidData m_VCU_BrakePedalStsValidData{E_VCU_BrakePedalStsValidData::VALID};
    E_DrivingMode m_DrivingMode{E_DrivingMode::NOTDISPLAY};
    E_HVReady m_HVReady{E_HVReady::LMPOFF};
    vfc::uint32_t m_VCU_DynamicRangeAval{0u}; // km
    E_GearStatus m_GearStatus{E_GearStatus::NOREQUEST};
    E_ActualGear_Vld m_ActualGear_Vld{E_ActualGear_Vld::NOT_VALID};
    E_VCU_TargetGear m_VCU_TargetGear{E_VCU_TargetGear::NO_REQUEST};
    E_VCU_TargetGearValidData m_VCU_TargetGearValidData{E_VCU_TargetGearValidData::NOT_VALID};
    E_VCU_DrvrGearIntervention m_VCU_DrvrGearIntervention{E_VCU_DrvrGearIntervention::NO_INTERVENTION};
    vfc::int32_t m_VCU_ActWheelTorqueFA{0u}; // N*m
    E_VCU_ActWheelTorqueStsFA m_VCU_ActWheelTorqueStsFA{E_VCU_ActWheelTorqueStsFA::NO_FAILURE};
    vfc::int32_t m_VCU_ActWheelSpdFA{0u};
    E_VCU_ActWheelSpdStsFA m_VCU_ActWheelSpdStsFA{E_VCU_ActWheelSpdStsFA::NO_FAILURE};
    vfc::int32_t m_VCU_ActWheelSpdRA{0u};
    E_VCU_ActWheelSpdStsRA m_VCU_ActWheelSpdStsRA{E_VCU_ActWheelSpdStsRA::NO_FAILURE};
    vfc::int32_t m_VCU_ActWheelTorqueRA{0u}; // N*m
    E_VCU_ActWheelTorqueStsRA m_VCU_ActWheelTorqueStsRA{E_VCU_ActWheelTorqueStsRA::NO_FAILURE};
    vfc::float32_t m_VCU_AcceleratorPosRaw{0.0f};
    E_VCU_AcceleratorPosRawIVD m_VCU_AcceleratorPosRawIVD{E_VCU_AcceleratorPosRawIVD::VALID};
    vfc::int32_t m_VCU_DriverTorqueDesired{0u};
    E_VCU_PtTqAvl m_VCU_PtTqAvl{E_VCU_PtTqAvl::NOT_AVAILABLE};
    E_VCU_PtTqActvSts m_VCU_PtTqActvSts{E_VCU_PtTqActvSts::NOT_RESPONSE};
    E_VCU_DrvrAccrPedlOvrd m_VCU_DrvrAccrPedlOvrd{E_VCU_DrvrAccrPedlOvrd::NOT_OVERRIDE};
    vfc::uint32_t m_VCU_VehWhlActTq{0u};
    E_VCU_VehWhlActTqVld m_VCU_VehWhlActTqVld{E_VCU_VehWhlActTqVld::NO_FAILURE};
    vfc::uint32_t m_VCU_PtTqMax{0u};
    E_VCU_PtTqMaxVld m_VCU_PtTqMaxVld{E_VCU_PtTqMaxVld::NO_FAILURE};
    E_VCU_GasPedalInhabition m_VCU_GasPedalInhabition{E_VCU_GasPedalInhabition::NOT_INTERVENTION};
    vfc::uint32_t m_VCU_VehWhlActTqADS{0u};
    E_VCU_VehWhlActTqADSVld m_VCU_VehWhlActTqADSVld{E_VCU_VehWhlActTqADSVld::NO_FAILURE};
    vfc::float32_t m_LateralAcceleration{0.0f}; // g
    vfc::float32_t m_YawRate{0.0f};             // deg/sec
    E_YawrateSigValidData m_YawrateSigValidData{E_YawrateSigValidData::INITIALIZE};
    E_LateralAccelerationSigVD m_LateralAccelerationSigVD{E_LateralAccelerationSigVD::INITIALIZE};
    vfc::float32_t m_LongitudinalAcceleration{0.0f}; // g
    E_LongitudinalAccelerationVD m_LongitudinalAccelerationVD{E_LongitudinalAccelerationVD::INITIALIZE};
    E_ACU_YASCalibrationSts m_ACU_YASCalibrationSts{E_ACU_YASCalibrationSts::SENSOR_NOT_CALIBRATED};
    E_ACU_CrashOutputSts m_ACU_CrashOutputSts{E_ACU_CrashOutputSts::NO_CRASH};
    E_ACU_SCMRequest m_ACU_SCMRequest{E_ACU_SCMRequest::NO_CRASH};
    vfc::float32_t m_SteeringAngle{0.0f}; // deg The actual range is from -720 deg to +720 deg.
    E_SteeringAngleVld m_SteeringAngleVld{E_SteeringAngleVld::NOT_VALID};
    vfc::float32_t m_SteeringAngleSpeed{0.0f}; // deg/Sec
    E_SteeringAngleSpeedVld m_SteeringAngleSpeedVld{E_SteeringAngleSpeedVld::NOT_VALID};
    vfc::float32_t m_TorsionBarTorque{0.0f}; // N*m
    E_TorsionBarTorqueDir m_TorsionBarTorqueDir{E_TorsionBarTorqueDir::POSTIVE};
    E_TosionBarTorqueVld m_TosionBarTorqueVld{E_TosionBarTorqueVld::INVALID};
    E_EPS_AgParkCtrlAvl m_EPS_AgParkCtrlAvl{E_EPS_AgParkCtrlAvl::NOT_AVAILABLE};
    E_EPS_AgParkCtrlSts m_EPS_AgParkCtrlSts{E_EPS_AgParkCtrlSts::NO_ACTIVE};
    E_EPS_AgPilotCtrlAvl m_EPS_AgPilotCtrlAvl{E_EPS_AgPilotCtrlAvl::NOT_AVAILABLE};
    E_EPS_AgPilotCtrlSts m_EPS_AgPilotCtrlSts{E_EPS_AgPilotCtrlSts::NO_ACTIVE};
    E_EPS_TqCtrlAvl m_EPS_TqCtrlAvl{E_EPS_TqCtrlAvl::NOT_AVAILABLE};
    E_EPS_TqCtrlSts m_EPS_TqCtrlSts{E_EPS_TqCtrlSts::DISABLE};
    E_EPS_LdwWarnSts m_EPS_LdwWarnSts{E_EPS_LdwWarnSts::NOTACTIVE};
    E_EPS_LdwWarnStsVD m_EPS_LdwWarnStsVD{E_EPS_LdwWarnStsVD::INVALID};
    vfc::float32_t m_EPS_SteerPinionTq{0.0f}; // N*m
    E_EPS_SteerPinionTqVld m_EPS_SteerPinionTqVld{E_EPS_SteerPinionTqVld::INVALID};
    E_EPS_SteerDrvrOvrd m_EPS_SteerDrvrOvrd{E_EPS_SteerDrvrOvrd::NOT_OVERRIDE};
    E_EPS_SteerDrvrOvrdVld m_EPS_SteerDrvrOvrdVld{E_EPS_SteerDrvrOvrdVld::INVALID};
    E_EPS_SteerMod m_EPS_SteerMod{E_EPS_SteerMod::NO_FUNCTION};
    vfc::float32_t m_EPS_drvrSteerTorqueADS{0.0f}; // N*m
    vfc::float32_t m_EPS_ADSMaxTq{0.0f};
    vfc::float32_t m_EPS_ADSMinTq{0.0f};
    E_EPS_OverrangeFeedback m_EPS_OverrangeFeedback{E_EPS_OverrangeFeedback::NOT_OVERRANGE};
    E_EPS_OverrangeFeedbackVD m_EPS_OverrangeFeedbackVD{E_EPS_OverrangeFeedbackVD::NOT_VALID};
    E_EPSFailSts m_EPSFailSts{E_EPSFailSts::NOT_PRESENT};
    E_ASU_SysFailSts m_ASU_SysFailSts{E_ASU_SysFailSts::NO_FAIL};
    E_ASU_SuspCurrentLvl m_ASU_SuspCurrentLvl{E_ASU_SuspCurrentLvl::INVALID};
    E_ASU_SuspTarLvl m_ASU_SuspTarLvl{E_ASU_SuspTarLvl::NO_REQUIREMENT};
    E_ASU_ECASSysSts m_ASU_ECASSysSts{E_ASU_ECASSysSts::INVALID};
    vfc::float32_t m_ASU_LFHeight{0.0f}; // mm
    vfc::float32_t m_ASU_RFHeight{0.0f};
    vfc::float32_t m_ASU_LRHeight{0.0f};
    vfc::float32_t m_ASU_RRHeight{0.0f};
    E_ASU_SensorErrorSts m_ASU_SensorErrorSts{E_ASU_SensorErrorSts::ALL_FOUR_NO_FAULT};
    E_BMS_ChgWireConnect_LightSts m_BMS_ChgWireConnect_LightSts{E_BMS_ChgWireConnect_LightSts::DISCONNECT};
    vfc::uint8_t m_BMS_StateOfChargeLevel{0u};
    E_OBC_ChargeConnectSts m_OBC_ChargeConnectSts{E_OBC_ChargeConnectSts::NOT_CONNECTED};
    E_FLCR_FCTAWarn m_FLCR_FCTAWarn{E_FLCR_FCTAWarn::NO_WARNING};
    E_FLCR_FCTBWarn m_FLCR_FCTBWarn{E_FLCR_FCTBWarn::NO_WARNING};
    E_FRCR_FCTAWarn m_FRCR_FCTAWarn{E_FRCR_FCTAWarn::NO_WARNING};
    E_FRCR_FCTBWarn m_FRCR_FCTBWarn{E_FRCR_FCTBWarn::NO_WARNING};
    E_RLCR_RCTAWarn m_RLCR_RCTAWarn{E_RLCR_RCTAWarn::NO_WARNING};
    E_RLCR_RCTBWarn m_RLCR_RCTBWarn{E_RLCR_RCTBWarn::NO_WARNING};
    E_RRCR_RCTAWarn m_RRCR_RCTAWarn{E_RRCR_RCTAWarn::NO_WARNING};
    E_RRCR_RCTBWarn m_RRCR_RCTBWarn{E_RRCR_RCTBWarn::NO_WARNING};
    E_AEBStatus m_AEBStatus{E_AEBStatus::OFF};
    E_FCWStatus m_FCWStatus{E_FCWStatus::NO_REQUEST};
};

} // namespace valin
#endif
