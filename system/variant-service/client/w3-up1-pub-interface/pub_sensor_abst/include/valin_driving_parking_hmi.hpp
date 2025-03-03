#ifndef VALIN_DRIVING_PARKING_HMI_HPP
#define VALIN_DRIVING_PARKING_HMI_HPP

#include "vfc/container/vfc_carray.hpp"
#include "vfc/container/vfc_fixedvector.hpp"
#include "vfc/core/vfc_types.hpp"


namespace valin
{
enum class E_SetMinus : vfc::uint8_t
{
    NOT_PRESSED = 0x0,
    PRESSED = 0x1
};

enum class E_SetPlus : vfc::uint8_t
{
    NOT_PRESSED = 0x0,
    PRESSED = 0x1
};

enum class E_TauGapMinus : vfc::uint8_t
{
    NOT_PRESSED = 0x0,
    PRESSED = 0x1
};

enum class E_TauGapPlus : vfc::uint8_t
{
    NOT_PRESSED = 0x0,
    PRESSED = 0x1
};

enum class E_RollerStepsErrorSts : vfc::uint8_t
{
    NO_ERROR = 0x0,
    ERROR = 0x1
};

enum class E_LeftRoller : vfc::uint8_t
{
    NOT_ACTION = 0x0,
    SCROLLUPSLOWLY = 0x1,
    SCROLLUPQUICKLY = 0x2,
    SCROLLDOWNSLOWLY = 0x3,
    SCROLLDOWNQUICKLY = 0x4,
    RESERVED1 = 0x5,
    RESERVED2 = 0x6,
    RESERVED3 = 0x7,
    RESERVED4 = 0x8,
    RESERVED5 = 0x9,
    RESERVED6 = 0xA,
    RESERVED7 = 0xB,
    RESERVED8 = 0xC,
    RESERVED9 = 0xD,
    RESERVED10 = 0xE,
    INVALID = 0xF
};

enum class E_LeftRollerMiddleKey : vfc::uint8_t
{
    NOT_ACTION = 0x0,
    PRESSED = 0x1,
    LONG_PRESSED = 0x2,
    STUCK = 0x3,
    RESERVED1 = 0x4,
    RESERVED2 = 0x5,
    RESERVED3 = 0x6,
    INVALID = 0x7
};

enum class E_Driver_enum_EyeOnRoad : vfc::uint8_t
{
    UNAVAILABLE = 0x0,
    EYES_ON_ROAD = 0x1,
    EYES_OFF_ROAD_DRIVING_TASK_RELATED_REGION = 0x2,
    EYES_OFF_ROAD_NON_DRIVING_TASK_RELATED_REGION = 0x3
};

enum class E_Driver_enum_GazeRegion : vfc::uint8_t
{
    UNKNOWN = 0x0,
    DRIVER_SIDE_OF_WINDSCREEN = 0x1,
    PASSENGER_SIDE_OF_WINDSCREEN = 0x2,
    LEFT_REAR_VIEW_MIRROR = 0x3,
    RIGHT_REAR_VIEW_MIRROR = 0x4,
    LEFT_SIDE_WINDOW = 0x5,
    RIGHT_SIDE_WINDOW = 0x6,
    CENTRAL_REAR_VIEW_MIRROR = 0x7,
    CENTRAL_DRIVERS_INSTRUMENT_CLUSTERSPEED_GAUGE = 0x8,
    OTHER = 0x9
};

enum class E_Driver_enum_DrowsinessLevel : vfc::uint8_t
{
    NOT_AVAILABLE = 0x0,
    UNKNOWN = 0x1,
    NOT_FATIGUE = 0x2,
    LOW_FATIUE = 0x3,
    MID_FATIUE = 0x4,
    HIGHLY_FATIGUE = 0x5,
    RESERVED1 = 0x6,
    RESERVED2 = 0x7
};

enum class E_Dms_enum_DriverPresence : vfc::uint8_t
{
    UNKNOWN = 0x0,
    NOT_PRESENT = 0x1,
    PRESENT = 0x2
};

enum class E_Driver_enum_AbnormalBehavior : vfc::uint8_t
{
    UNKNOWN = 0x0,
    NO_ABNORMAL_BEHAVIOR_DETECTED = 0x1,
    ABNORMAL_BEHAVIOR_DETECTED = 0x2
};

enum class E_Dms_enum_Status : vfc::uint8_t
{
    INIT = 0x0,
    OFF_STANDBY = 0x1,
    ACTIVE = 0x2,
    FAULT = 0x3,
    CAMERA_BLOCKED = 0x4
};

enum class E_ParkingFuncModReq : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    APA_ON = 0x1,
    RPA_ON = 0x2,
    HPA_ON = 0x3,
    VPA_ON = 0x4,
    MRA_ON = 0x5
};

enum class E_ApaOperationId : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    START_APA = 0x1,
    PAUSE_APA = 0x2,
    RESUME_APA = 0x3,
    QUIT_APA = 0x4,
    APA_HEAD_IN = 0x5,
    APA_BACK_IN = 0x6,
    ACTIVE_RPA = 0x7
};

enum class E_ApaModeReq : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    PARK_IN = 0x1,
    PULL_OUT = 0x2,
    FREE_PARK = 0x3
};

enum class E_ApaPocDirection : vfc::uint8_t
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

enum class E_HPAOperationId : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    SELECT_PATH = 0x1,
    START_HPA_CRUISING = 0x2,
    PAUSE_HPA = 0x3,
    RESUME_HPA = 0x4,
    QUIT_HPA = 0x5,
    START_APA_PARK_IN = 0x6,
    MAKE_WAY_CONFIRM = 0x7
};

enum class E_LearnOperationId : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    CREAT_PATH = 0x1,
    SET_END_POINT = 0x2,
    START_APA_PARK_IN = 0x3
};

enum class E_HPAUndoOperationID : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    CONFIRM_UNDO = 0x1,
    QUIT_UNDO = 0x2,
    START_UNDO = 0x3,
    CONTINUE_TRAINING = 0x4
};

enum class E_HPASlotSearchOperationID : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    REQUEST = 0x1
};

enum class E_VPAOperationId : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    START_VPA = 0x1,
    PAUSE_VPA = 0x2,
    RESUME_VPA = 0x3,
    FINISH_VPA = 0x4,
    CANCEL_VPA = 0x5
};

enum class E_VPASubModReq : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    PICKUP_MOD = 0x1,
    DROPOFF_MOD = 0x2,
    SELF_BUILD_MAP_MOD = 0x3
};

enum class E_MRAOperationId : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    START_MRA = 0x1,
    PAUSE_MRA = 0x2,
    RESUME_MRA = 0x3,
    CANCEL_MRA = 0x4
};

enum class ADASSVSSts : vfc::uint8_t
{
    NOT_ACTIVE = 0x0,
    ACTIVE = 0x1
};

enum class E_FreeSlotType : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    PARALLEL = 0x1,
    CROSS = 0x2,
    DIAGONAL = 0x3
};

struct ICC_strt_SlotPoint
{
    vfc::float32_t m_Point_X{0.f};
    vfc::float32_t m_Point_Y{0.f};

    ICC_strt_SlotPoint()
        : m_Point_X(0.f)
        , m_Point_Y(0.f)
    {
    }
};

enum class E_PathOperationId : vfc::uint8_t
{
    NO_REQUEST = 0x0,
    SAVE_PATH = 0x1,
    DELETE_PATH = 0x2,
    SHARE_PATH = 0x3
};

struct ICC_string_SetPathName
{
    vfc::char_t m_data[20]{};
};

enum class E_SetPathLabel : vfc::uint8_t
{
    NO_LABEL = 0x0,
    HOME = 0x1,
    OFFICE = 0x2
};

enum class E_SelectZoneType : vfc::uint8_t
{
    SLOT = 0x0,
    PICKUP_ZONE = 0x1,
    DROPOFF_ZONE = 0x2,
    POI_ZONE = 0x3
};

enum class E_SelectZoneFloor : vfc::uint8_t
{
    L1 = 0x0,
    L2 = 0x1
};

enum class E_ICAEnableBtnSts : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_FSRASpdSetMod : vfc::uint8_t
{
    MODE1_SHORT_PRESS_5 = 0x0,
    MODE2_SHORT_PRESS_1 = 0x1
};

enum class E_FSRACruiseSpdMod : vfc::uint8_t
{
    NONE = 0x0,
    CURRENT_SPEED_MODE = 0x1,
    SPEED_LIMIT_AUTO_MODE = 0x2,
    RESERVED = 0x3,
};

enum class E_FSRACruiseSpdOffsetMod : vfc::uint8_t
{
    FIXED = 0x0,
    PERCENT = 0x1
};

enum class E_ISLIWarnMod : vfc::uint8_t
{
    NONE = 0x0,
    DISPLAY_WARNING = 0x1,
    SOUND_AND_DISPLAY_WARNING = 0x2,
    OFF = 0x3
};


enum class E_FCWWarnDistance : vfc::uint8_t
{
    NONE = 0x0,
    CLOSE = 0x1,
    FAR = 0x2,
    NORMAL = 0x3
};

enum class E_FCWSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_AEBSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_LKSSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    WARNING = 0x1,
    WARNING_AND_INTERVENTION = 0x2,
    OFF = 0x3
};

enum class E_LDWWarnType : vfc::uint8_t
{
    NONE = 0x0,
    WARNING_ONLY = 0x1,
    WARNING_AND_VIBRATION = 0x2,
    OFF = 0x3
};

enum class E_ELKSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_BSDSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_DOWSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_RCWSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_FCTAWarnType : vfc::uint8_t
{
    OFF = 0x0,
    WARNING_ONLY = 0x1,
    WARNING_AND_BRAKE = 0x2,
    NONE = 0x3
};

enum class E_RCTAWarnType : vfc::uint8_t
{
    OFF = 0x0,
    WARNING_ONLY = 0x1,
    WARNING_AND_BRAKE = 0x2,
    NONE = 0x3
};

enum class E_ESASettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_AMAPSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_NOPEnableBtnSts : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_NOPLaneChangeStyle : vfc::uint8_t
{
    NONE = 0x0,
    BASIC = 0x1,
    NORMAL = 0x2,
    RADICAL = 0x3,
    CLOSE = 0x4
};

enum class E_NOPLaneChangeMod : vfc::uint8_t
{
    NONE = 0x0,
    AUTOMATIC_LANE_CHANGE = 0x1,
    DRIVER_CONFIRMED_LANE_CHANGE = 0x2
};

enum class E_NOPLaneChangeWarnType : vfc::uint8_t
{
    NONE = 0x0,
    WARNING_ONLY = 0x1,
    WARNING_AND_VIBRATION = 0x2,
    OFF = 0x3
};

enum class E_UNOPEnableBtnSts : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_HPASettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_VPASettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_APASettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_VoiceRemindSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x3
};

enum class E_DrivingVoiceRemindSettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x4
};

enum class E_NRASettingSt : vfc::uint8_t
{
    NONE = 0x0,
    ON = 0x1,
    OFF = 0x2,
    RESERVED = 0x4
};

enum class E_NavigationSts : vfc::uint8_t
{
    NORMAL = 0x0,
    GUIDE = 0x1,
    CRUISE = 0x2,
    PAUSE = 0x3,
    STOP = 0x4
};

enum class E_NaviRoadType : vfc::uint8_t
{
    ROADCLASS_NULL = 0x0,
    ROADCLASS_FREEWAY = 0x1,
    ROADCLASS_NATIONALROAD = 0x2,
    ROADCLASS_PROVINCEROAD = 0x3,
    ROADCLASS_COUNTYROAD = 0x4,
    ROADCLASS_RURALROAD = 0x5,
    ROADCLASS_INCOUNTYROAD = 0x6,
    ROADCLASS_CITYSPEEDWAY = 0x7,
    ROADCLASS_MAINROAD = 0x8,
    ROADCLASS_SECONDARYROAD = 0x9,
    ROADCLASS_COMMONROAD = 0xA,
    ROADCLASS_NONNAVIROAD = 0xB
};

enum class E_NaviCountryID : vfc::uint8_t
{
    NONE = 0x0,
    CHINA = 0x1,
    RESERVED1 = 0x2,
    RESERVED2 = 0x3
};

enum class E_SpeedLimitValue : vfc::uint8_t
{
    NO_DISPLAY = 0x0,
    CANCELLATION_SIGN = 0x1,
    SL5 = 0x2,
    SL10 = 0x3,
    SL15 = 0x4,
    SL20 = 0x5,
    SL25 = 0x6,
    SL30 = 0x7,
    SL35 = 0x8,
    SL40 = 0x9,
    SL45 = 0xA,
    SL50 = 0xB,
    SL55 = 0xC,
    SL60 = 0xD,
    SL65 = 0xE,
    SL70 = 0xF,
    SL75 = 0x10,
    SL80 = 0x11,
    SL85 = 0x12,
    SL90 = 0x13,
    SL95 = 0x14,
    SL100 = 0x15,
    SL105 = 0x16,
    SL110 = 0x17,
    SL115 = 0x18,
    SL120 = 0x19,
    SL125 = 0x1A,
    SL130 = 0x1B
};

enum class E_SpeedLimitUnit : vfc::uint8_t
{
    UNKNOWN = 0x0,
    KM_H = 0x1,
    MILES_H = 0x2,
    RESERVED = 0x3
};

struct ICC_strt_NaviIntervalCameraInfo
{
    E_SpeedLimitValue m_NavigationSpeedLimitValue{E_SpeedLimitValue::NO_DISPLAY};
    E_SpeedLimitUnit m_NavigationSpeedLimitUnit{E_SpeedLimitUnit::UNKNOWN};
    vfc::float32_t NavigationCameraDistanceEnd{0.0f};

    ICC_strt_NaviIntervalCameraInfo()
        : m_NavigationSpeedLimitValue(E_SpeedLimitValue::NO_DISPLAY)
        , m_NavigationSpeedLimitUnit(E_SpeedLimitUnit::UNKNOWN)
        , NavigationCameraDistanceEnd(0.0f)
    {
    }
};

struct ICC_strt_NaviCruiseFacilityInfo
{
    vfc::float32_t m_CameraDistance{0.0f};
    vfc::uint8_t m_CruiseFacilityType{0u};
    E_SpeedLimitValue m_CruiseSpeedLimitValue{E_SpeedLimitValue::NO_DISPLAY};
    E_SpeedLimitUnit m_CruiseSpeedLimitUnit{E_SpeedLimitUnit::UNKNOWN};

    ICC_strt_NaviCruiseFacilityInfo()
        : m_CameraDistance(0u)
        , m_CruiseFacilityType(0u)
        , m_CruiseSpeedLimitValue(E_SpeedLimitValue::NO_DISPLAY)
        , m_CruiseSpeedLimitUnit(E_SpeedLimitUnit::UNKNOWN)
    {
    }
};

enum class E_AomCommand : vfc::uint8_t
{
    DEFAULT = 0x00,
    NOP_TO_ICA = 0x01,
    ICA_TO_NOP = 0x02,
    RESERVE1 = 0x03,
    RESERVE2 = 0x04
};

enum class E_PDCZoneStatus : vfc::uint8_t
{
    MUTE = 0x0,
    CONTINUOUS0_30CM = 0x1,
    STATUS_4HZ_IN31_40CM = 0x2,
    STATUS_4HZ_IN41_60CM = 0x3,
    STATUS_2HZ_IN61_90CM = 0x4,
    STATUS_2HZ_IN91_120CM = 0x5,
    STATUS_1HZ_IN121_150CM = 0X6,
    RESERVED = 0X7
};

// enum class ICC_enum_SubCameraExtType : vfc::uint8_t
// {

// }

typedef vfc::uint8_t ICC_E_SubCameraExtType;
typedef vfc::float32_t ICC_val_Distance;

struct ICC_strt_NaviIntervalCameraInfo1
{
    ICC_E_SubCameraExtType m_NavigationSubCameraExtType = 0;
    ICC_val_Distance m_NavigationCameraDistance = 0.0;
};

struct ICC_arr_NaviCameraRes
{
    vfc::TFixedVector<ICC_strt_NaviIntervalCameraInfo1, 2> m_data;
};

enum class E_LaneSection : vfc::uint8_t
{
    LaneActionAhead = 0x0,
    LaneActionLeft = 0x1,
    LaneActionAheadLeft = 0x2,
    LaneActionRight = 0x3,
    LaneActionAheadRight = 0x4,
    LaneActionLUturn = 0x5,
    LaneActionLeftRight = 0x6,
    LaneActionAheadLeftRight = 0x7,
    LaneActionRUturn = 0x8,
    LaneActionAheadLUturn = 0x9,
    LaneActionAheadRUturn = 0xA,
    LaneActionLeftLUturn = 0xB,
    LaneActionRightRUturn = 0xC,
    Reserved1 = 0xD,
    Reserved2 = 0xE,
    Reserved3 = 0xF,
    LaneActionAheadLeftLUturn = 0x10,
    LaneActionRightLUturn = 0x11,
    LaneActionLeftRightLUturn = 0x12,
    LaneActionAheadRightLUturn = 0x13,
    LaneActionLeftRUturn = 0x14,
    LaneActionBus = 0x15,
    LaneActionEmpty = 0x16,
    LaneActionVariable = 0x17,
    LaneActionDedicated = 0x18,
    LaneActionTidal = 0x19,
    LaneActionNull = 0xFF
};

enum class E_ExtendLaneSection : vfc::uint8_t
{
    ExtenLaneActionNormal = 0x0,
    ExtenLaneActionLeft = 0x1,
    ExtenLaneActionRight = 0x2,
    ExtenLaneActionLeftNarrow = 0x1A,
    ExtenLaneActionRightNarrow = 0x1B,
    ExtenLaneActionRightNull = 0xFF
};
struct HmiSomeipRx
{
    E_SetMinus m_SetMinus{E_SetMinus::NOT_PRESSED};
    E_SetPlus m_SetPlus{E_SetPlus::NOT_PRESSED};
    E_TauGapMinus m_TauGapMinus{E_TauGapMinus::NOT_PRESSED};
    E_TauGapPlus m_TauGapPlus{E_TauGapPlus::NOT_PRESSED};
    E_RollerStepsErrorSts m_RollerStepsErrorSts{E_RollerStepsErrorSts::NO_ERROR};
    E_LeftRoller m_LeftRoller{E_LeftRoller::NOT_ACTION};
    E_LeftRollerMiddleKey m_LeftRollerMiddleKey{E_LeftRollerMiddleKey::NOT_ACTION};
    vfc::uint8_t m_LeRollrUpDwnAdjSteps{0u};
    vfc::float32_t m_Distance{0.f};
    vfc::uint32_t m_CurrentTimeYear{0u};
    vfc::uint8_t m_CurrentTimeMonth{0u};
    vfc::uint8_t m_CurrentTimeDay{0u};
    vfc::uint8_t m_CurrentTimeHour{0u};
    vfc::uint8_t m_CurrentTimeMinute{0u};
    vfc::uint8_t m_CurrentTimeSecond{0u};
    E_Driver_enum_EyeOnRoad m_EyesOnRoad{E_Driver_enum_EyeOnRoad::UNAVAILABLE};
    E_Driver_enum_GazeRegion m_GazeRegion{E_Driver_enum_GazeRegion::UNKNOWN};
    E_Driver_enum_DrowsinessLevel m_FatigueLevel{E_Driver_enum_DrowsinessLevel::NOT_AVAILABLE};
    E_Dms_enum_DriverPresence m_DriverPresence{E_Dms_enum_DriverPresence::UNKNOWN};
    E_Driver_enum_AbnormalBehavior m_DriverAbnormal{E_Driver_enum_AbnormalBehavior::UNKNOWN};
    E_Dms_enum_Status m_DmsStatus{E_Dms_enum_Status::INIT};
    E_ParkingFuncModReq m_ParkingFuncModReq{E_ParkingFuncModReq::NO_REQUEST};
    E_ApaOperationId m_APAOperationId{E_ApaOperationId::NO_REQUEST};
    E_ApaModeReq m_APAModeReq{E_ApaModeReq::NO_REQUEST};
    vfc::uint16_t m_APASelectSlotID{0u};
    E_ApaPocDirection m_APAPocDirection{E_ApaPocDirection::NONE};
    E_HPAOperationId m_HPAOperationId{E_HPAOperationId::NO_REQUEST};
    E_LearnOperationId m_HPALearnOperationId{E_LearnOperationId::NO_REQUEST};
    vfc::uint16_t m_SelectSlotId{0u};
    vfc::uint8_t m_SelectPathId{0u};
    E_HPAUndoOperationID m_HPAUndoOperationID{E_HPAUndoOperationID::NO_REQUEST};
    E_HPASlotSearchOperationID m_HPASlotSearchOperationID{E_HPASlotSearchOperationID::NO_REQUEST};
    E_VPAOperationId m_VPAOperationId{E_VPAOperationId::NO_REQUEST};
    E_VPASubModReq m_VPASubModReq{E_VPASubModReq::NO_REQUEST};
    E_MRAOperationId m_MRAOperationId{E_MRAOperationId::NO_REQUEST};
    ADASSVSSts m_SVSSts{ADASSVSSts::NOT_ACTIVE};
    E_FreeSlotType m_FreeSlotType{E_FreeSlotType::NO_REQUEST};
    ICC_strt_SlotPoint m_FreeSlotPoint0Top1{};
    ICC_strt_SlotPoint m_FreeSlotPoint1Top2{};
    ICC_strt_SlotPoint m_FreeSlotPoint2Bottom1{};
    ICC_strt_SlotPoint m_FreeSlotPoint3Bottom2{};
    E_PathOperationId m_PathOperationId{E_PathOperationId::NO_REQUEST};
    vfc::uint8_t m_PathId{0u};
    vfc::char_t m_SetPathName[20]{};
    E_SetPathLabel m_SetPathLabel{E_SetPathLabel::NO_LABEL};
    vfc::uint8_t m_SelectZoneID{0u};
    E_SelectZoneType m_SelectZoneType{E_SelectZoneType::SLOT};
    E_SelectZoneFloor m_SelectZoneFloor{E_SelectZoneFloor::L1};
    vfc::float32_t m_SelectZonePos_X{0.f};
    vfc::float32_t m_SelectZonePos_Y{0.f};
    E_ICAEnableBtnSts m_ICAEnableBtnSts{E_ICAEnableBtnSts::NONE};
    E_FSRASpdSetMod m_FSRASpdSetMod{E_FSRASpdSetMod::MODE1_SHORT_PRESS_5};
    E_FSRACruiseSpdMod m_FSRACruiseSpdMod{E_FSRACruiseSpdMod::NONE};
    E_FSRACruiseSpdOffsetMod m_FSRACruiseSpdOffsetMod{E_FSRACruiseSpdOffsetMod::FIXED};
    // Fixed offset speed, It's not enum type actually.
    // min:-10, max:10, unit:kph, 0x7F:INVALID, 0x7E:initial value
    vfc::int8_t m_FSRACruiseSpdOffsetSpd{0x7E};
    // Follow excel, It's not enum type actually.
    // min:-20, max:20, unit:%, 0x7F:INVALID, 0x7E:initial value
    vfc::int8_t m_FSRACruiseSpdOffsetPercent{0x7E};
    E_ISLIWarnMod m_ISLIWarnMod{E_ISLIWarnMod::NONE};
    E_FCWWarnDistance m_FCWWarnDistance{E_FCWWarnDistance::NONE};
    E_FCWSettingSt m_FCWEnableBtnSts{E_FCWSettingSt::NONE};
    E_AEBSettingSt m_AEBEnableBtnSts{E_AEBSettingSt::NONE};
    E_LKSSettingSt m_LKSSettingSt{E_LKSSettingSt::NONE};
    E_LDWWarnType m_LDWWarnType{E_LDWWarnType::NONE};
    E_ELKSettingSt m_ELKEnableBtnSts{E_ELKSettingSt::NONE};
    E_BSDSettingSt m_BSDEnableBtnSts{E_BSDSettingSt::NONE};
    E_DOWSettingSt m_DOWEnableBtnSts{E_DOWSettingSt::NONE};
    E_RCWSettingSt m_RCWEnableBtnSts{E_RCWSettingSt::NONE};
    E_FCTAWarnType m_FCTAWarnType{E_FCTAWarnType::NONE};
    E_RCTAWarnType m_RCTAWarnType{E_RCTAWarnType::NONE};
    E_ESASettingSt m_ESAEnableBtnSts{E_ESASettingSt::NONE};
    E_AMAPSettingSt m_AMAPEnableBtnSts{E_AMAPSettingSt::NONE};
    E_NOPEnableBtnSts m_NOPEnableBtnSts{E_NOPEnableBtnSts::NONE};
    E_NOPLaneChangeStyle m_NOPLaneChangeStyle{E_NOPLaneChangeStyle::NONE};
    E_NOPLaneChangeMod m_NOPLaneChangeMod{E_NOPLaneChangeMod::NONE};
    E_NOPLaneChangeWarnType m_NOPLaneChangeWarnType{E_NOPLaneChangeWarnType::NONE};
    E_UNOPEnableBtnSts m_UNOPEnableBtnSts{E_UNOPEnableBtnSts::NONE};
    E_HPASettingSt m_HPAEnableBtnSts{E_HPASettingSt::NONE};
    E_VPASettingSt m_VPAEnableBtnSts{E_VPASettingSt::NONE};
    E_APASettingSt m_APAEnableBtnSts{E_APASettingSt::NONE};
    E_VoiceRemindSettingSt m_VoiceRemindEnableBtnSts{E_VoiceRemindSettingSt::NONE};
    E_DrivingVoiceRemindSettingSt m_DrivingVoiceRemindEnableBtnSts{E_DrivingVoiceRemindSettingSt::NONE};
    E_NRASettingSt m_NRAEnableBtnSts{E_NRASettingSt::NONE};
    vfc::uint8_t m_Displayspeed{0u};
    E_NavigationSts m_NavigationSts{E_NavigationSts::NORMAL};
    E_NaviCountryID m_NavigationCountryID{E_NaviCountryID::NONE};
    E_NaviRoadType m_NavigationCurrenrtRoadType{E_NaviRoadType::ROADCLASS_NULL};
    vfc::float32_t m_NaviRampOutDistance{0.0f};
    vfc::TFixedVector<ICC_strt_NaviIntervalCameraInfo, 2> m_NaviIntervalCameraInfo{};
    ICC_arr_NaviCameraRes m_NaviCameraResult{};
    vfc::TFixedVector<ICC_strt_NaviCruiseFacilityInfo, 2> m_NaviCruiseFacilityInfo{};
    E_SpeedLimitValue m_NaviRoadSpeed{E_SpeedLimitValue::NO_DISPLAY};
    vfc::TFixedVector<E_LaneSection, 12> m_BackLane{};
    vfc::TFixedVector<E_LaneSection, 12> m_FrontLane{};
    vfc::TFixedVector<E_ExtendLaneSection, 12> m_BackExtendLane{};
    vfc::float32_t m_NaviToNextRoadDist{0.0f}; // distance to next road intersection
    E_AomCommand m_NOP2ICACommand{E_AomCommand::DEFAULT};
    E_PDCZoneStatus m_ROLZoneStatus{E_PDCZoneStatus::MUTE};
    E_PDCZoneStatus m_RMLZoneStatus{E_PDCZoneStatus::MUTE};
    E_PDCZoneStatus m_RMRZoneStatus{E_PDCZoneStatus::MUTE};
    E_PDCZoneStatus m_RORZoneStatus{E_PDCZoneStatus::MUTE};
    vfc::uint8_t m_ROLDistance{251u}; // 0-250 cm Invalid:255 No object:251
    vfc::uint8_t m_RMLDistance{251u}; // 0-250 cm Invalid:255 No object:251
    vfc::uint8_t m_RMRDistance{251u}; // 0-250 cm Invalid:255 No object:251
    vfc::uint8_t m_RORDistance{251u}; // 0-250 cm Invalid:255 No object:251
};
} // namespace valin
#endif
