#ifndef VALIN_DRIVING_PARKING_BODY_HPP
#define VALIN_DRIVING_PARKING_BODY_HPP

#include "vfc/core/vfc_types.hpp"

namespace valin
{

enum class E_FogSts : vfc::uint8_t
{
    NONE = 0X0,
    FRONT = 0X1,
    REAR = 0X2,
    BOTH = 0X3,
};

enum class E_SwitchSts : vfc::uint8_t
{
    CLOSE = 0X0,
    OPEN = 0X1,
};

enum class E_WiperWipingSts : vfc::uint8_t
{
    OFF = 0X0,
    LOW = 0X1,
    HIGH = 0X2
};

enum class E_HazardButtonSwitchSts : vfc::uint8_t
{
    OFF = 0X0,
    ON = 0X1
};

enum class E_DrvrSeatOccupiedSts : vfc::uint8_t
{
    NOT_ACTIVE = 0X0,
    ACTIVE = 0X1
};

enum class E_SeatBeltFaultStatus : vfc::uint8_t
{
    NOT_FAULT = 0X0,
    FAULT = 0X1,
    UNKOWN = 0XFF
};

enum class E_SeatBeltStatus : vfc::uint8_t
{
    NOT_BUCKLED = 0X00,
    BUCKLED = 0X01,
    INVALID = 0X02,
    RESERVED = 0X03
};

enum class E_HoodStatus : vfc::uint8_t
{
    CLOSE = 0X0,
    AJAR = 0X1,
    FULL_OPEN = 0X2,
    INIT = 0XFF
};

enum class E_TPMS_WarnLampSts : vfc::uint8_t
{
    TPMS_WARNLAMP_OFF = 0X0,
    TPMS_WARNLAMP_BLINK = 0X1,
    FULL_OTPMS_WARNLAMP_ON = 0X2
};

enum class E_RLSRainFallInfo : vfc::uint8_t
{
    NO_RAIN = 0X0,
    LIGHT_RAIN = 0X1,
    MODERATE_RAIN = 0X2,
    HEAVYZ_RAIN = 0X3
};

enum class E_RLSSt : vfc::uint8_t
{
    NORMAL_WIPING_RUN = 0X0,
    SENSOR_FAILURE = 0X4
};

enum class E_LightFaults : vfc::uint8_t
{
    NOT_FAULTS = 0X0,
    FAULTS = 0X1,
};

enum class E_BCM_ReturnCode : vfc::uint8_t
{
    SUCCESS = 0x0,
    FAIL_WORKING_CONDITION_UNFULFILLED = 0x1,
    FAIL_HIGHER_PRIORITY_TASK_ONGOING = 0x2,
    FAIL_FUNCTION_UNAVAILABLE = 0x3,
    FAIL_INVALID_SOURCE_ID = 0x4,
    FAIL_DEVICE_ABNORMAL = 0x5,
    FAIL_POWER_SHORTAGE = 0x6,
    FAIL_TIMEOUT = 0x7,
    FAIL_OVERHEATING = 0x8,
    FAIL_OUT_OF_RANGE = 0x9,
    FAIL_ANTIPLAY = 0xA,
    FAIL_DRAG = 0xB,
    FAIL_OVERCURRENT = 0xC,
    FAIL_OTHERS = 0xD,
    UNRECEIVED = 0xFF
};


enum class EMS_LvBattAlarmEvent : vfc::uint8_t
{
    OFF = 0x0,
    ON = 0x1
};

enum class E_PowerStatus : vfc::uint8_t
{
    OFF = 0X0,
    ACC = 0X1, //COMFORTBLE
    ON = 0X2
};

// Visible Light Transmitted
typedef vfc::uint8_t VisbleLightTransmittance;
// Infrared light transmittance
typedef vfc::uint8_t InfraredLightTransmittance;
// Rainfall status
enum class E_RLSRainFallSt : vfc::uint8_t
{
    NO_RAIN = 0X0,
    RAINING = 0X1
};

enum class E_BNCM_4_BLEConnSts : vfc::uint8_t
{
    DEFAULT = 0x0,
    NOT_CONNECTION = 0x1,
    CONNECTION = 0x2,
    RESERVED = 0x3
};

enum class E_BNCM_4_RpaDevicefailSts : vfc::uint8_t
{
    NOFAILURE = 0x0,
    OFFLINE = 0x1,
    LOWBATT = 0x2,
    OTHER_FAILURES = 0x3,
    RESERVED1 = 0x4,
    RESERVED2 = 0x5,
    RESERVED3 = 0x6,
    RESERVED4 = 0x7
};

enum class E_BNCM_4_RpaDeviceDisSts : vfc::uint8_t
{
    NOT_VALID = 0x0,
    IN_THE_CAR = 0x1,
    NORMAL_RANGE = 0x2,
    OUT_OF_RANGE = 0x3
};

enum class E_BNCM_4_RpaModReq : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    REQUEST = 0x1
};

enum class E_BNCM_4_RpaModselect : vfc::uint8_t
{
    NOT_SELECT = 0x0,
    RPA_INT_ON = 0x1,
    RPA_OUT_ON = 0x2,
    RESERVED1 = 0x3,
    RESERVED2 = 0x4,
    RESERVED3 = 0x5,
    RESERVED4 = 0x6,
    RESERVED5 = 0x7
};

enum class E_BNCM_4_RpaBtnSts : vfc::uint8_t
{
    NO_PRESSED = 0x0,
    PRESSED_ON = 0x1
};

enum class E_BNCM_4_StraightInBtnSts : vfc::uint8_t
{
    NO_PRESSED = 0x0,
    PRESSED_ON = 0x1
};

enum class E_BNCM_4_StraightOutBtnSts : vfc::uint8_t
{
    NO_PRESSED = 0x0,
    PRESSED_ON = 0x1
};

enum class E_BNCM_4_RpaBtnCancelSts : vfc::uint8_t
{
    NO_PRESSED = 0x0,
    PRESSED_ON = 0x1
};

enum class E_BNCM_4_PrkOutModSelRmt : vfc::uint8_t
{
    NONE = 0x0,
    FRONT_LEFT_CROSS = 0x1,
    FRONT_LEFT_PARALLEL = 0x2,
    FRONT_OUT = 0x3,
    FRONT_RIGHT_CROSS = 0x4,
    FRONT_RIGHT_PARALLEL = 0x5,
    BACK_OUT = 0x6,
    BACK_LEFT_CROSS = 0x7,
    BACK_RIGHT_CROSS = 0x8,
    RESERVED1 = 0x9,
    RESERVED2 = 0xA,
    RESERVED3 = 0xB,
    RESERVED4 = 0xC,
    RESERVED5 = 0xD,
    RESERVED6 = 0xE,
    RESERVED7 = 0xF
};

enum class E_BNCM_4_BLEErrStatus : vfc::uint8_t
{
    NORROR = 0x0,
    ERROR = 0x1
};

enum class E_BNCM_4_HeartbeatSignal : vfc::uint8_t
{
    NOTACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_GearShiftPos : vfc::uint8_t
{
    POS_ZERO_Z = 0x0,
    POS_ONE_ZMANUAL_POSITION = 0x1,
    POS_TWO_FORWARD_TWICE_X2 = 0x2,
    POS_THREE_FORWARD_ONCE_X1 = 0x3,
    POS_FOUR_BACKWARDS_ONCE_Y1 = 0x4,
    POS_FIVE_BACKWARDS_TWICE_Y2 = 0x5,
    TIPMANUAL_SHIFT_UP = 0x6,
    TIPMANUAL_SHIFT_DOWN = 0x7,
    SHIFTER_NOT_INITIALIZED_INIT = 0x8,
    //    RESERVED = 0x9~0xE,
    RESERVED1 = 0x9,
    RESERVED2 = 0xA,
    RESERVED3 = 0xB,
    RESERVED4 = 0xC,
    RESERVED5 = 0xD,
    RESERVED6 = 0xE,
    SNADOUBLE_FAULT_SHIFTER_SENSOR = 0xF
};

enum class E_GearShiftPosInverse : vfc::uint8_t
{
    SNADOUBLE_FAULT_SHIFTER_SENSOR = 0x0,
    RESERVED1 = 0x1,
    RESERVED2 = 0x2,
    RESERVED3 = 0x3,
    RESERVED4 = 0x4,
    RESERVED5 = 0x5,
    RESERVED6 = 0x6,
    SHIFTER_NOT_INITIALIZED_INIT = 0x7,
    TIP_MINUS_MANUAL_SHIFT_DOWN = 0x8,
    TIP_ADD_MANUAL_SHIFT_UP = 0x9,
    POS_FIVE_BACKWARDS_TWICE_Y2 = 0xA,
    POS_FOUR_BACKWARDS_ONCE_Y1 = 0xB,
    POS_THREE_FORWARD_ONCE_X1 = 0xC,
    POS_TWO_FORWARD_TWICE_X2 = 0xD,
    POS_ONE_MANUAL_POSITION = 0xE,
    POS_ZERO_Z = 0xF
};

enum class E_STAT_ShifterLeverFault : vfc::uint8_t
{
    SHIFT_SENSORS_BOTH_OK = 0x0,
    SHIFT_SENSOR_1_FAULT = 0x1,
    SHIFT_SENSOR_2_FAULT = 0x2,
    SHIFT_SENSORS_BOTH_FAULT = 0x3,
    RESERVED1 = 0x4,
    RESERVED2 = 0x5,
    RESERVED3 = 0x6,
    INVALID = 0x7
};

enum class E_HOD_OnOffSts : vfc::uint8_t
{
    HAND_OFF = 0x0,
    HAND_ON = 0x1
};

enum class E_HOD_OnOffStsValid : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_HOD_HandOnSts : vfc::uint8_t
{
    NONE = 0x0,
    ONE_HAND = 0x1,
    TWO_HAND = 0x2,
    INVALID = 0x3
};

enum class E_HOD_OneHand_Area : vfc::uint8_t
{
    NONE = 0x0,
    LEFT_AREA = 0x1,
    RIGHT_AREA = 0x2,
    BELOW_AREA = 0x3
};

enum class E_HOD_OneHand_AreaValid : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_HOD_LeftArea_Sts : vfc::uint8_t
{
    NONE = 0x0,
    LEFT_AREA_TOUCH = 0x1,
    LEFT_AREA_GRAB = 0x2
};

enum class E_HOD_LeftArea_StsVD : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_HOD_RightArea_Sts : vfc::uint8_t
{
    NONE = 0x0,
    RIGHT_AREA_TOUCH = 0x1,
    RIGHT_AREA_GRAB = 0x2
};

enum class E_HOD_RightArea_StsVD : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_CSA_TurnSigLvrCmd : vfc::uint8_t
{
    TURNSIGLVRCMD_OFF = 0X0,
    TURNSIGLVRCMD_TURN_LEFT = 0X1,
    TURNSIGLVRCMD_TURN_RIGHT = 0X2,
    TURNSIGLVRCMD_LEFT_CHANGE = 0X3,
    TURNSIGLVRCMD_RIGHT_CHANGE = 0X4,
    TURNSIGLVRCMD_RESERVED1 = 0X5,
    TURNSIGLVRCMD_RESERVED2 = 0X6,
    TURNSIGLVRCMD_FAULT = 0X7
};

enum class E_STAT_ParkButton : vfc::uint8_t
{
    NO_REQUEST = 0X0,
    DRIVER_REQUEST_PARK_BUTTON = 0X1,
    PARK_BUTTON_FAULT = 0X2,
    RESERVED = 0X3
};

enum class E_HOD_FC_SYSTEMRR : vfc::uint8_t
{
    NOT_FAULT = 0X0,
    FAULT_OCCURRED = 0X1
};

enum class E_ExternalTemperatureValid : vfc::uint8_t
{
    INVALID = 0x0,
    VALID = 0x1
};

enum class E_TurnLampActiveSt : vfc::uint8_t
{
    CLOSE = 0x0,
    OPEN = 0x1
};

enum class E_DoorStatus : vfc::uint8_t
{
    CLOSE = 0x0,
    OPEN = 0x1
};

enum class E_RearViewFoldSts : vfc::uint8_t
{
    INVALID = 0x0,
    FOLD = 0x1,
    UNFOLD = 0x2,
};

enum class E_TrunkStatus : vfc::uint8_t
{
    CLOSE = 0x0,
    OPEN = 0x1
};

struct valin_driving_parking_body
{
    vfc::float32_t m_ExternalTemperature{0.f}; // C, [-40, 80]
    E_ExternalTemperatureValid m_ExternalTemperatureVld{E_ExternalTemperatureValid::VALID};
    E_GearShiftPos m_GearShiftPos{E_GearShiftPos::SNADOUBLE_FAULT_SHIFTER_SENSOR};
    E_GearShiftPosInverse m_GearShiftPosInverse{E_GearShiftPosInverse::SNADOUBLE_FAULT_SHIFTER_SENSOR};
    E_STAT_ShifterLeverFault m_STAT_ShifterLeverFault{E_STAT_ShifterLeverFault::SHIFT_SENSORS_BOTH_OK};
    E_STAT_ParkButton m_ParkButton{E_STAT_ParkButton::NO_REQUEST};
    E_CSA_TurnSigLvrCmd m_TurnSigLvrCmd{E_CSA_TurnSigLvrCmd::TURNSIGLVRCMD_OFF};
    E_BNCM_4_BLEConnSts m_BNCM_BLEConnSts{E_BNCM_4_BLEConnSts::DEFAULT};
    E_BNCM_4_BLEErrStatus m_BNCM_BLEErrStatus{E_BNCM_4_BLEErrStatus::NORROR};
    vfc::uint8_t m_BNCM_ChallengeFeedback{0u};
    E_BNCM_4_RpaDevicefailSts m_BNCM_RpaDevicefailSts{E_BNCM_4_RpaDevicefailSts::NOFAILURE};
    E_BNCM_4_RpaDeviceDisSts m_BNCM_RpaDeviceDisSts{E_BNCM_4_RpaDeviceDisSts::NOT_VALID};
    E_BNCM_4_RpaModReq m_BNCM_RpaModReq{E_BNCM_4_RpaModReq::NO_REQUEST};
    E_BNCM_4_RpaModselect m_BNCM_RpaModselect{E_BNCM_4_RpaModselect::NOT_SELECT};
    E_BNCM_4_RpaBtnSts m_BNCM_RpaBtnSts{E_BNCM_4_RpaBtnSts::NO_PRESSED};
    E_BNCM_4_StraightInBtnSts m_BNCM_StraightInBtnSts{E_BNCM_4_StraightInBtnSts::NO_PRESSED};
    E_BNCM_4_StraightOutBtnSts m_BNCM_StraightOutBtnSts{E_BNCM_4_StraightOutBtnSts::NO_PRESSED};
    E_BNCM_4_RpaBtnCancelSts m_BNCM_RpaBtnCancelSts{E_BNCM_4_RpaBtnCancelSts::NO_PRESSED};
    E_BNCM_4_PrkOutModSelRmt m_BNCM_PrkOutModSelRmt{E_BNCM_4_PrkOutModSelRmt::NONE};
    E_BNCM_4_HeartbeatSignal m_BNCM_HeartbeatSignal{E_BNCM_4_HeartbeatSignal::NOTACTIVE};
    E_HOD_OnOffSts m_HOD_OnOffSts{E_HOD_OnOffSts::HAND_OFF};
    E_HOD_OnOffStsValid m_HOD_OnOffStsValid{E_HOD_OnOffStsValid::INVALID};
    E_HOD_HandOnSts m_HOD_HandOnSts{E_HOD_HandOnSts::NONE};
    E_HOD_OneHand_Area m_HOD_OneHand_Area{E_HOD_OneHand_Area::NONE};
    E_HOD_OneHand_AreaValid m_HOD_OneHand_AreaValid{E_HOD_OneHand_AreaValid::INVALID};
    E_HOD_LeftArea_Sts m_HOD_LeftArea_Sts{E_HOD_LeftArea_Sts::NONE};
    E_HOD_LeftArea_StsVD m_HOD_LeftArea_StsVD{E_HOD_LeftArea_StsVD::INVALID};
    E_HOD_RightArea_Sts m_HOD_RightArea_Sts{E_HOD_RightArea_Sts::NONE};
    E_HOD_RightArea_StsVD m_HOD_RightArea_StsVD{E_HOD_RightArea_StsVD::INVALID};
    E_HOD_FC_SYSTEMRR m_HOD_FaultStatus{E_HOD_FC_SYSTEMRR::NOT_FAULT};
    E_SwitchSts m_HazardlightSts{E_SwitchSts::CLOSE};
    E_SwitchSts m_LeftTurnLampActiveSt{E_SwitchSts::CLOSE};
    E_SwitchSts m_RightTurnLampActiveSt{E_SwitchSts::CLOSE};
    E_LightFaults m_TrunLightFaultSts{E_LightFaults::NOT_FAULTS}; // change on update
    E_DoorStatus m_RLDoorSts{E_DoorStatus::CLOSE};
    E_DoorStatus m_RRDoorSts{E_DoorStatus::CLOSE};
    E_DoorStatus m_FLDoorSts{E_DoorStatus::CLOSE};
    E_DoorStatus m_FRDoorSts{E_DoorStatus::CLOSE};
    E_RearViewFoldSts m_RearViewFoldSts{E_RearViewFoldSts::INVALID};
    vfc::uint8_t m_FL_TPMS_PreVal{0u};
    vfc::uint8_t m_FR_TPMS_PreVal{0u};
    vfc::uint8_t m_RL_TPMS_PreVal{0u};
    vfc::uint8_t m_RR_TPMS_PreVal{0u};
    E_SwitchSts m_LowBeamSwitchSts{E_SwitchSts::CLOSE}; // change on update, keep last value
    E_SwitchSts m_HighBeamSwitchSts{E_SwitchSts::CLOSE}; // change on update, keep last value
    E_LightFaults m_LowBeamFaultSts{E_LightFaults::NOT_FAULTS}; // change on update, keep last value
    E_LightFaults m_HighBeamFaultSts{E_LightFaults::NOT_FAULTS}; // change on update, keep last value
    E_SwitchSts m_BrkLightSts{E_SwitchSts::CLOSE}; // change on update, keep last value
    E_LightFaults m_BrkLightFaultSts{E_LightFaults::NOT_FAULTS}; // change on update, keep last value
    E_FogSts m_FogSts{E_FogSts::NONE}; // change on update, keep last value
    E_WiperWipingSts m_FrontWiperWipingSts{E_WiperWipingSts::OFF}; // change on update, keep last value
    E_WiperWipingSts m_RearWiperWipingSts{E_WiperWipingSts::OFF}; // change on update, keep last value
    E_HazardButtonSwitchSts m_HazardButtonSwitchSts{E_HazardButtonSwitchSts::OFF};
    E_DrvrSeatOccupiedSts m_DrvrSeatOccupiedSts{E_DrvrSeatOccupiedSts::NOT_ACTIVE};  // change on update, keep last value
    E_SeatBeltFaultStatus m_SeatBeltFaultStatus{E_SeatBeltFaultStatus::NOT_FAULT}; // change on update, keep last value
    E_SeatBeltStatus m_SeatBeltStatus{E_SeatBeltStatus::INVALID};
    E_HoodStatus m_HoodStatus{E_HoodStatus::INIT};
    E_TPMS_WarnLampSts m_TPMS_WarnLampSts{E_TPMS_WarnLampSts::TPMS_WARNLAMP_OFF};
    E_BCM_ReturnCode m_Horn_BCM_ReturnCode{E_BCM_ReturnCode::UNRECEIVED};     // change on update R/R method
    E_BCM_ReturnCode m_BCM_LowBeamReturnCode{E_BCM_ReturnCode::UNRECEIVED};   // change on update R/R method
    E_TrunkStatus m_TrunkSts{E_TrunkStatus::CLOSE};
    E_PowerStatus m_PowerStatus{E_PowerStatus::OFF};
    E_RLSSt m_RLSSt{E_RLSSt::NORMAL_WIPING_RUN};
    E_RLSRainFallSt m_RLSRainFallSt{E_RLSRainFallSt::NO_RAIN};
    E_RLSRainFallInfo m_RLSRainFallInfo{E_RLSRainFallInfo::NO_RAIN};
    vfc::uint32_t m_AmbientLightBrightness{0u}; // unit: lux
};

} // namespace valin


#endif
