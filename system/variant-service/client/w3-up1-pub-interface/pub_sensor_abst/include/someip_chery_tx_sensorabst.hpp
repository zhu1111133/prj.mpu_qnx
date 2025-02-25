#ifndef SOMEIP_CHERY_TX_SENSORABST_HPP
#define SOMEIP_CHERY_TX_SENSORABST_HPP

#include "vfc/core/vfc_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"
#include "vfc/container/vfc_carray.hpp"
#include "vfc/core/vfc_siunits_convenienttypes.hpp"


namespace valout
{
    // 0x01: Horn
    typedef vfc::uint8_t HornReq_target;

    enum class HornReq_Cmd : vfc::uint8_t
    {
        ALL_OFF = 0x0,
        ALL_ON = 0x1,
        FLASH = 0x2
    };

    typedef vfc::uint16_t HornReq_Ontime;

    typedef vfc::uint16_t HornReq_Offtime;

    typedef vfc::uint8_t HornReq_Cycle;

    // 0x00: no interval
    typedef vfc::uint8_t HornReq_Interval;

    typedef vfc::uint8_t HornReq_Priority;

    enum class HornReq_Source : vfc::uint8_t
    {
        INVALID = 0x0,
        HORN_SWITCH = 0x1,
        REMOTE_CONTROL_CAR_SEARCH_PROMPT = 0x2,
        TBOX_SEARCH_PROMPT = 0x3,
        REMOTE_CONTROL_WINDOW_UP_NOT_CLOSED_ALARM = 0x4,
        DEFENSE_REMINDER = 0x5,
        DEFENSIVE_FAILURE_PROMPT = 0x6,
        ANTI_THEFT_ALARM_PROMPT = 0x6,
        REMOTE_CAR_SEARCH_PROMPT = 0x8
    };

    enum class LowBeamReq_target : vfc::uint8_t
    {
        NONE = 0x00,
        LEFT = 0x01,
        RIGHT = 0x02,
        BOTH = 0x03
    };

    enum class LowBeamReq_Cmd : vfc::uint8_t
    {
        OFF = 0x00,
        ON = 0x01
    };

    typedef vfc::uint8_t LowBeamReq_Priority;

    enum class LowBeamReq_Source : vfc::uint8_t
    {
        INVALID = 0x0,
        LOW_BEAM_SCENE = 0x1,
        REST_MODE = 0x2,
        VIEWING_MODE = 0x3
    };

    struct HornReq_S
    {
        HornReq_target m_target{0};
        HornReq_Cmd m_Cmd{HornReq_Cmd::ALL_OFF};
        HornReq_Ontime m_Ontime{0};
        HornReq_Offtime m_Offtime{0};
        HornReq_Cycle m_Cycle{0};
        HornReq_Interval m_Interval{0};
        HornReq_Priority m_Priority{0};
        HornReq_Source m_Source{HornReq_Source::INVALID};

        HornReq_S()
            : m_target(0)
            , m_Cmd(HornReq_Cmd::ALL_OFF)
            , m_Ontime(0)
            , m_Offtime(0)
            , m_Cycle(0)
            , m_Interval(0)
            , m_Priority(0)
            , m_Source(HornReq_Source::INVALID)
        {}
    };



    struct LowBeamReq_S
    {
        LowBeamReq_target m_target{LowBeamReq_target::NONE};
        LowBeamReq_Cmd m_Cmd{LowBeamReq_Cmd::OFF};
        LowBeamReq_Priority m_Priority{0};
        LowBeamReq_Source m_Source{LowBeamReq_Source::INVALID};

        LowBeamReq_S()
            : m_target(LowBeamReq_target::NONE)
            , m_Cmd(LowBeamReq_Cmd::OFF)
            , m_Priority(0)
            , m_Source(LowBeamReq_Source::INVALID)
        {}
    };


    typedef vfc::uint8_t DataUint8;

    typedef vfc::uint8_t Gen_val_ID;

    enum class ADAS_enum_DynamicObjectType : vfc::uint8_t
    {
        Unknow = 0x0,
        Pedestrian = 0x1,
        Cyclist = 0x2,
        Car = 0x3,
        Truck = 0x4,
        Bus = 0x5,
        Motorcycle = 0x6,
        Bicycle = 0x7,
        SUV = 0x8,
        Large_truck = 0x9,
        Tricycle = 0xA,
        Reserved = 0xB,
        Other_vehicle = 0xC
    };


    enum class ADAS_enum_LightStatus : vfc::uint8_t
    {
        Na = 0x0,
        Turnleft = 0x1,
        Turnright = 0x2,
        DoubleFlash = 0x3,
        Brake = 0x4,
        Reverse = 0x5
    };

    typedef vfc::float32_t Gen_val_Coordinate_X;
    typedef vfc::float32_t Gen_val_Coordinate_Y;
    typedef vfc::float32_t Gen_val_Coordinate_Z;

    typedef vfc::float32_t Gen_val_Yaw;
    typedef vfc::float32_t Gen_val_Pitch;
    typedef vfc::float32_t Gen_val_Roll;
    typedef vfc::uint16_t Gen_val_Length;
    typedef vfc::uint16_t Gen_val_Width;
    typedef vfc::uint16_t Gen_val_Height;
    typedef vfc::float32_t ADAS_val_vehicleSpd;
    typedef vfc::uint32_t ADAS_val_timestampSec;
    typedef vfc::uint64_t ADAS_val_timestampnSec;
    typedef vfc::int8_t ADAS_val_laneID;
    typedef vfc::uint8_t Gen_val_unit8;


    enum class ADAS_enum_ObjectColor : vfc::uint8_t
    {
        None = 0x0,
        Grey = 0x1,
        Green = 0x2,
        Yellow = 0x3,
        Red = 0x4,
        Darkgrey = 0x5
    };

    struct ADAS_strt_DynamicObject
    {
        Gen_val_ID m_objectId{0u};
        ADAS_enum_DynamicObjectType m_objectType{ADAS_enum_DynamicObjectType::Unknow};
        ADAS_enum_LightStatus m_lightStatus{ADAS_enum_LightStatus::Na};
        Gen_val_Coordinate_X m_objectPoseX{0.f};
        Gen_val_Coordinate_Y m_objectPoseY{0.f};
        Gen_val_Yaw m_objectYaw{0.f};
        ADAS_enum_ObjectColor m_objectColor{ADAS_enum_ObjectColor::None};
        ADAS_val_vehicleSpd m_objectVelocityX{0.f};
        ADAS_val_vehicleSpd m_objectVelocityY{0.f};
        ADAS_val_timestampnSec m_timestampnSec{0u};
        ADAS_val_laneID m_laneID{0};

        ADAS_strt_DynamicObject()
            : m_objectId(0u)
            , m_objectType(ADAS_enum_DynamicObjectType::Unknow)
            , m_lightStatus(ADAS_enum_LightStatus::Na)
            , m_objectPoseX(0.f)
            , m_objectPoseY(0.f)
            , m_objectYaw(0.f)
            , m_objectColor(ADAS_enum_ObjectColor::None)
            , m_objectVelocityX(0.f)
            , m_objectVelocityY(0.f)
            , m_timestampnSec(0u)
            , m_laneID(static_cast<ADAS_val_laneID>(0))
        {}
    };

    struct ADAS_arr_DynamicObjects
    {
        vfc::TFixedVector<ADAS_strt_DynamicObject, 42> m_data;
    };

    enum class ADAS_enum_StaticObjectType : vfc::uint8_t
    {
        Unknow = 0x0,
        Traffic_cone = 0x1,
        Water_horse = 0x2,
        Triangle_sign = 0x3,
        Parking_barrier = 0x4,
        Speed_bump = 0x5,
        Ground_lock = 0x6,
        Square_post = 0x7,
        Round_post = 0x8,
        Pole = 0x9
    };

    struct ADAS_strt_StaticObject
    {
        Gen_val_ID m_objectId{0u};
        ADAS_enum_StaticObjectType m_objectType{ADAS_enum_StaticObjectType::Unknow};
        Gen_val_Coordinate_X m_objectPoseX{0.f};
        Gen_val_Coordinate_Y m_objectPoseY{0.f};
        Gen_val_Yaw m_objectYaw{0.f};
        Gen_val_Length m_objectLength{0u};
        Gen_val_Width m_objecWidth{0u};
        ADAS_val_timestampnSec m_timestampnSec{0u};
        ADAS_val_laneID m_laneID{0};

        ADAS_strt_StaticObject()
            : m_objectId(0u)
            , m_objectType(ADAS_enum_StaticObjectType::Unknow)
            , m_objectPoseX(0.f)
            , m_objectPoseY(0.f)
            , m_objectYaw(0.f)
            , m_objectLength(0u)
            , m_objecWidth(0u)
            , m_timestampnSec(0u)
            , m_laneID(static_cast<ADAS_val_laneID>(0))
        {}
    };

    struct ADAS_arr_StaticObjects
    {
        vfc::TFixedVector<ADAS_strt_StaticObject, 42> m_data;
    };

    enum class ADAS_enum_LinePositionIndex : vfc::uint8_t
    {
        Left_Line = 0x0,
        Right_Line = 0x1,
        Left_Left_Line = 0x2,
        Right_Right_Line = 0x3,
        Left_Left_Left_Line = 0x4,
        Right_Right_Right_Line = 0x5,
        Left_Left_Left_Left_Line = 0x6,
        Right_Right_Right_Right_Line = 0x7,
        Invalid = 0xFF
    };

    enum class ADAS_enum_LineColor : vfc::uint8_t
    {
        None = 0x0,
        Gray = 0x1,
        White = 0x2,
        Green = 0x3,
        Yellow = 0x4,
        Red = 0x5,
        Blue = 0x6,
        Reserved = 0x7
    };

    enum class ADAS_enum_LineType : vfc::uint8_t
    {
        Unknow = 0x0,
        SingleSolid = 0x1,
        SingleDashed = 0x2,
        DoubleDashedSolid = 0x3,
        DoubleSolidDashed = 0x4,
        DoubleDashedDashed = 0x5,
        DoubleSolidSolid = 0x6,
        LeftRoadEdge = 0x7,
        RightRoadEdge = 0x8
    };

    typedef vfc::float32_t ADAS_val_LineEquation_C0;

    typedef vfc::float32_t ADAS_val_LineEquation_C1;

    typedef vfc::float32_t ADAS_val_LineEquation_C2;

    typedef vfc::float32_t ADAS_val_LineEquation_C3;

    typedef vfc::float32_t Gen_val_float32;


    struct ADAS_strt_LaneLine
    {
        ADAS_enum_LinePositionIndex m_lineIndex{ADAS_enum_LinePositionIndex::Invalid};
        Gen_val_ID m_lineId{0u};
        ADAS_enum_LineColor m_lineColor{ADAS_enum_LineColor::None};
        ADAS_enum_LineType m_lineType{ADAS_enum_LineType::Unknow};
        ADAS_val_LineEquation_C0 m_lineEquation_C0{0.f};
        ADAS_val_LineEquation_C1 m_lineEquation_C1{0.f};
        ADAS_val_LineEquation_C2 m_lineEquation_C2{0.f};
        ADAS_val_LineEquation_C3 m_lineEquation_C3{0.f};
        Gen_val_float32 m_laneLineWidth{0.f};
        Gen_val_Coordinate_X m_lineStart_X{0.f};
        Gen_val_Coordinate_Y m_lineStart_Y{0.f};
        Gen_val_Coordinate_X m_lineEnd_X{0.f};
        Gen_val_Coordinate_Y m_lineEnd_Y{0.f};

        ADAS_strt_LaneLine()
            : m_lineIndex(ADAS_enum_LinePositionIndex::Invalid)
            , m_lineId(0u)
            , m_lineColor(ADAS_enum_LineColor::None)
            , m_lineType(ADAS_enum_LineType::Unknow)
            , m_lineEquation_C0(0.f)
            , m_lineEquation_C1(0.f)
            , m_lineEquation_C2(0.f)
            , m_lineEquation_C3(0.f)
            , m_laneLineWidth(0.f)
            , m_lineStart_X(0.f)
            , m_lineStart_Y(0.f)
            , m_lineEnd_X(0.f)
            , m_lineEnd_Y(0.f)
        {}
    };

    struct ADAS_arr_LaneLineData
    {
        vfc::TFixedVector<ADAS_strt_LaneLine, 8> m_data;
    };

    enum class ADAS_enum_TSRSt : vfc::uint8_t
    {
        OFF = 0x0,
        ON = 0x1,
        Failure = 0x2
    };

    enum class ADAS_enum_TrafficSignType : vfc::uint8_t
    {
        None = 0x0,
        No_overtaking = 0x1,
        End_of_no_overtaking = 0x2,
        Prohibiting_turning_left = 0x3,
        Prohibiting_turning_Right = 0x4,
        Prohibiting_U_turning = 0x5,
        No_Entry = 0x6,
        No_passing = 0x7,
        Prohibiting_motor_vehicle_entering = 0x8,
        Prohibiting_Standing_and_parking = 0x9,
        Prohibiting_long_parking = 0xA,
        Stop_sign = 0xB,
        Yield_sign = 0xC,
        Motorway_start = 0xD,
        Motorway_end = 0xE,
        Reseverd = 0xF
    };

    struct ADAS_strt_TrafficSign
    {
        ADAS_enum_TSRSt m_TSRSt{ADAS_enum_TSRSt::OFF};
        Gen_val_ID m_TrafficSignId{0u};
        ADAS_enum_TrafficSignType m_TrafficSignType{ADAS_enum_TrafficSignType::None};
        Gen_val_Coordinate_X m_TrafficSignPosX{0.f};
        Gen_val_Coordinate_Y m_TrafficSignPosY{0.f};
        Gen_val_Coordinate_Z m_TrafficSignPosZ{0.f};

        ADAS_strt_TrafficSign()
            : m_TSRSt(ADAS_enum_TSRSt::OFF)
            , m_TrafficSignId(0u)
            , m_TrafficSignType(ADAS_enum_TrafficSignType::None)
            , m_TrafficSignPosX(0.f)
            , m_TrafficSignPosY(0.f)
            , m_TrafficSignPosZ(0.f)
        {}
    };

    enum class ADAS_enum_ISLISt : vfc::uint8_t
    {
        OFF = 0x0,
        ON = 0x1,
        Failure = 0x2
    };

    enum class ADAS_enum_ISLISpeedLimitSign : vfc::uint8_t
    {
        No_display = 0x0,
        Cancellation_sign = 0x1,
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
        SL130 = 0x1B,
        SL135 = 0x1C,
        SL140 = 0x1D,
        SL145 = 0x1E,
        SL150 = 0x1F,
        SL155 = 0x20,
        SL160 = 0x21,
        SL165 = 0x22,
        SL170 = 0x23,
        SL175 = 0x24,
        SL180 = 0x25,
        SL185 = 0x26,
        SL190 = 0x27,
        SL195 = 0x28,
        SL200 = 0x29
    };

    enum class ADAS_enum_ISLISpeedLimitUnit : vfc::uint8_t
    {
        Unknown = 0x0,
        Km_h = 0x1,
        Miles_h = 0x2,
        Reserved = 0x3
    };

    enum class ADAS_enum_ISLIOverSpeedWarn : vfc::uint8_t
    {
        No_warning = 0x0,
        Waning1 = 0x1,
        Waning2 = 0x2,
        Waning3 = 0x3
    };

    enum class ADAS_enum_ISLIWarningMod : vfc::uint8_t
    {
        OFF = 0x0,
        Display_warning = 0x1,
        Sound_display_warning = 0x2
    };

    enum class ADAS_enum_ISLISpdLimType : vfc::uint8_t
    {
        No_Conditional = 0x0,
        Conditional_Unconfirmed = 0x1,
        Reserved1 = 0x2,
        Reserved2 = 0x3
    };

    typedef vfc::uint8_t ADAS_val_SpdLimitAbsOffset;

    typedef vfc::int8_t ADAS_val_SpdLimitRelOffset;

    struct ADAS_strt_ISLIInfo
    {
        ADAS_enum_ISLISt m_ISLISt{ADAS_enum_ISLISt::OFF};
        ADAS_enum_ISLISpeedLimitSign m_ISLISpeedLimitSign{ADAS_enum_ISLISpeedLimitSign::No_display};
        ADAS_enum_ISLISpeedLimitUnit m_ISLISpeedLimitUnit{ADAS_enum_ISLISpeedLimitUnit::Unknown};
        ADAS_enum_ISLIOverSpeedWarn m_ISLIOverSpeedWarn{ADAS_enum_ISLIOverSpeedWarn::No_warning};
        ADAS_enum_ISLIWarningMod m_ISLIWarningModFb{ADAS_enum_ISLIWarningMod::OFF};
        ADAS_enum_ISLISpdLimType m_ISLISpdLimType{ADAS_enum_ISLISpdLimType::No_Conditional};
        ADAS_val_SpdLimitAbsOffset m_ISLICruiseSpdAbsOffsetFb{0u};
        ADAS_val_SpdLimitRelOffset m_ISLICruiseSpdRelOffsetFb{0u};//[-20 20]

        ADAS_strt_ISLIInfo()
            : m_ISLISt(ADAS_enum_ISLISt::OFF)
            , m_ISLISpeedLimitSign(ADAS_enum_ISLISpeedLimitSign::No_display)
            , m_ISLISpeedLimitUnit(ADAS_enum_ISLISpeedLimitUnit::Unknown)
            , m_ISLIOverSpeedWarn(ADAS_enum_ISLIOverSpeedWarn::No_warning)
            , m_ISLIWarningModFb(ADAS_enum_ISLIWarningMod::OFF)
            , m_ISLISpdLimType(ADAS_enum_ISLISpdLimType::No_Conditional)
            , m_ISLICruiseSpdAbsOffsetFb(0u)
            , m_ISLICruiseSpdRelOffsetFb(static_cast<ADAS_val_SpdLimitRelOffset>(0))
        {}
    };

    enum class ADAS_enum_ACCSts : vfc::uint8_t
    {
        Off = 0x0,
        Passive = 0x1,
        Standby = 0x2,
        Active_Control = 0x3,
        Brake_Only = 0x4,
        Override = 0x5,
        Stand_Wait = 0x6,
        Failure = 0x7,
        Stand_Active = 0X8
    };

    enum class ADAS_enum_AutoResumeNotifier : vfc::uint8_t
    {
        None = 0x0,
        Resume_Notifier = 0x1
    };

    typedef vfc::uint8_t ADAS_val_SetSpd;

    enum class ADAS_enum_SetSpdUnit : vfc::uint8_t
    {
        Km_h = 0x0,
        Mile_h = 0x1
    };

    enum class ADAS_enum_TimeGapSet : vfc::uint8_t
    {
        None = 0x0,
        Time_Gap1 = 0x1,
        Time_Gap2 = 0x2,
        Time_Gap3 = 0x3,
        Time_Gap4 = 0x4,
        Time_Gap5 = 0x5
    };

    enum class ADAS_enum_LongiTakeOverReq : vfc::uint8_t
    {
        No_Request = 0x0,
        Request = 0x1
    };

    enum class ADAS_enum_GoNotifier : vfc::uint8_t
    {
        None = 0x0,
        Go_Notifier = 0x1,
        Go_Visual_Notifier = 0x2,
        Handson_visual_warning = 0x3,
        Handson_and_DMS_warning = 0x4,
        Press_gas_reminder = 0x5
    };

    enum class ADAS_enum_ACCTextMessage : vfc::uint8_t
    {
        No_Display = 0x0,
        ACC_Activated = 0x1,
        ACC_Cannot_Be_Activated = 0x2,
        ACC_Cancelled = 0x3,
        ACC_failure = 0x4,
        Weather_abnormal = 0x5,
        Driver_Override = 0x6,
        Active_Decelerate = 0x7,
        Cruise_speed_can_not_be_added = 0X8,
        ACC_abort_and_take_over_request = 0x9,
        Maximum_decelerate_to_ahead_speed_sign = 0xA,
        System_add_timegap_to_front_big_vehicle = 0xB,
        Cut_in_reminder = 0xC,
        Large_curve_remider = 0xD,
        Auto_drive_off_reminder = 0xE
    };

    enum class ADAS_enum_ACCQuitReason : vfc::uint8_t
    {
        None = 0x0,
        Bad_Weather = 0x1,
        Large_curve = 0x2,
        Reserved1 = 0x3,
        Reserved2 = 0x4,
        Reserved3 = 0x5,
        Reserved4 = 0x6,
        Reserved5 = 0x7
    };

    enum class ADAS_enum_FSRACruiseSpdModFb : vfc::uint8_t
    {
        Current_speed_mode = 0x0,
        ISLI_mode = 0x1
    };

    enum class ADAS_enum_FSRACruiseSpdOffsetModFb : vfc::uint8_t
    {
        Fixed = 0x0,
        Percent = 0x1
    };

    typedef vfc::int8_t ADAS_val_FSRACruiseSpdOffsetSpdFb;
    typedef vfc::int8_t ADAS_val_FSRACruiseSpdOffsetPercentFb;

    enum class ADAS_enum_ACCholdSts : vfc::uint8_t
    {
        Not_active = 0x0,
        Active = 0x1
    };

    enum class ADAS_enum_FSRASpdSetMod : vfc::uint8_t
    {
        Mode1_Short_press_5 = 0x0,
        Mode2_Short_press__1 = 0x1
    };

    enum class ADAS_enum_FDMSt : vfc::uint8_t
    {
        ON = 0x0,
        Off = 0x1,
        Failure = 0x2,
        Reserved = 0x3
    };


    enum class ADAS_enum_CruiseAccelerateSts: vfc::uint8_t
    {
        None = 0x0,
        Accelerating = 0x1,
        Decelerating =0x2
    };

    struct ADAS_strt_ACCInfo
    {
        ADAS_enum_ACCSts m_ACCSts{ADAS_enum_ACCSts::Off};
        ADAS_enum_AutoResumeNotifier m_AutoResumeNotifier{ADAS_enum_AutoResumeNotifier::None};
        ADAS_val_SetSpd m_SetSpeed{0u};
        ADAS_enum_SetSpdUnit m_SetSpeedUnit{ADAS_enum_SetSpdUnit::Km_h};
        ADAS_enum_TimeGapSet m_TimeGapSet{ADAS_enum_TimeGapSet::None};
        ADAS_enum_LongiTakeOverReq m_LongitudinalTakeOverRequest{ADAS_enum_LongiTakeOverReq::No_Request};
        ADAS_enum_GoNotifier m_ACCGoNotifier{ADAS_enum_GoNotifier::None};
        ADAS_enum_ACCTextMessage m_ACCTextMessage{ADAS_enum_ACCTextMessage::No_Display};
        ADAS_enum_ACCQuitReason m_ACCQuitReason{ADAS_enum_ACCQuitReason::None};
        ADAS_enum_FSRACruiseSpdModFb m_FSRACruiseSpdModFb{ADAS_enum_FSRACruiseSpdModFb::Current_speed_mode};
        ADAS_enum_FSRACruiseSpdOffsetModFb m_FSRACruiseSpdOffsetModFb{ADAS_enum_FSRACruiseSpdOffsetModFb::Fixed};
        ADAS_val_FSRACruiseSpdOffsetSpdFb m_SetACCSetSpdOffset{0};
        ADAS_val_FSRACruiseSpdOffsetPercentFb m_SetACCSetSpdPercOffset{0};
        ADAS_enum_ACCholdSts m_ACCholdSts{ADAS_enum_ACCholdSts::Not_active};
        ADAS_enum_FSRASpdSetMod m_FSRASpdSetMod{ADAS_enum_FSRASpdSetMod::Mode1_Short_press_5};
        ADAS_enum_FDMSt m_FDMSt{ADAS_enum_FDMSt::ON};
        Gen_val_unit8 m_FDMDist{0u};
        ADAS_enum_CruiseAccelerateSts m_CruiseAccelerateSts{ADAS_enum_CruiseAccelerateSts::None};

        ADAS_strt_ACCInfo()
            : m_ACCSts(ADAS_enum_ACCSts::Off)
            , m_AutoResumeNotifier(ADAS_enum_AutoResumeNotifier::None)
            , m_SetSpeed(0u)
            , m_SetSpeedUnit(ADAS_enum_SetSpdUnit::Km_h)
            , m_TimeGapSet(ADAS_enum_TimeGapSet::None)
            , m_LongitudinalTakeOverRequest(ADAS_enum_LongiTakeOverReq::No_Request)
            , m_ACCGoNotifier(ADAS_enum_GoNotifier::None)
            , m_ACCTextMessage(ADAS_enum_ACCTextMessage::No_Display)
            , m_ACCQuitReason(ADAS_enum_ACCQuitReason::None)
            , m_FSRACruiseSpdModFb(ADAS_enum_FSRACruiseSpdModFb::Current_speed_mode)
            , m_FSRACruiseSpdOffsetModFb(ADAS_enum_FSRACruiseSpdOffsetModFb::Fixed)
            , m_SetACCSetSpdOffset(static_cast<ADAS_val_FSRACruiseSpdOffsetSpdFb>(0))
            , m_SetACCSetSpdPercOffset(static_cast<ADAS_val_FSRACruiseSpdOffsetPercentFb>(0))
            , m_ACCholdSts(ADAS_enum_ACCholdSts::Not_active)
            , m_FSRASpdSetMod(ADAS_enum_FSRASpdSetMod::Mode1_Short_press_5)
            , m_FDMSt(ADAS_enum_FDMSt::ON)
            , m_FDMDist(0u)
            , m_CruiseAccelerateSts(ADAS_enum_CruiseAccelerateSts::None)
        {}
    };

    enum class ADAS_enum_ALCSts : vfc::uint8_t
    {
        Off = 0x0,
        Inhibited = 0x1,
        Enable = 0x2,
        Wait = 0x3,
        Lane_changing = 0x4,
        Lane_changed = 0x5,
        Abort = 0x6,
        Retreating = 0x7,
        Retreated = 0x8,
        Lane_Change_Prepare = 0x9,
        Lane_Change_Longitudinal_Matching = 0xA,
        Failure = 0xB
    };

    enum class ADAS_enum_ALCDirIndicator : vfc::uint8_t
    {
        None = 0x0,
        Left = 0x1,
        Right = 0x2
    };

    enum class ADAS_enum_ALCAbortReason : vfc::uint8_t
    {
        No_abort = 0x0,
        Inner_line_not_dash = 0x1,
        Outter_line_not_detected = 0x2,
        Road_curvature_over_range = 0x3,
        Target_lane_block = 0x4,
        Speed_over_range = 0x5,
        Driver_override_steering_wheel = 0x6,
        Driver_pull_off_indicator = 0x7,
        Driver_turn_on_hazard_lamp = 0x8,
        Driver_turn_ILC_off = 0x9,
        Exceed_wait_working = 0xA,
        ICA_not_working = 0xB,
        System_fail = 0xC,
        Threat_too_high = 0xD,
        Reserved = 0xE
    };

    enum class ADAS_enum_ALCSoundWarn : vfc::uint8_t
    {
        No_warning = 0x0,
        Abort_warning = 0x1,
        Active_warning = 0x2,
        Cancel_warning = 0x3,
        TOR_warning = 0x4
    };

    enum class ADAS_enum_ALCTextInfo : vfc::uint8_t
    {
        No_dispaly = 0x0,
        Lane_changing_cancel = 0x1,
        ALC_cant_be_activated = 0x2,
        Lane_changing_finished = 0x3
    };

    enum class ADAS_enum_ALCTakeOverRequest : vfc::uint8_t
    {
        No_Request = 0x0,
        Request = 0x1
    };

    enum class ADAS_enum_LCPermitSt : vfc::uint8_t
    {
        Permit = 0x0,
        Not_permit = 0x1
    };

    struct ADAS_strt_ALCInfo
    {
        ADAS_enum_ALCSts m_ALCStatus{ADAS_enum_ALCSts::Off};
        ADAS_enum_ALCDirIndicator m_ALCDirIndicator{ADAS_enum_ALCDirIndicator::None};
        ADAS_enum_ALCAbortReason m_ALCAbortReason{ADAS_enum_ALCAbortReason::No_abort};
        ADAS_enum_ALCSoundWarn m_ALCSoundWarn{ADAS_enum_ALCSoundWarn::No_warning};
        ADAS_enum_ALCTextInfo m_ALCTextInfomation{ADAS_enum_ALCTextInfo::No_dispaly};
        ADAS_enum_ALCTakeOverRequest m_ALCTakeOverRequest{ADAS_enum_ALCTakeOverRequest::No_Request};
        ADAS_enum_LCPermitSt m_ALCPermitSt{ADAS_enum_LCPermitSt::Permit};

        ADAS_strt_ALCInfo()
            : m_ALCStatus(ADAS_enum_ALCSts::Off)
            , m_ALCDirIndicator(ADAS_enum_ALCDirIndicator::None)
            , m_ALCAbortReason(ADAS_enum_ALCAbortReason::No_abort)
            , m_ALCSoundWarn(ADAS_enum_ALCSoundWarn::No_warning)
            , m_ALCTextInfomation(ADAS_enum_ALCTextInfo::No_dispaly)
            , m_ALCTakeOverRequest(ADAS_enum_ALCTakeOverRequest::No_Request)
            , m_ALCPermitSt(ADAS_enum_LCPermitSt::Permit)
        {}
    };

    enum class ADAS_enum_ICASts : vfc::uint8_t
    {
        Off = 0x0,
        Passive = 0x1,
        Stanby = 0x2,
        Active = 0x3,
        Failure = 0x4,
        Suspend = 0x5,
        SafeStop = 0x6
    };

    enum class ADAS_enum_ICATextInfo : vfc::uint8_t
    {
        No_dispaly = 0x0,
        TJAICA_Activated = 0x1,
        TJAICA_Cannot_Be_Activated = 0x2,
        TJAICA_Cancelled = 0x3,
        TJAICA_failure = 0x4,
        TJAICA_Suspend = 0x5,
        TJAICA_resumed = 0x6,
        TJAICA_degrade_to_ACC = 0x7,
        Handsoff_punishment  = 0x8,
        Uncentered = 0x9,
        Too_large_curve = 0xA,
        Abnormal_tire_pressure = 0xB,
        camera_block = 0xC,
        Intersection_Deceleration = 0xD,
        Brake_Stop = 0xE,
        Traffic_Light_Warning = 0xF,
        Green_Light_Drive_Off = 0x10,
        Turn_Manual_Driving = 0x11,
        Unknown_Turntype_Warning = 0x12,
        Reserved1 = 0x13,
        Reserved2 = 0x14,
        Reserved3 = 0x15,
        Reserved4 = 0x16

    };

    enum class ADAS_enum_ICAQuitReason : vfc::uint8_t
    {
        None = 0x0,
        Bad_Weather = 0x1,
        Large_curve = 0x2,
        ODD_not_meet = 0x3,
        Reserved1 = 0x4,
        Reserved2 = 0x5,
        Reserved3 = 0x6,
        Reserved4 = 0x7

    };


    enum class ADAS_enum_ICASenarioReminder : vfc::uint8_t
    {
        No_dispaly = 0x0,
        Accident_Vehilce = 0x1,
        Obstacle_ahead = 0x2,
        Y_type_intersection_in_front = 0x3
    };

    struct ADAS_strt_ICAInfo
    {
        ADAS_enum_ICASts m_ICASts{ADAS_enum_ICASts::Off};
        ADAS_enum_ICATextInfo m_ICATextInfo{ADAS_enum_ICATextInfo::No_dispaly};
        ADAS_enum_ICAQuitReason m_ICAQuitReason{ADAS_enum_ICAQuitReason::None};
        ADAS_enum_ICASenarioReminder m_ICASenarioReminder{ADAS_enum_ICASenarioReminder::No_dispaly};

        ADAS_strt_ICAInfo()
            : m_ICASts(ADAS_enum_ICASts::Off)
            , m_ICATextInfo(ADAS_enum_ICATextInfo::No_dispaly)
            , m_ICAQuitReason(ADAS_enum_ICAQuitReason::None)
            , m_ICASenarioReminder(ADAS_enum_ICASenarioReminder::No_dispaly)
        {}
    };

    enum class ADAS_enum_iLOASts : vfc::uint8_t
    {
        Off =  0x0,
        Stanby =  0x1,
        Evasioning =  0x2,
        Retreat =  0x3,
        Evasion_finished =  0x4
    };

    enum class ADAS_enum_iLOAActdirection : vfc::uint8_t
    {
        Not_active =  0x0,
        Left =  0x1,
        Right =  0x2
    };

    enum class ADAS_enum_iLOATextInfo : vfc::uint8_t
    {
        None = 0x0,
        Evading_oversized_vehicle = 0x1,
        Avoiding_obstacles = 0x2
    };

    struct ADAS_strt_IntelligentEvasionInfo
    {
        ADAS_enum_iLOASts m_iLOASts{ADAS_enum_iLOASts::Off};
        ADAS_enum_iLOAActdirection m_iLOAActdirection{ADAS_enum_iLOAActdirection::Not_active};
        ADAS_enum_iLOATextInfo m_iLOATextInfo{ADAS_enum_iLOATextInfo::None};

        ADAS_strt_IntelligentEvasionInfo()
            : m_iLOASts(ADAS_enum_iLOASts::Off)
            , m_iLOAActdirection(ADAS_enum_iLOAActdirection::Not_active)
            , m_iLOATextInfo(ADAS_enum_iLOATextInfo::None)
        {}
    };

    enum class ADAS_enum_HNOPSts : vfc::uint8_t
    {
        Off = 0x0,
        Passive = 0x1,
        Ready = 0x2,
        Active_control = 0x3,
        Longitudinal_Suspend = 0x4,
        TOR = 0x5,
        Safe_stop = 0x6,
        Failure = 0x7,
        Lateral_Suspend = 0x8
    };

    enum class ADAS_enum_NOPLaneChangeMod : vfc::uint8_t
    {
        No_action = 0x0,
        Driver_Confirmed_lane_change = 0x1,
        Automatic_Lane_Change = 0x2
    };

    enum class ADAS_enum_NOPLaneChangeStyle : vfc::uint8_t
    {
        No_action = 0x0,
        Basic = 0x1,
        Normal = 0x2,
        Radical = 0x3
    };

    enum class ADAS_enum_NOPLaneChangeInfo : vfc::uint8_t
    {
        None = 0x0,
        PrePare_ALC_Left = 0x1,
        PrePare_ALC_Right = 0x2,
        Ongoing_ALC_Left = 0x3,
        Ongoing_ALC_Right = 0x4,
        Cancel_ALC = 0x5,
        Request_Driver_LC_Left = 0x6,
        Request_Driver_LC_Right = 0x7,
        LC_finished = 0x8,
        Request_Driver_LC = 0x9,
        LC_Left_not_available = 0xA,
        LC_Right_not_available = 0xB,
        Lane_Merge_left = 0xC,
        Lane_Merge_right = 0xD,
        Lane_Split_left = 0xE,
        Lane_Split_right = 0xF,
    };

    enum class ADAS_enum_SafeStopReminder : vfc::uint8_t
    {
        None = 0x0,
        SafeStopActivatedInCurrentIgnition = 0x1
    };

    enum class ADAS_enum_LeaveFastLaneSts : vfc::uint8_t
    {
        On = 0x0,
        Off = 0x1
    };

    enum class ADAS_enum_NOPQuitReason : vfc::uint8_t
    {
        None = 0x0,
        Driver_condition_not_meet = 0x1,
        Driver_Intervention = 0x2,
        Vehicle_condition_not_meet = 0x3,
        System_Failure = 0x4,
        Other_Function_Active = 0x5,
        ODD_not_meet = 0x6,
        Camera_Dirty = 0x7,
        Collosion = 0x8,
        Navigation_not_meet = 0x9,
        External_ECU_Failure = 0xA,
        Bad_Weather = 0xB,
        Large_curve = 0xC
    };

    enum class ADAS_enum_NOPALCReqDriverConf : vfc::uint8_t
    {
        None = 0x0,
        Navigation_LC_request = 0x1,
        Overtaking_LC_request = 0x2,
        Evasion_LC_request = 0x3,
        High_efficiency_LC_request = 0x4,
        Construction_LC_request = 0x5,
        Lane_block_LC_request = 0x6,
        LC_request_conf = 0x7
    };

    enum class ADAS_enum_DegradeReminder : vfc::uint8_t
    {
        No = 0x0,
        NOP_degrade_to_ICA_Reminder = 0x1,
        NOP_degrade_to_ACC_Reminder = 0x2,
        HNOP_To_UNOP = 0x3,
        UNOP_To_HNOP = 0x4,
        ICA_upgrade_to_HNOP = 0x5,
        ICA_upgrade_to_UNOP = 0x6
    };

    enum class ADAS_enum_NOPLaneChangeReason : vfc::uint8_t
    {
        None = 0x0,
        Driver_command = 0x1,
        Preceeding_vehicle_slow = 0x2,
        Construction_zone = 0x3,
        Obstacle = 0x4,
        Drive_out_of_overtaking_Lane = 0x5,
        Evasion_cone = 0X6,
        Navigation = 0x7,
        Fault_reminder = 0x8,
        Lane_block = 0x9,
        Enter_mainroad = 0xA,
        Enter_ramp = 0xB,
        Avoid_rightmost_ramp_entrance = 0xC,
        Traffic_jam_ahead = 0xD,
        High_efficiency = 0xE
    };

    enum class ADAS_enum_HNOPScenariosReminder : vfc::uint8_t
    {
        None = 0x0,
        Static_Obstacle = 0x1,
        Ready_to_pass_through_large_curvature = 0x2,
        Oversized_Vehicle_One_Side = 0x3,
        Toll_Station = 0x4,
        Accident_Vehilce = 0x5,
        Narrow_Lane = 0x6,
        Caution_Cone = 0x7,
        Bad_weather = 0x8,
        Caution_Overtaking_Vehicle = 0x9,
        Caution_crossing_tunnel = 0xA,
        Caution_front_car_too_close = 0xB,
        Intelligent_following_large_vehicle = 0xC
    };

    enum class ADAS_enum_NOPStReminder : vfc::uint8_t
    {
        None = 0x0,
        Reach_the_route_end = 0x1,
        Activated_Reminder = 0x2,
        Pre_cancel_Reminder_I = 0x3,
        Pre_cancel_Reminder_II = 0x4,
        Pre_cancel_Reminder_III = 0x5,
        Pre_cancel_Reminder_IV = 0x6,
        Dropped_out = 0x7,
        Fault_reminder = 0x8,
        ReRoute_Success = 0x9,
        Pre_cancel_Reminder_V = 0xA,
        Available_Reminder = 0xB,
        Reserved1 = 0xC,
        Reserved2 = 0xD,
        Reserved3 = 0xE
    };

    enum class ADAS_enum_Confidencelevel : vfc::uint8_t
    {
        Off = 0x0,
        Low_confidence = 0x1,
        High_confidence = 0x2
    };

    enum class ADAS_enum_NOPLaneChangeWarnType : vfc::uint8_t
    {
        Off = 0x0,
        Buzzing = 0x1,
        Vibration = 0x2,
        Buzzing_and_vibration = 0x3
    };

    struct ADAS_strt_TrajectoryPoint
    {
        Gen_val_Coordinate_X m_Coordinate_X{0.f};
        Gen_val_Coordinate_Y m_Coordinate_Y{0.f};

        ADAS_strt_TrajectoryPoint()
            : m_Coordinate_X(0.f)
            , m_Coordinate_Y(0.f)
        {}
    };

    struct ADAS_arr_TrajectoryPoint
    {
        vfc::TCArray<ADAS_strt_TrajectoryPoint, 64> m_data{};

    };

    struct ADAS_strt_HNOPfunctionInfo
    {
        ADAS_enum_HNOPSts m_HNOPSts{ADAS_enum_HNOPSts::Off};
        ADAS_enum_NOPLaneChangeMod m_NOPLaneChangeMod{ADAS_enum_NOPLaneChangeMod::No_action};
        ADAS_enum_NOPLaneChangeStyle m_NOPLaneChangeStyle{ADAS_enum_NOPLaneChangeStyle::No_action};
        ADAS_enum_NOPLaneChangeInfo m_NOPLaneChangeInfo{ADAS_enum_NOPLaneChangeInfo::None};
        ADAS_enum_SafeStopReminder m_SafeStopReminder{ADAS_enum_SafeStopReminder::None};
        ADAS_enum_NOPQuitReason m_NOPQuitReason{ADAS_enum_NOPQuitReason::None};
        ADAS_enum_NOPALCReqDriverConf m_NOPALCReqDriverConf{ADAS_enum_NOPALCReqDriverConf::None};
        ADAS_enum_DegradeReminder m_NOPDegradeReminder{ADAS_enum_DegradeReminder::No};
        ADAS_enum_NOPStReminder m_NOPStReminder{ADAS_enum_NOPStReminder::None};
        ADAS_enum_NOPLaneChangeReason m_NOPLaneChangeReason{ADAS_enum_NOPLaneChangeReason::None};
        ADAS_enum_HNOPScenariosReminder m_HNOPScenariosReminder{ADAS_enum_HNOPScenariosReminder::None};
        ADAS_enum_Confidencelevel m_Confidencelevel{ADAS_enum_Confidencelevel::Off};
        ADAS_arr_TrajectoryPoint m_TrajectoryPoint;
        ADAS_enum_LeaveFastLaneSts m_LeaveFastLaneSts{ADAS_enum_LeaveFastLaneSts::On};
        ADAS_enum_NOPLaneChangeWarnType m_NOPLaneChangeWarnTypeFb{ADAS_enum_NOPLaneChangeWarnType::Off};
        ADAS_enum_LCPermitSt m_NOPLCPermitSt{ADAS_enum_LCPermitSt::Permit};

        ADAS_strt_HNOPfunctionInfo()
            : m_HNOPSts(ADAS_enum_HNOPSts::Off)
            , m_NOPLaneChangeMod(ADAS_enum_NOPLaneChangeMod::No_action)
            , m_NOPLaneChangeStyle(ADAS_enum_NOPLaneChangeStyle::No_action)
            , m_NOPLaneChangeInfo(ADAS_enum_NOPLaneChangeInfo::None)
            , m_SafeStopReminder(ADAS_enum_SafeStopReminder::None)
            , m_NOPQuitReason(ADAS_enum_NOPQuitReason::None)
            , m_NOPALCReqDriverConf(ADAS_enum_NOPALCReqDriverConf::None)
            , m_NOPDegradeReminder(ADAS_enum_DegradeReminder::No)
            , m_NOPStReminder(ADAS_enum_NOPStReminder::None)
            , m_NOPLaneChangeReason(ADAS_enum_NOPLaneChangeReason::None)
            , m_HNOPScenariosReminder(ADAS_enum_HNOPScenariosReminder::None)
            , m_Confidencelevel(ADAS_enum_Confidencelevel::Off)
            , m_TrajectoryPoint()
            , m_LeaveFastLaneSts(ADAS_enum_LeaveFastLaneSts::On)
            , m_NOPLaneChangeWarnTypeFb(ADAS_enum_NOPLaneChangeWarnType::Off)
            , m_NOPLCPermitSt(ADAS_enum_LCPermitSt::Permit)
        {}
    };

    enum class Gen_enum_OnOffSts : vfc::uint8_t
    {
        Off = 0x0,
        On = 0x1,
        Failure = 0x2
    };
    enum class ADAS_enum_UNOPSts : vfc::uint8_t
    {
        Off = 0x0,
        Passive = 0x1,
        Ready = 0x2,
        Active_control = 0x3,
        Longitudinal_Suspend = 0x4,
        TOR = 0x5,
        Safe_stop = 0x6,
        Failure = 0x7,
        Lateral_Suspend = 0x8
    };
    enum class ADAS_enum_IntersectionDriBehavior : vfc::uint8_t
    {
        None = 0x0,
        Left_turn = 0x1,
        Straight = 0x2,
        Right_turn = 0x3,
        U_turn = 0x4
    };
    enum class ADAS_enum_SidePassConfirmReq : vfc::uint8_t
    {
        No_Request = 0x0,
        Request = 0x1
    };
    enum class ADAS_enum_SidePassSt : vfc::uint8_t
    {
        None = 0x0,
        In_lane_nudge_ready = 0x1,
        In_lane_nudge_ongoing = 0x2,
        In_lane_nudge_end = 0x3,
        In_lane_nudge_aborted = 0x4,
        Overtake_ready = 0x5,
        Overtake_ongoing = 0x6,
        Overtake_end = 0x7,
        Overtake_aborted = 0x8,
        Opposite_overtake_ready = 0x9,
        Opposite_overtake_ongoing = 0xA,
        Opposite_overtake_end = 0xB,
        Opposite_overtake_aborted = 0xC
    };
    enum class ADAS_enum_UNOPScenariosReminder : vfc::uint8_t
    {
        None = 0x0,
        Tunnel = 0x1,
        Intersection = 0x2,
        Construnction_Zone = 0x3,
        Toll_Station = 0x4,
        Narrow_Lane = 0x5,
        Road_Slope = 0x6,
        Static_Obstacles = 0x7,
        VRU = 0x8,
        CrossWalk = 0x9,
        Motorcycle = 0xA,
        Heavy_traffic = 0xB,
        Roundabout_intersection = 0xC,
        School_Zone_in_front = 0xD,
        Poor_weather_condition = 0xE,
        Fobbiden_stop_area_in_front = 0xF,
        Vehicles_with_long_tail_object = 0x10,
        Oversized_Vehicle_One_Side = 0x11,
        Moving_vehicle_partially_occupy_ego_lane = 0x12,
        Reversible_lane_warning = 0x13,
        Variable_lane_warning = 0x14
    };

    typedef vfc::uint8_t ADAS_val_TrafficLightCountdownNumber;

    enum class ADAS_enum_TrafficLightType : vfc::uint8_t
    {
        None = 0x0,
        Left_turn = 0x1,
        Straight = 0x2,
        Right_turn = 0x3,
        U_turn = 0x4
    };

    enum class ADAS_enum_TrafficLightColor : vfc::uint8_t
    {
        None = 0x0,
        Green = 0x1,
        Green_Flashing_Reserved = 0x2,
        Yellow = 0x3,
        Yellow_Flashing = 0x4,
        Red = 0x5,
        Red_Flashing = 0x6,
        Unknown = 0x7
    };

    struct ADAS_strt_TrafficLight
    {
        Gen_val_ID m_trafficLightId{0u};
        ADAS_enum_TrafficLightType m_trafficLightType{ADAS_enum_TrafficLightType::None};
        ADAS_enum_TrafficLightColor m_trafficLightColor{ADAS_enum_TrafficLightColor::None};
        ADAS_val_TrafficLightCountdownNumber m_remainingTime{0u};
        Gen_val_Coordinate_X m_TrafficLightPosX{0.f};
        Gen_val_Coordinate_Y m_TrafficLightPosY{0.f};
        Gen_val_Coordinate_Z m_TrafficLightPosZ{0.f};

        ADAS_strt_TrafficLight()
            : m_trafficLightId(0u)
            , m_trafficLightType(ADAS_enum_TrafficLightType::None)
            , m_trafficLightColor(ADAS_enum_TrafficLightColor::None)
            , m_remainingTime(0u)
            , m_TrafficLightPosX(0.f)
            , m_TrafficLightPosY(0.f)
            , m_TrafficLightPosZ(0.f)
        {}
    };

    struct ADAS_arr_TrafficLight
    {
        vfc::TFixedVector<ADAS_strt_TrafficLight, 10> m_data;
    };
    struct ADAS_strt_UNOPfunctionInfo
    {
        ADAS_enum_UNOPSts m_UNOPSts{ADAS_enum_UNOPSts::Off};
        ADAS_enum_SidePassConfirmReq m_SidePassConfirmReq{ADAS_enum_SidePassConfirmReq::No_Request};
        ADAS_enum_SidePassSt m_SidePassSt{ADAS_enum_SidePassSt::None};
        ADAS_enum_IntersectionDriBehavior m_IntersectionDriBehavior{ADAS_enum_IntersectionDriBehavior::None};
        ADAS_enum_UNOPScenariosReminder m_UNOPScenariosReminder{ADAS_enum_UNOPScenariosReminder::None};
        ADAS_arr_TrafficLight m_UrbanTrafficLight;
        Gen_enum_OnOffSts m_TLRFcnSts{Gen_enum_OnOffSts::Off};

        ADAS_strt_UNOPfunctionInfo()
            : m_UNOPSts(ADAS_enum_UNOPSts::Off)
            , m_SidePassConfirmReq(ADAS_enum_SidePassConfirmReq::No_Request)
            , m_SidePassSt(ADAS_enum_SidePassSt::None)
            , m_IntersectionDriBehavior(ADAS_enum_IntersectionDriBehavior::None)
            , m_UNOPScenariosReminder(ADAS_enum_UNOPScenariosReminder::None)
            , m_UrbanTrafficLight()
            , m_TLRFcnSts(Gen_enum_OnOffSts::Off)
        {}
    };

    enum class ADAS_enum_DriverHandsoffWarning : vfc::uint8_t
    {
        None = 0x0,
        Warning_1_for_stage1 = 0x1,
        Warning_2_for_stage2 = 0x2,
        Warning_3_for_stage3_TOR = 0x3,
        Warning_4_for_stage4_Punishment = 0x4,
        Cannot_brake_stop = 0x5
    };

    enum class ADAS_enum_DMSWarning : vfc::uint8_t
    {
        None = 0x0,
        Warning_1_for_stage1 = 0x1,
        Warning_2_for_stage2 = 0x2,
        TOR_for_stage3 = 0x3
    };

    enum class ADAS_enum_HandsOnReq : vfc::uint8_t
    {
        No_request = 0x0,
        Request = 0x1
    };
    enum class ADAS_enum_TORlevelRequest : vfc::uint8_t
    {
        None = 0x0,
        Soft_TOR_request = 0x1,
        Urgent_TOR_request = 0x2
    };

    struct ADAS_strt_HodDmsInfo
    {
        ADAS_enum_DriverHandsoffWarning m_DriverhandsoffWarning{ADAS_enum_DriverHandsoffWarning::None};
        ADAS_enum_DMSWarning m_DMSWarning{ADAS_enum_DMSWarning::None};
        ADAS_enum_HandsOnReq m_HandsOnReq{ADAS_enum_HandsOnReq::No_request};
        ADAS_enum_TORlevelRequest m_TORlevelRequest{ADAS_enum_TORlevelRequest::None};

        ADAS_strt_HodDmsInfo()
            : m_DriverhandsoffWarning(ADAS_enum_DriverHandsoffWarning::None)
            , m_DMSWarning(ADAS_enum_DMSWarning::None)
            , m_HandsOnReq(ADAS_enum_HandsOnReq::No_request)
            , m_TORlevelRequest(ADAS_enum_TORlevelRequest::None)
        {}
    };

    enum class ADAS_enum_LDWWarnType : vfc::uint8_t
    {
        Off = 0x0,
        Warning_only = 0x1,
        Warning_and_vibration = 0x2
    };

    enum class ADAS_enum_LKSSts : vfc::uint8_t
    {
        OFF = 0x0,
        Standby = 0x1,
        Active = 0x2,
        Failure = 0x3,
        Passive = 0x4,
        Reserved1 = 0x5,
        Inhibited = 0x6,
        Reserved2 = 0x7
    };

    enum class ADAS_enum_LKSMod : vfc::uint8_t
    {
        Off = 0x0,
        Warning = 0x1,
        Warning_intervention = 0x2,
        Reserved = 0x3
    };

    enum class ADAS_enum_ELKSts : vfc::uint8_t
    {
        OFF = 0x0,
        Standby = 0x1,
        Active = 0x2,
        Failure = 0x3,
        Passive = 0x4,
        Reserved1 = 0x5,
        Inhibited = 0x6,
        Reserved2 = 0x7
    };

    enum class ADAS_enum_LKSLeftTrackingSt : vfc::uint8_t
    {
        Inactive = 0x0,
        Lane_Tracking = 0x1,
        Intervention = 0x2,
        Warning = 0x3
    };

    enum class ADAS_enum_LKSRightTrackingSt : vfc::uint8_t
    {
        Inactive = 0x0,
        Lane_Tracking = 0x1,
        Intervention = 0x2,
        Warning = 0x3
    };

    enum class ADAS_enum_LKSTakeoverReq : vfc::uint8_t
    {
        Inactive = 0x0,
        Active = 0x1
    };

    enum class ADAS_enum_ELKLeftActiveSt : vfc::uint8_t
    {
        No_warning = 0x0,
        Tracking = 0x1,
        Intervention = 0x2
    };

    enum class ADAS_enum_ELKRightActiveSt : vfc::uint8_t
    {
        No_warning = 0x0,
        Tracking = 0x1,
        Intervention = 0x2
    };

    struct ADAS_strt_LSSInfo
    {
        ADAS_enum_LKSSts m_LKSSts{ADAS_enum_LKSSts::OFF};
        ADAS_enum_LKSMod m_LKSMod{ADAS_enum_LKSMod::Off};
        ADAS_enum_ELKSts m_ELKSts{ADAS_enum_ELKSts::OFF};
        ADAS_enum_LKSLeftTrackingSt m_LKSLeftTrackingSt{ADAS_enum_LKSLeftTrackingSt::Inactive};
        ADAS_enum_LKSRightTrackingSt m_LKSRightTrackingSt{ADAS_enum_LKSRightTrackingSt::Inactive};
        ADAS_enum_ELKLeftActiveSt m_ELKLeftActiveSt{ADAS_enum_ELKLeftActiveSt::No_warning};
        ADAS_enum_ELKRightActiveSt m_ELKRightActiveSt{ADAS_enum_ELKRightActiveSt::No_warning};

        ADAS_strt_LSSInfo()
            : m_LKSSts(ADAS_enum_LKSSts::OFF)
            , m_LKSMod(ADAS_enum_LKSMod::Off)
            , m_ELKSts(ADAS_enum_ELKSts::OFF)
            , m_LKSLeftTrackingSt(ADAS_enum_LKSLeftTrackingSt::Inactive)
            , m_LKSRightTrackingSt(ADAS_enum_LKSRightTrackingSt::Inactive)
            , m_ELKLeftActiveSt(ADAS_enum_ELKLeftActiveSt::No_warning)
            , m_ELKRightActiveSt(ADAS_enum_ELKRightActiveSt::No_warning)
        {}
    };

    enum class ADAS_enum_ESSSts : vfc::uint8_t
    {
        OFF = 0x0,
        Standby = 0x1,
        Active = 0x2,
        Failure = 0x3,
        Passive = 0x4
    };

    enum class ADAS_enum_ESSDirection : vfc::uint8_t
    {
        Not_active = 0x0,
        Left = 0x1,
        Right = 0x2
    };

    enum class ADAS_enum_AESSts : vfc::uint8_t
    {
        OFF = 0x0,
        Standby = 0x1,
        Active = 0x2,
        Failure = 0x3,
        Passive = 0x4
    };

    enum class ADAS_enum_AESDirection : vfc::uint8_t
    {
        Not_active = 0x0,
        Left = 0x1,
        Right = 0x2
    };

    struct ADAS_strt_ESSInfo
    {
        ADAS_enum_ESSSts m_ESSSts{ADAS_enum_ESSSts::OFF};
        ADAS_enum_ESSDirection m_ESSDirection{ADAS_enum_ESSDirection::Not_active};
        ADAS_enum_AESSts m_AESSts{ADAS_enum_AESSts::OFF};
        ADAS_enum_AESDirection m_AESDirection{ADAS_enum_AESDirection::Not_active};

        ADAS_strt_ESSInfo()
            : m_ESSSts(ADAS_enum_ESSSts::OFF)
            , m_ESSDirection(ADAS_enum_ESSDirection::Not_active)
            , m_AESSts(ADAS_enum_AESSts::OFF)
            , m_AESDirection(ADAS_enum_AESDirection::Not_active)
        {}
    };

    enum class ADAS_enum_DAISts : vfc::uint8_t
    {
        On = 0x0,
        Off = 0x1,
        Failure = 0x2
    };

    enum class ADAS_enum_DAIReminder : vfc::uint8_t
    {
        None = 0x0,
        Drive_Off = 0x1
    };

    struct ADAS_strt_DAIInfo
    {
        ADAS_enum_DAISts m_DAISts{ADAS_enum_DAISts::On};
        ADAS_enum_DAIReminder m_DAIReminder{ADAS_enum_DAIReminder::None};

        ADAS_strt_DAIInfo()
            : m_DAISts(ADAS_enum_DAISts::On)
            , m_DAIReminder(ADAS_enum_DAIReminder::None)
        {}
    };

    enum class ADAS_enum_NRAQuitReason : vfc::uint8_t
    {
        None = 0x0,
        Lane_merge = 0x1,
        Lane_split = 0x2
    };

    enum class ADAS_enum_NRAPreScanSts : vfc::uint8_t
    {
        None = 0x0,
        Pre_scan_can_pass_through = 0x1,
        Pre_scan_can_not_pass_through = 0x2
    };

    enum class ADAS_enum_NarrowRoadAssistSts : vfc::uint8_t
    {
        Off = 0x0,
        Passive = 0x1,
        Standby = 0x2,
        Active = 0x3,
        Failure = 0x4
    };

    enum class ADAS_enum_NarrowRoadAssistTextInfo : vfc::uint8_t
    {
        None = 0x0,
        Route_can_pass_through = 0x1,
        Passing_through_narrow_road = 0x2,
        Failed_passing_through_to_confirm = 0x3,
        Quit_Passing_through_narrow_road = 0x4,
        Cannot_pass_through_narrow_road = 0x5
    };

    struct ADAS_struct_NRAInfo
    {
        ADAS_enum_NarrowRoadAssistSts m_NarrowRoadAssistSts{ADAS_enum_NarrowRoadAssistSts::Off};
        ADAS_arr_TrajectoryPoint m_NRATrajectoryPoint;
        ADAS_enum_NarrowRoadAssistTextInfo m_NarrowRoadAssistTextInfo{ADAS_enum_NarrowRoadAssistTextInfo::None};
        ADAS_enum_NRAQuitReason m_NRAQuitReason{ADAS_enum_NRAQuitReason::None};
        ADAS_enum_NRAPreScanSts m_NRAPreScanSts{ADAS_enum_NRAPreScanSts::None};

        ADAS_struct_NRAInfo()
            : m_NarrowRoadAssistSts(ADAS_enum_NarrowRoadAssistSts::Off)
            , m_NRATrajectoryPoint()
            , m_NarrowRoadAssistTextInfo(ADAS_enum_NarrowRoadAssistTextInfo::None)
            , m_NRAQuitReason(ADAS_enum_NRAQuitReason::None)
            , m_NRAPreScanSts(ADAS_enum_NRAPreScanSts::None)
        {}
    };

    enum class ADAS_enum_ParkingActiveSubFuncSt : vfc::uint8_t
    {
        No_Request = 0x0,
        APA_on = 0x1,
        RPA_on = 0x2,
        HPA_on = 0x3,
        VPA_on = 0x4,
        MRA_on = 0x5
    };

    enum class ADAS_enum_ParkingQuitInd : vfc::uint8_t
    {
        No_Request = 0x0,
        Req_Quit_Timing_overflow = 0x1,
        Req_Quit_Move_times_overflow = 0x2,
        Req_Quit_Recover_Interrupt_Times_Overflow = 0x3,
        Req_Quit_Trajectory = 0x4,
        Req_Quit_Space_limit = 0x5,
        Req_Quit_Speed_high = 0x6,
        Req_Quit_Gas_pedal = 0x7,
        Req_Quit_ACC = 0x8,
        Req_Quit_TJA = 0x9,
        Req_Quit_Seat_belt_unbuckle = 0xA,
        Req_Quit_Driver_Doorall_Doors = 0xB,
        Req_Quit_Luggage_Door_Open = 0xC,
        Req_Quit_Surround_View = 0xD,
        Req_Quit_Terminate_Button_Pressed = 0xE,
        Req_Quit_Gear_Interventiondriver_intervention = 0xF,
        Req_Quit_Gear_Interrupt_wrong_gear_position = 0x10,
        Req_Quit_EPB_Apply = 0x11,
        Req_Quit_Vehicle_Block = 0x12,
        Req_Quit_External_ECU_actvie = 0x13,
        Req_Quit_Steering_Wheel_Intervention_reserved = 0x14,
        Req_Quit_Path_Deviation = 0x15,
        Req_Quit_Other_Reason = 0x16,
        Req_Quit_Phone_Disconnected = 0x17,
        Req_Quit_Phone_LowBattey = 0x18,
        Req_Quit_No_POC_Slot_Avaliable = 0x19,
        Req_Quit_Unsafe_Behavior = 0x1A,
        Req_Quit_Door_Lock = 0x1B,
        Req_Quit_Remote_device = 0x1C,
        Req_Quit_Engine_Front_Door_Open = 0x1D,
        Req_Quit_Function_Safety = 0x1E,
        Req_Quit_Internal_components_abnormal = 0x1F,
        Req_Quit_Backward_move_long = 0x20,
        Req_Quit_Corresponding_remind_timeout = 0x21,
        Req_Quit_Training_process_overflow = 0x22,
        Req_Quit_Path_upload_timeout = 0x23,
        Req_Quit_Still_moving_in_recovery_stages = 0x24,
        Req_Quit_Limited_Sensors = 0x25,
        Req_Quit_Limitation_PER_Fusion_Map = 0x26,
        Req_Quit_Charge_plug_connected = 0x27,
        Req_Quit_Folded_Mirror = 0x28,
        Req_Quit_Path_Long_Over = 0x29,
        Req_Quit_Slope_Over_limit = 0x2A,
        Req_Quit_Pitch_Over_limit = 0x2B,
        Req_Quit_Not_allow_Area = 0x2C,
        Req_Quit_LOC_Unavilable = 0x2D,
        Req_Quit_FreeSpace_Limit = 0x2E,
        Req_Quit_Passager_Door = 0x2F,
        Req_Quit_No_Avalible_Slot = 0x30,
        Req_Quit_Response_Timeout = 0x31
    };

    enum class ADAS_enum_ParkingVoiceRemind : vfc::uint8_t
    {
        No_Request = 0x0,
        Req_Stop = 0x1,
        Req_Press_Brake_pedal_And_press_Start_Button = 0x2,
        Req_Parking_start_guidance = 0x3,
        Req_Apa_Rear_Space_limit = 0x4,
        Req_Apa_Pause = 0x5,
        Req_Apa_Resume = 0x6,
        Req_Apa_Quit_And_TOR = 0x7,
        Req_Apa_Completed = 0x8,
        Reserved1 = 0x9,
        Reserved2 = 0xA,
        Reserved3 = 0xB,
        Reserved4 = 0xC,
        Reserved5 = 0xD,
        Reserved6 = 0xE,
        Reserved7 = 0xF,
        Req_Strat_Path_Trainning = 0x10,
        Req_Slow_speed = 0x11,
        Req_Training_length_remain_limit_100m = 0x12,
        Req_Path_Tracking_Successed = 0x13,
        Req_Release_brake_And_Start_cruising = 0x14,
        Req_Cruising_will_turn_left = 0x15,
        Req_Cruising_will_turn_right = 0x16,
        Req_will_reach_target_slot = 0x17,
        Req_will_park_in_target_slot = 0x18,
        Req_please_caution_Pedestrain = 0x19,
        Req_please_caution_Vehicle = 0x1A,
        Req_Hpa_Pause = 0x1B,
        Req_Hpa_Resume = 0x1C,
        Req_Hpa_Quit_And_TOR = 0x1D,
        Req_Target_Slot_Occupied_and_Try_other_slot = 0x1E,
        Reserved8 = 0x1F,
        Req_RA_start_guidance = 0x30,
        Req_RA_Pause = 0x31,
        Req_RA_Resume = 0x32,
        Req_RA_Quit = 0x33,
        Req_RA_Completed = 0x34
    };

    enum class ADAS_enum_ParkingFailureReasonInd : vfc::uint8_t
    {
        None = 0x0,
        External_ECU_failure = 0x1,
        PAS_failure = 0x2
    };

    enum class ADAS_enum_ParkingDriOperateInd : vfc::uint8_t
    {
        No_Request = 0x0,
        Req_Function_Select = 0x1,
        Req_Gear_D = 0x2,
        Req_Slow_Down = 0x3,
        Req_SearchingProcess = 0x4,
        Req_Stop = 0x5,
        Req_PS_ID_Selection = 0x6,
        Req_Turn_lever_Reserved = 0x7,
        Req_Function_Select_for_A_RPA = 0x8,
        Req_Connect_Phone = 0x9,
        Req_EPB_AppliedReq_Gear_P_and_EPB_Applied = 0xA,
        Req_Leave_Car = 0xB,
        Req_Close_Trunk = 0xC,
        Req_Close_Engine_Front_Door = 0xD,
        Req_Close_Door_all_doors = 0xE,
        Req_Buckle_Seat_Belt = 0xF,
        Req_Surround_View = 0x10,
        Req_Press_Brake_Pedal = 0x11,
        Req_Confirm_Press_DM_Switch = 0x12,
        Req_Release_Brake = 0x13,
        Req_Process_bar = 0x14,
        Req_Function_off = 0x15,
        Req_POC_Direction_Select = 0x16,
        Req_Repress_Parking_Switch = 0x17,
        Req_Slope_Over_Limit = 0x18,
        Reserved2 = 0x19,
        Reserved3 = 0x1A,
        Reserved4 = 0x1B,
        Req_MRA_start_confirm = 0x1C,
        Req_Open_outside_rear_view_Mirror = 0x1D,
        Req_Foward_move_a_bit = 0x1E,
        Req_Confirm_Press_Undo_Switch = 0x1F,
        Req_PS_Input = 0x20,
        Req_Steering_Wheel_HandOff = 0x21,
        Req_Undo_Select = 0x22,
        Req_Remove_Charging = 0x23,
        Req_Press_Brake_and_press_recovery_button = 0x24,
        Req_Confirm_Save_training_Path = 0x25,
        Req_stop_Paking_slot_first_released = 0x26,
        Req_System_will_automatically_Save_path_after_trainning_success = 0x27,
        Req_Path_length_ready_exceed_limit = 0x28,
        Req_Training_path_is_mapping = 0x29,
        Req_Target_slot_occupied_try_to_paking_in_other_slot = 0x2A,
        Req_Caution_rear_space = 0x2B,
        Req_Parking_resume = 0x2C,
        Req_Speed_over_limit_APA_cant_avtive = 0x2D
    };

    enum class ADAS_enum_ParkingPauseInd : vfc::uint8_t
    {
        No_Request = 0x0,
        Req_Recover_Press__Resume_Switch = 0x1,
        Req_Recover_PassengerDoor_Open = 0x2,
        Req_Recover_Found_Obstacle_In_Trajectory = 0x3,
        Req_Recover_Phone_out_of_range = 0x4,
        Req_Recover_Key_out_of_range = 0x5,
        Req_Recover_Pedestrain_In_Trajectory = 0x6,
        Req_Recover_Vehicle_standstill_overtime = 0x7,
        Req_Recover_External_Mirror_Open = 0x8,
        Req_Recover_Trunk_Open = 0x9,
        Req_Recover_Seat_belt_Unbuckled = 0xA,
        Req_Recover_Camera_blocked = 0xB
    };

    struct ADAS_strt_ParkingGenaralInfo
    {
        ADAS_enum_ParkingActiveSubFuncSt m_ParkingActiveSubFuncSt{ADAS_enum_ParkingActiveSubFuncSt::No_Request};
        ADAS_enum_ParkingQuitInd m_ParkingQuitInd{ADAS_enum_ParkingQuitInd::No_Request};
        ADAS_enum_ParkingDriOperateInd m_ParkingDriOperateInd{ADAS_enum_ParkingDriOperateInd::No_Request};
        ADAS_enum_ParkingPauseInd m_ParkingPauseInd{ADAS_enum_ParkingPauseInd::No_Request};
        ADAS_enum_ParkingFailureReasonInd m_ParkingFailureReasonInd{ADAS_enum_ParkingFailureReasonInd::None};
        ADAS_enum_ParkingVoiceRemind m_ParkingVoiceRemind{ADAS_enum_ParkingVoiceRemind::No_Request};

        ADAS_strt_ParkingGenaralInfo()
            : m_ParkingActiveSubFuncSt(ADAS_enum_ParkingActiveSubFuncSt::No_Request)
            , m_ParkingQuitInd(ADAS_enum_ParkingQuitInd::No_Request)
            , m_ParkingDriOperateInd(ADAS_enum_ParkingDriOperateInd::No_Request)
            , m_ParkingPauseInd(ADAS_enum_ParkingPauseInd::No_Request)
            , m_ParkingFailureReasonInd(ADAS_enum_ParkingFailureReasonInd::None)
            , m_ParkingVoiceRemind(ADAS_enum_ParkingVoiceRemind::No_Request)
        {}
    };

    typedef vfc::uint16_t ADAS_val_SlotID;
    enum class ADAS_enum_SlotStatus : vfc::uint8_t
    {
        UNKNOWN = 0x0,
        EMPTY = 0x1,
        OCCUPIED = 0x2,
        PARKABLE = 0x3
    };
    typedef vfc::float32_t ADAS_val_ParkingDist;

    enum class ADAS_enum_SlotType : vfc::uint8_t
    {
        No_Park = 0x0,
        Parallel = 0x1,
        Cross = 0x2,
        Diagonal = 0x3
    };

    struct ADAS_strt_EgoPose
    {
        Gen_val_Coordinate_X m_EgoVehPoseX{0.f};
        Gen_val_Coordinate_Y m_EgoVehPoseY{0.f};
        Gen_val_Coordinate_Z m_EgoVehPoseZ{0.f};
        Gen_val_Yaw m_EgoVehYaw{0.f};
        Gen_val_Pitch m_EgoVehPitch{0.f};
        Gen_val_Roll m_EgoVehRoll{0.f};

        ADAS_strt_EgoPose()
            : m_EgoVehPoseX(0.f)
            , m_EgoVehPoseY(0.f)
            , m_EgoVehPoseZ(0.f)
            , m_EgoVehYaw(0.f)
            , m_EgoVehPitch(0.f)
            , m_EgoVehRoll(0.f)
        {}
    };


    typedef vfc::float32_t ADAS_float_Point;

    struct ADAS_strt_SlotPoint
    {
        ADAS_float_Point m_Point_X{0.f};
        ADAS_float_Point m_Point_Y{0.f};

        ADAS_strt_SlotPoint()
            : m_Point_X(0.f)
            , m_Point_Y(0.f)
        {}
    };

    enum class ADAS_enum_TargetSlotAvailableParkInType : vfc::uint8_t
    {
        None = 0x0,
        Head_in = 0x1,
        Back_in = 0x2,
        Head_in_and_Back_in = 0x3
    };

    struct ADAS_strt_ApaTargetSlotInfo
    {
        ADAS_strt_SlotPoint m_TargetSlotPoint0Top1;
        ADAS_strt_SlotPoint m_TargetSlotPoint1Top2;
        ADAS_strt_SlotPoint m_TargetSlotPoint2Bottom1;
        ADAS_strt_SlotPoint m_TargetSlotPoint3Bottom2;
        ADAS_enum_SlotType m_TargetSlotType{ADAS_enum_SlotType::No_Park};
        ADAS_enum_TargetSlotAvailableParkInType m_TargetSlotAvailableParkInType{ADAS_enum_TargetSlotAvailableParkInType::None};

        ADAS_strt_ApaTargetSlotInfo()
            : m_TargetSlotPoint0Top1()
            , m_TargetSlotPoint1Top2()
            , m_TargetSlotPoint2Bottom1()
            , m_TargetSlotPoint3Bottom2()
            , m_TargetSlotType(ADAS_enum_SlotType::No_Park)
            , m_TargetSlotAvailableParkInType(ADAS_enum_TargetSlotAvailableParkInType::None)
        {}
    };

    enum class ADAS_enum_ParkingOperationResp : vfc::uint8_t
    {
        No_Response = 0x0,
        Succeed = 0x1,
        Failed = 0x2
    };

    enum class ADAS_enum_ParkinDirectionSts : vfc::uint8_t
    {
        None = 0x0,
        Head_in = 0x1,
        Back_in = 0x2
    };

    enum class ADAS_enum_ParkOutDirectionSt : vfc::uint8_t
    {
        None = 0x0,
        Front_Left_Cross = 0x1,
        Front_Left_Parallel = 0x2,
        Front_Out = 0x3,
        Front_Right_Cross = 0x4,
        Front_Right_Parallel = 0x5,
        Back_Out = 0x6,
        Back_Left_Cross = 0x7,
        Back_Right_Cross = 0x8,
        Reserved1 = 0x9,
        Reserved2 = 0xA,
        Reserved3 = 0xB,
        Reserved4 = 0xC,
        Reserved5 = 0xD,
        Reserved6 = 0xE,
        Reserved7 = 0xF
    };

    enum class Gen_enum_ValidityStatus : vfc::uint8_t
    {
        Invalid = 0x0,
        Valid = 0x1
    };

    enum class ADAS_enum_APAActiveFuncInd : vfc::uint8_t
    {
        No_Active = 0x0,
        Automatic_cross_park_in = 0x1,
        Automatic_Parallel_Park_in = 0x2,
        Automatic_crossl_park_out = 0x3,
        Automatic_parallel_park_out = 0x4,
        Remote_cross_park_in = 0x5,
        Remote_parallel_park_in = 0x6,
        Remote_crossl_park_out = 0x7,
        Remote_parallel__park_out = 0x8,
        Reserved1 = 0x9,
        Reserved2 = 0xA,
        Reserved3 = 0xB,
        Reserved4 = 0xC,
        Reserved5 = 0xD,
        Reserved6 = 0xE,
        Reserved7 = 0xF
    };

    enum class ADAS_enum_ApaRpaSts : vfc::uint8_t
    {
        Off = 0x0,
        Standby = 0x1,
        Searching = 0x2,
        Guidance_active = 0x3,
        Completed = 0x4,
        Failure = 0x5,
        Terminate = 0x6,
        Pause = 0x7,
        Undo = 0x8
    };

    enum class ADAS_enum_PicPocType : vfc::uint8_t
    {
        No_Selection = 0x0,
        PIC = 0x1,
        POC = 0x2,
        Free_PIC = 0x3
    };

    enum class Gen_enum_AvailableSts : vfc::uint8_t
    {
        Not_availale = 0x0,
        Available = 0x1
    };

    struct ADAS_strt_APARPAInfo
    {
        ADAS_enum_ParkingOperationResp m_ApaOperationResp{ADAS_enum_ParkingOperationResp::No_Response};
        ADAS_enum_ApaRpaSts m_ApaRpaSts{ADAS_enum_ApaRpaSts::Off};
        ADAS_enum_PicPocType m_ParkingTypeSelectFb{ADAS_enum_PicPocType::No_Selection};
        ADAS_enum_ParkinDirectionSts m_ParkinDirectionSts{ADAS_enum_ParkinDirectionSts::None};
        Gen_enum_AvailableSts m_FreeParkSlotAvaSts{Gen_enum_AvailableSts::Not_availale};
        ADAS_enum_ParkOutDirectionSt m_ParkOutDirectionSt{ADAS_enum_ParkOutDirectionSt::None};
        Gen_enum_ValidityStatus m_POCFLParallelSts{Gen_enum_ValidityStatus::Invalid};
        Gen_enum_ValidityStatus m_POCFLCorssSts{Gen_enum_ValidityStatus::Invalid};
        Gen_enum_ValidityStatus m_POCFRParallelSts{Gen_enum_ValidityStatus::Invalid};
        Gen_enum_ValidityStatus m_POCFRCrossSts{Gen_enum_ValidityStatus::Invalid};
        Gen_enum_ValidityStatus m_POCFrontCrossSts{Gen_enum_ValidityStatus::Invalid};
        Gen_enum_ValidityStatus m_POCRearCrossSts{Gen_enum_ValidityStatus::Invalid};
        Gen_enum_ValidityStatus m_POCRLCrossSts{Gen_enum_ValidityStatus::Invalid};
        Gen_enum_ValidityStatus m_POCRRCrossSts{Gen_enum_ValidityStatus::Invalid};
        ADAS_enum_APAActiveFuncInd m_APAActiveFuncInd{ADAS_enum_APAActiveFuncInd::No_Active};
        ADAS_val_SlotID m_ApaSelectIDInd{0u};
        ADAS_val_ParkingDist m_ParkingStopDist{0.f};
        ADAS_arr_TrajectoryPoint m_APARPATrajectory;
        Gen_enum_AvailableSts m_RpaAvaliableStatus{Gen_enum_AvailableSts::Not_availale};
        ADAS_strt_EgoPose m_ApaEgoVehPos;
        ADAS_strt_ApaTargetSlotInfo m_ApaTargetSlotInfo;

        ADAS_strt_APARPAInfo()
            : m_ApaOperationResp(ADAS_enum_ParkingOperationResp::No_Response)
            , m_ApaRpaSts(ADAS_enum_ApaRpaSts::Off)
            , m_ParkingTypeSelectFb(ADAS_enum_PicPocType::No_Selection)
            , m_ParkinDirectionSts(ADAS_enum_ParkinDirectionSts::None)
            , m_FreeParkSlotAvaSts(Gen_enum_AvailableSts::Not_availale)
            , m_ParkOutDirectionSt(ADAS_enum_ParkOutDirectionSt::None)
            , m_POCFLParallelSts(Gen_enum_ValidityStatus::Invalid)
            , m_POCFLCorssSts(Gen_enum_ValidityStatus::Invalid)
            , m_POCFRParallelSts(Gen_enum_ValidityStatus::Invalid)
            , m_POCFRCrossSts(Gen_enum_ValidityStatus::Invalid)
            , m_POCFrontCrossSts(Gen_enum_ValidityStatus::Invalid)
            , m_POCRearCrossSts(Gen_enum_ValidityStatus::Invalid)
            , m_POCRLCrossSts(Gen_enum_ValidityStatus::Invalid)
            , m_POCRRCrossSts(Gen_enum_ValidityStatus::Invalid)
            , m_APAActiveFuncInd(ADAS_enum_APAActiveFuncInd::No_Active)
            , m_ApaSelectIDInd(0u)
            , m_ParkingStopDist(0.f)
            , m_APARPATrajectory()
            , m_RpaAvaliableStatus(Gen_enum_AvailableSts::Not_availale)
            , m_ApaEgoVehPos()
            , m_ApaTargetSlotInfo()
        {}
    };

    enum class ADAS_enum_HPARequestAPAUI : vfc::uint8_t
    {
        No_Request = 0x0,
        Request = 0x1
    };

    enum class ADAS_enum_VPAFunctionType : vfc::uint8_t
    {
        None = 0x0,
        Pick_up = 0x1,
        Drop_off = 0x2,
        Self_build_map = 0x3
    };

    enum class ADAS_enum_HpaActiveCheckSts : vfc::uint8_t
    {
        None = 0x0,
        Please_keep_vehicle_standstill = 0x1,
        Please_close_doors = 0x2,
        Please_close_hood = 0x3,
        Please_close_trunk = 0x4,
        Please_keep_driver_seatbelt_buckled = 0x5,
        System_failure = 0x6,
        Partner_ECU_error = 0x7,
        Partner_ECU_function_active = 0x8,
        Available_path_have_been_in_current_paking_lot = 0x9,
        Path_quantity_over_limit = 0xA,
        Path_is_Saving = 0xB,
        Path_match_failed = 0xC,
        Not_available_Area_to_active_HPA = 0xD,
        Please_press_brake_pedal = 0xE,
        Path_is_matching = 0xF
    };

    enum class ADAS_enum_HPASts : vfc::uint8_t
    {
        Off = 0x0,
        Standby = 0x1,
        Guidance_active = 0x2,
        Completed = 0x3,
        Failure = 0x4,
        Terminate = 0x5,
        Pause = 0x6,
        Training = 0x7,
        Training_Completed = 0x8,
        Training_terminate = 0x9,
        Mapping = 0xA
    };

    enum class ADAS_enum_VPASts : vfc::uint8_t
    {
        Off = 0x0,
        Passive = 0x1,
        Standby = 0x2,
        Guidance_active = 0x3,
        Completed = 0x4,
        Failure = 0x5,
        Terminate = 0x6,
        Pause = 0x7,
        Self_build_map = 0x8
    };

    enum class ADAS_enum_VPAWarningInfo : vfc::uint8_t
    {
        Default = 0x0,
        VPA_map__download_or_update = 0x1,
        VPA_map__downloading = 0x2,
        VPA_map__updating = 0x3,
        Parking_system_error = 0x4,
        Other_ADAS_or_dynamic_function_active = 0x5,
        Loc_information_not_available = 0x6,
        Rear_trunk_not_closed = 0x7,
        Door_not_closed = 0x8,
        External_mirror_folded = 0x9,
        Route_planning_failed = 0xA,
        Low_HV_battery_SOC = 0xB
    };

    enum class ADAS_enum_HPAVPARepalyRemind : vfc::uint8_t
    {
        None = 0x0,
        Make_a_way = 0x1,
        Trun_around = 0x2,
        By_pass = 0x3,
        Stop_and_wait = 0x4,
        Reverse_assistance = 0x5,
        Pull_over = 0x6,
        Drive_off = 0x7,
        Cruise_drive = 0x8,
        Ready_to_turn_left = 0x9,
        Ready_to_turn_Right = 0xA,
        Ready_to_reach_target_slot = 0xB,
        Ready_to_park_in = 0xC,
        Parking_in = 0xD,
        Parking_success = 0xE,
        Reday_to__reach_cross = 0xF,
        Reday_to_go_through_slope = 0x10,
        Caution_pedestrains = 0x11,
        Caution_vehicles = 0x12,
        Caution_sorroundings = 0x13,
        Release_brake_pedal = 0x14
    };

    enum class ADAS_enum_VPAPickUpPosSelectReq : vfc::uint8_t
    {
        No_Request = 0x0,
        Request = 0x1
    };

    enum class ADAS_enum_VPADropOffPosSelectReq : vfc::uint8_t
    {
        No_Request = 0x0,
        Request = 0x1
    };

    typedef vfc::uint8_t ADAS_val_ParkingProcessTakeTime;

    typedef vfc::uint8_t ADAS_val_HPAVPAGiveWayPedTimes;

    typedef vfc::uint8_t ADAS_val_HPAVPAGiveWayVehTimes;

    struct ADAS_strt_HpaUseData
    {
        ADAS_val_ParkingDist m_HpaCruiseDist{0.f};
        ADAS_val_ParkingProcessTakeTime m_HpaCruiseTime{0u};
        ADAS_val_HPAVPAGiveWayPedTimes m_HPAVPAGiveWayPedTimes{0u};
        ADAS_val_HPAVPAGiveWayVehTimes m_HPAVPAGiveWayVehTimes{0u};
        Gen_val_unit8 m_HPASpeedBumpNum{0u};

        ADAS_strt_HpaUseData()
            : m_HpaCruiseDist(0.f)
            , m_HpaCruiseTime(0u)
            , m_HPAVPAGiveWayPedTimes(0u)
            , m_HPAVPAGiveWayVehTimes(0u)
            , m_HPASpeedBumpNum(0u)
        {}
    };

    typedef vfc::uint8_t ADAS_val_ParkingProgressBarInd;

    struct ADAS_strt_AdvanceParkingInfo
    {
        ADAS_enum_HPASts m_HPASts{ADAS_enum_HPASts::Off};
        ADAS_val_SlotID m_HPASearchOnWaySelectSlotID{0u};
        ADAS_strt_HpaUseData m_HPAUseData;
        ADAS_enum_VPAWarningInfo m_VPAWarningInfo{ADAS_enum_VPAWarningInfo::Default};
        Gen_val_ID m_HPAPathSelectIDInd{0u};
        ADAS_enum_HPAVPARepalyRemind m_HPAVPARepalyRemind{ADAS_enum_HPAVPARepalyRemind::None};
        ADAS_arr_TrajectoryPoint m_HPAVPATrajectory;
        ADAS_enum_ParkingOperationResp m_HpaOperationResp{ADAS_enum_ParkingOperationResp::No_Response};
        ADAS_strt_EgoPose m_HpaEgoVehPos;
        Gen_enum_AvailableSts m_VPADropOffVld{Gen_enum_AvailableSts::Not_availale};
        Gen_enum_AvailableSts m_VPAPickUpVld{Gen_enum_AvailableSts::Not_availale};
        Gen_enum_AvailableSts m_VPASelfMapBuildVld{Gen_enum_AvailableSts::Not_availale};
        ADAS_val_ParkingProgressBarInd m_VPAProcessBarInd{0u};
        Gen_enum_AvailableSts m_VPAVld{Gen_enum_AvailableSts::Not_availale};
        ADAS_enum_VPAPickUpPosSelectReq m_VPAPickUpPosSelectReq{ADAS_enum_VPAPickUpPosSelectReq::No_Request};
        ADAS_enum_VPADropOffPosSelectReq m_VPADropOffPosSelectReq{ADAS_enum_VPADropOffPosSelectReq::No_Request};
        ADAS_enum_VPASts m_VPASts{ADAS_enum_VPASts::Off};
        ADAS_enum_VPAFunctionType m_VPAFuncTypeFb{ADAS_enum_VPAFunctionType::None};
        ADAS_val_ParkingDist m_VPARemainingDist{0.f};
        ADAS_enum_HPARequestAPAUI m_HPARequestAPAUI{ADAS_enum_HPARequestAPAUI::No_Request};
        ADAS_enum_HpaActiveCheckSts m_HpaActiveCheckSts{ADAS_enum_HpaActiveCheckSts::None};
        Gen_enum_AvailableSts m_HPAReplayRecAvl{Gen_enum_AvailableSts::Not_availale};

        ADAS_strt_AdvanceParkingInfo()
            : m_HPASts(ADAS_enum_HPASts::Off)
            , m_HPASearchOnWaySelectSlotID(0u)
            , m_HPAUseData()
            , m_VPAWarningInfo(ADAS_enum_VPAWarningInfo::Default)
            , m_HPAPathSelectIDInd(0u)
            , m_HPAVPARepalyRemind(ADAS_enum_HPAVPARepalyRemind::None)
            , m_HPAVPATrajectory()
            , m_HpaOperationResp(ADAS_enum_ParkingOperationResp::No_Response)
            , m_HpaEgoVehPos()
            , m_VPADropOffVld(Gen_enum_AvailableSts::Not_availale)
            , m_VPAPickUpVld(Gen_enum_AvailableSts::Not_availale)
            , m_VPASelfMapBuildVld(Gen_enum_AvailableSts::Not_availale)
            , m_VPAProcessBarInd(0u)
            , m_VPAVld(Gen_enum_AvailableSts::Not_availale)
            , m_VPAPickUpPosSelectReq(ADAS_enum_VPAPickUpPosSelectReq::No_Request)
            , m_VPADropOffPosSelectReq(ADAS_enum_VPADropOffPosSelectReq::No_Request)
            , m_VPASts(ADAS_enum_VPASts::Off)
            , m_VPAFuncTypeFb(ADAS_enum_VPAFunctionType::None)
            , m_VPARemainingDist(0.f)
            , m_HPARequestAPAUI(ADAS_enum_HPARequestAPAUI::No_Request)
            , m_HpaActiveCheckSts(ADAS_enum_HpaActiveCheckSts::None)
            , m_HPAReplayRecAvl(Gen_enum_AvailableSts::Not_availale)
        {}
    };

    struct ADAS_string_PathName
    {
        vfc::char_t m_data[20]{};
    };

    struct ADAS_arr_PathPoint
    {
        vfc::TFixedVector<ADAS_strt_TrajectoryPoint, 2000> m_data;
    };

    struct ADAS_strt_ParkingSlot
    {
        ADAS_val_SlotID m_SlotID{0u};
        ADAS_enum_SlotType m_SlotType{ADAS_enum_SlotType::No_Park};
        ADAS_enum_SlotStatus m_SlotStatus{ADAS_enum_SlotStatus::UNKNOWN};
        ADAS_strt_SlotPoint m_SlotPointTop1;
        ADAS_strt_SlotPoint m_SlotPointTop2;
        ADAS_strt_SlotPoint m_SlotPointBottom1;
        ADAS_strt_SlotPoint m_SlotPointBottom2;
        Gen_val_ID m_SlotNum{0u};

        ADAS_strt_ParkingSlot()
            : m_SlotID(0u)
            , m_SlotType(ADAS_enum_SlotType::No_Park)
            , m_SlotStatus(ADAS_enum_SlotStatus::UNKNOWN)
            , m_SlotPointTop1()
            , m_SlotPointTop2()
            , m_SlotPointBottom1()
            , m_SlotPointBottom2()
            , m_SlotNum(0u)
        {}
    };
    struct ADAS_arr_HPAPathslot
    {
        vfc::TFixedVector<ADAS_strt_ParkingSlot, 1000> m_data;
    };


    struct ADAS_strt_SpeedBumpInfo
    {
        Gen_val_ID m_SpeedBumpId{0u};
        Gen_val_Coordinate_X m_SpeedBumpPoseX{0.f};
        Gen_val_Coordinate_Y m_SpeedBumpPoseY{0.f};
        Gen_val_Coordinate_Z m_SpeedBumpPoseZ{0.f};
        Gen_val_Length m_SpeedBumpLength{0u};
        Gen_val_Width m_SpeedBumpWidth{0u};
        Gen_val_Height m_SpeedBumpHeight{0u};

        ADAS_strt_SpeedBumpInfo()
            : m_SpeedBumpId(0u)
            , m_SpeedBumpPoseX(0.f)
            , m_SpeedBumpPoseY(0.f)
            , m_SpeedBumpPoseZ(0.f)
            , m_SpeedBumpLength(0u)
            , m_SpeedBumpWidth(0u)
            , m_SpeedBumpHeight(0u)
        {}
    };

    struct ADAS_arr_HPASpeedBumpInfo
    {
        vfc::TFixedVector<ADAS_strt_SpeedBumpInfo, 10> m_data;
    };

    enum class ADAS_enum_PathLabel : vfc::uint8_t
    {
        No_label = 0x0,
        Home = 0x1,
        Office = 0x2
    };

    enum class ADAS_enum_MRASts : vfc::uint8_t
    {
        OFF = 0x0,
        Standby = 0x1,
        Background_Record = 0x2,
        Preparing = 0x3,
        Guidance = 0x4,
        Finish_and_reset = 0x5,
        Failure = 0x6,
        Terminate = 0x7,
        Pause = 0x8
    };

    enum class ADAS_enum_MRACheckSts : vfc::uint8_t
    {
        None = 0x0,
        Other_Park_funtion_manuvering = 0x1,
        No_valid_trajectory = 0x2,
        Vehicle_not_standstill = 0x3,
        Trailer_attached = 0x4,
        EV_charge_plug_connected = 0x5,
        Emergency_assist_active = 0x6,
        EOL_mode__detected = 0x7,
        Please_close_doors = 0x8,
        Please_close_hood = 0x9,
        Please_close_trunk = 0xA,
        Please_keep_driver_seatbelt_buckled = 0xB,
        Please_unfold_outside_mirror = 0xC
    };

    struct ADAS_strt_MRAInfo
    {
        ADAS_enum_MRASts m_MRASts{ADAS_enum_MRASts::OFF};
        ADAS_val_ParkingDist m_MRATrajRecordDist{0.f};
        ADAS_enum_MRACheckSts m_MRACheckSts{ADAS_enum_MRACheckSts::None};
        ADAS_val_ParkingDist m_MRATrajRemainingDist{0.f};
        Gen_enum_AvailableSts m_MRAAvaliableStatus{Gen_enum_AvailableSts::Not_availale};
        ADAS_arr_TrajectoryPoint m_MRATrajectory;
        ADAS_enum_ParkingOperationResp m_MraOperationResp{ADAS_enum_ParkingOperationResp::No_Response};

        ADAS_strt_MRAInfo()
            : m_MRASts(ADAS_enum_MRASts::OFF)
            , m_MRATrajRecordDist(0.f)
            , m_MRACheckSts(ADAS_enum_MRACheckSts::None)
            , m_MRATrajRemainingDist(0.f)
            , m_MRAAvaliableStatus(Gen_enum_AvailableSts::Not_availale)
            , m_MRATrajectory()
            , m_MraOperationResp(ADAS_enum_ParkingOperationResp::No_Response)
        {}
    };

    enum class CADAS_enum_MEBSts : vfc::uint8_t
    {
        OFF = 0x0,
        On = 0x1,
        Active = 0x2,
        Failure = 0x3
    };

    struct ADASMEBSts
    {
        CADAS_enum_MEBSts m_ADAS_enum_MEBSts{CADAS_enum_MEBSts::OFF};

        ADASMEBSts()
            : m_ADAS_enum_MEBSts(CADAS_enum_MEBSts::OFF)
        {}
    };

    enum class CADAS_enum_MAASts : vfc::uint8_t
    {
        Off = 0x0,
        On = 0x1,
        Active = 0x2,
        Failure = 0x3
    };

    struct ADASMAASts
    {
        CADAS_enum_MAASts m_ADAS_enum_MAASts{CADAS_enum_MAASts::Off};

        ADASMAASts()
            : m_ADAS_enum_MAASts(CADAS_enum_MAASts::Off)
        {}
    };

    struct ADAS_arr_ParkingDynamicObjects
    {
        vfc::TFixedVector<ADAS_strt_DynamicObject, 42> m_data;
    };

    struct ADAS_arr_ParkingStaticObjects
    {
        vfc::TFixedVector<ADAS_strt_StaticObject, 42> m_data;
    };

    struct ADAS_arr_ParkingSlot
    {
        vfc::TFixedVector<ADAS_strt_ParkingSlot, 20> m_data;
    };

    typedef vfc::uint64_t DataUint64;

    enum class Enum_MatchingMode : vfc::uint8_t
    {
        MATCHING_MODE_INVALID_ = 0x0,
        MATCHING_MODE_OFFLANE_ = 0x1,
        MATCHING_MODE_ONLANE_ = 0x2,
        MATCHING_RESERVE_3_ = 0x3,
        MATCHING_RESERVE_4 = 0x4
    };

    typedef vfc::float32_t LanePositionInfo_length;

    typedef vfc::float32_t LanePositionInfo_offset;

    typedef vfc::float32_t LanePositionInfo_offset_Lateral;
    typedef vfc::float32_t LanePositionInfo_heading;

    typedef vfc::uint32_t DataUint32;
    typedef vfc::int64_t DataInt32;

    struct Struct_LanePositionInfo
    {
        DataUint64 m_linkId{0u};
        DataUint64 m_laneGroupId{0u};
        LanePositionInfo_length m_length{0.f};
        LanePositionInfo_offset m_offset{0.f};
        LanePositionInfo_offset_Lateral m_offset_Lateral{0.f};
        LanePositionInfo_heading m_heading{0.f};
        DataUint32 m_laneNo{0u};

        Struct_LanePositionInfo()
            : m_linkId(0u)
            , m_laneGroupId(0u)
            , m_length(0.f)
            , m_offset(0.f)
            , m_offset_Lateral(0.f)
            , m_heading(0.f)
            , m_laneNo(0u)
        {}
    };

    struct Struct_ExtMMResWLnk
    {
        DataUint64 m_timestamp{0u};
        Enum_MatchingMode m_mode{Enum_MatchingMode::MATCHING_MODE_INVALID_};
        Struct_LanePositionInfo m_lane;

        Struct_ExtMMResWLnk()
            : m_timestamp(0u)
            , m_mode(Enum_MatchingMode::MATCHING_MODE_INVALID_)
            , m_lane()
        {}
    };

    struct Array_Data
    {
        vfc::TFixedVector<DataUint8, 2097152> m_data;
    };

    enum class Aom_ReturnCode : vfc::uint8_t
    {
        Success = 0x0,
        Failure = 0x1
    };

    struct Array_DataType
    {
        vfc::TFixedVector<DataUint8, 1300> m_data;
    };

    struct VFAC_ActivePermsLicense
    {
        vfc::uint8_t m_data{0u};

        VFAC_ActivePermsLicense()
            : m_data(0u)
        {}
    };

    struct VFAC_AppGroupID
    {
        vfc::char_t m_data[32]{};
    };

    struct VFAC_AppID
    {
        vfc::char_t m_data[32]{};
    };
    struct VFAC_AppInfo
    {
        VFAC_AppGroupID m_appGroupId;
        VFAC_AppID m_appId;

        VFAC_AppInfo() = default;
    };

    struct VFAC_FuncID
    {
        vfc::char_t m_data[32]{};
    };

    struct VFAC_Array_FuncID
    {
        vfc::TFixedVector<VFAC_FuncID, 64> m_data;
    };

    struct VFAC_CheckFuncReq
    {
        VFAC_AppInfo m_appInfo;
        VFAC_Array_FuncID m_funcIDs;

        VFAC_CheckFuncReq() = default;
    };

    struct VFAC_PermHash
    {
        vfc::char_t m_data[128]{};
    };

    struct VFAC_CheckPermHashReq
    {
        VFAC_AppInfo m_appInfo;
        VFAC_PermHash m_permDetailHash;

        VFAC_CheckPermHashReq() = default;
    };

    enum class CADASRpaPowerOFFReq : vfc::uint8_t
    {
        no_reqest = 0x0,
        reqest = 0x1
    };

    struct ADASRpaPowerOFFReq
    {
        CADASRpaPowerOFFReq m_ADASRpaPowerOFFReq{CADASRpaPowerOFFReq::no_reqest};

        ADASRpaPowerOFFReq()
            : m_ADASRpaPowerOFFReq(CADASRpaPowerOFFReq::no_reqest)
        {}
    };

    enum class ADAS_TurnLightReq : vfc::uint8_t
    {
        NOT_ACTIVE = 0x0,
        OFF = 0x1,
        LEFT = 0x2,
        RIGHT = 0x3,
        HAZARD = 0x4,
        HZAZARD_FLASH = 0x5
    };

    enum class ADAS_HighBeamReq : vfc::uint8_t
    {
        NOT_ACTIVE = 0x0,
        OFF = 0x1,
        ON = 0x2,
        FLASH = 0x3
    };
    // ***********on-update************
    enum class ADAS_enum_PathState : vfc::uint8_t
    {
        Not_active = 0x0,
        Saving = 0x1,
        Saved = 0x2,
        Failed = 0x3,
        Invalid = 0xFF
    };

    typedef vfc::uint8_t ADAS_val_PathSaveProgress;

    enum class ADAS_enum_PathMatchSts : vfc::uint8_t
    {
        Fail = 0x0,
        Success = 0x1
    };

    struct ADAS_strt_HPAPathDetail
    {
        Gen_val_ID m_HpaPathID{0u};
        ADAS_enum_PathState m_PathState{ADAS_enum_PathState::Not_active};
        ADAS_string_PathName  m_PathName;
        ADAS_val_PathSaveProgress m_PathSaveProgress{0u};
        ADAS_val_ParkingDist m_PathLength{0.f};
        ADAS_arr_PathPoint m_LinePoint;
        ADAS_enum_PathMatchSts m_PathMatchSts{ADAS_enum_PathMatchSts::Fail};
        ADAS_enum_PathLabel m_PathLabel{ADAS_enum_PathLabel::No_label};

        ADAS_strt_HPAPathDetail()
            : m_HpaPathID(0u)
            , m_PathState(ADAS_enum_PathState::Not_active)
            , m_PathName()
            , m_PathSaveProgress(0u)
            , m_PathLength(0.f)
            , m_LinePoint()
            , m_PathMatchSts(ADAS_enum_PathMatchSts::Fail)
            , m_PathLabel(ADAS_enum_PathLabel::No_label)
        {}
    };
    struct ADAS_arr_HPAPathDetail
    {
        vfc::TFixedVector<ADAS_strt_HPAPathDetail, 10> m_data;
    };

    struct ADAS_strt_HPATrainingPathInfo
    {
        Gen_val_ID m_HpaTrainingPathID{0u};
        ADAS_string_PathName m_TrainingPathName;
        ADAS_val_ParkingDist m_HPAtrainingPathCurrentDist{0.f};
        ADAS_val_ParkingDist m_TrainingPathLength{0.f};
        ADAS_arr_PathPoint m_TrainingLinePoint;
        ADAS_arr_HPAPathslot m_HPATrainingPathSlotInfo;
        ADAS_arr_HPASpeedBumpInfo m_HPASpeedBumpInfo;
        ADAS_enum_PathLabel m_TrainingPathLabel{ADAS_enum_PathLabel::No_label};

        ADAS_strt_HPATrainingPathInfo()
            : m_HpaTrainingPathID(0u)
            , m_TrainingPathName()
            , m_HPAtrainingPathCurrentDist(0.f)
            , m_TrainingPathLength(0.f)
            , m_TrainingLinePoint()
            , m_HPATrainingPathSlotInfo()
            , m_HPASpeedBumpInfo()
            , m_TrainingPathLabel(ADAS_enum_PathLabel::No_label)
        {}
    };

    struct ADAS_strt_HpaEndPos
    {
        ADAS_strt_SlotPoint m_EndPosCenterPoint;
        ADAS_strt_SlotPoint m_EndSlotPoint0Top1;
        ADAS_strt_SlotPoint m_EndSlotPoint1Top2;
        ADAS_strt_SlotPoint m_EndSlotPoint2Bottom1;
        ADAS_strt_SlotPoint m_EndSlotPoint3Bottom2;

        ADAS_strt_HpaEndPos() =default;
    };

    struct ADAS_strt_HPARepalyPathInfo
    {
        Gen_val_ID m_HpaReplayPathID{0u};
        ADAS_string_PathName m_ReplayPathName;
        ADAS_val_ParkingDist m_ReplayDrivingDist{0.f};
        ADAS_val_ParkingDist m_HPARepayRemainingDist{0.f};
        ADAS_arr_PathPoint m_ReplayLinePoint;
        ADAS_arr_HPAPathslot m_HPAReplayPathSlotInfo;
        ADAS_arr_HPASpeedBumpInfo m_HPASpeedBumpInfo;
        ADAS_enum_PathLabel m_ReplayPathLabel{ADAS_enum_PathLabel::No_label};
        ADAS_strt_HpaEndPos m_HpaEndPos;

        ADAS_strt_HPARepalyPathInfo()
            : m_HpaReplayPathID(0u)
            , m_ReplayPathName()
            , m_ReplayDrivingDist(0.f)
            , m_HPARepayRemainingDist(0.f)
            , m_ReplayLinePoint()
            , m_HPAReplayPathSlotInfo()
            , m_HPASpeedBumpInfo()
            , m_ReplayPathLabel(ADAS_enum_PathLabel::No_label)
            , m_HpaEndPos()
        {}
    };

    typedef vfc::uint16_t DataUint16;
    enum class Enum_RouteMMStatus : vfc::uint8_t
    {
        ROUTEMATCHSTATE_SUCCESS = 0x0,
        ROUTEMATCHSTATE_FAILED = 0x1
    };
    enum class Enum_RouteMMError : vfc::uint8_t
    {
        UNKNOWN = 0x00,
        ROUTE_MATCH_FAILED = 0x01,
        ROUTE_MATCH_IMPOSSIBLE = 0x02
    };
    typedef vfc::int8_t DataInt8;


    struct Struct_GeoPos2D
    {
        DataInt32 m_lon{0};
        DataInt32 m_lat{0};

        Struct_GeoPos2D()
            : m_lon(0)
            , m_lat(0)
        {}
    };

    struct Struct_RouteMMSeg
    {
        DataUint32 m_startMatchedLinkIdx{0u};
        DataUint32 m_startShapePointIdx{0u};
        Struct_GeoPos2D m_startMatchedPoint;
        DataUint32 m_endMatchedLinkIdx{0u};
        DataUint32 m_endShapePointIdx{0u};
        Struct_GeoPos2D m_endMatchedPoint;
        DataUint32 m_segLength{0u};

        Struct_RouteMMSeg()
            : m_startMatchedLinkIdx(0u)
            , m_startShapePointIdx(0u)
            , m_startMatchedPoint()
            , m_endMatchedLinkIdx(0u)
            , m_endShapePointIdx(0u)
            , m_endMatchedPoint()
            , m_segLength(0u)
        {}
    };
    struct Array_RouteMMSeg
    {
        vfc::TFixedVector<Struct_RouteMMSeg, 255> m_data;
    };

    struct Struct_RouteMatchingResult
    {
        DataUint16 m_sdRtHandle{0u};
        DataUint16 m_hdRtHandle{0u};
        Enum_RouteMMStatus m_routeMMStatus{Enum_RouteMMStatus::ROUTEMATCHSTATE_SUCCESS};
        Enum_RouteMMError m_routeMMError{Enum_RouteMMError::UNKNOWN};
        DataInt8 m_routeMMErrorValid{0};
        Array_RouteMMSeg m_routeMatchSegs;

        Struct_RouteMatchingResult()
            : m_sdRtHandle(0u)
            , m_hdRtHandle(0u)
            , m_routeMMStatus(Enum_RouteMMStatus::ROUTEMATCHSTATE_SUCCESS)
            , m_routeMMError(Enum_RouteMMError::UNKNOWN)
            , m_routeMMErrorValid(static_cast<DataInt8>(0))
            , m_routeMatchSegs()
        {}
    };

    // *******all someip except on-update*********
    struct HmiSomeipTx
    {
        HornReq_S                           m_HornReq_S;
        LowBeamReq_S                        m_LowBeamReq_S;

        // ADCC_DrivingHMIEnv
        ADAS_arr_DynamicObjects             m_ADAS_arr_DynamicObjects;
        ADAS_arr_StaticObjects              m_ADAS_arr_StaticObjects;
        ADAS_arr_LaneLineData               m_ADAS_arr_LaneLineData;
        // Power Req
        ADASRpaPowerOFFReq                  m_ADASRpaPowerOFFReq;
        ADAS_TurnLightReq m_ADAS_TurnLightReq;
        ADAS_HighBeamReq m_ADAS_HighBeamReq;
        // ADCC_DrivingFuncInfo
        ADAS_strt_TrafficSign               m_ADAS_strt_TrafficSign;
        ADAS_strt_ISLIInfo                  m_ADAS_strt_ISLIInfo;
        ADAS_strt_ACCInfo                   m_ADAS_strt_ACCInfo;
        ADAS_strt_ALCInfo                   m_ADAS_strt_ALCInfo;
        ADAS_strt_ICAInfo                   m_ADAS_strt_ICAInfo;
        ADAS_strt_IntelligentEvasionInfo    m_ADAS_strt_IntelligentEvasionInfo;
        ADAS_strt_HNOPfunctionInfo          m_ADAS_strt_HNOPfunctionInfo;
        ADAS_strt_UNOPfunctionInfo          m_ADAS_strt_UNOPfunctionInfo;
        ADAS_strt_HodDmsInfo                m_ADAS_strt_HodDmsInfo;
        ADAS_strt_LSSInfo                   m_ADAS_strt_LSSInfo;
        ADAS_strt_ESSInfo                   m_ADAS_strt_ESSInfo;
        ADAS_strt_DAIInfo                   m_ADAS_strt_DAIInfo;
        ADAS_struct_NRAInfo                 m_ADAS_struct_NRAInfo;
        // ADCC_ParkingFuncInfo
        ADAS_strt_ParkingGenaralInfo        m_ADAS_strt_ParkingGenaralInfo;
        ADAS_strt_APARPAInfo                m_ADAS_strt_APARPAInfo;
        ADAS_strt_AdvanceParkingInfo        m_ADAS_strt_AdvanceParkingInfo;
        ADAS_strt_MRAInfo                   m_ADAS_strt_MRAInfo;
        ADASMEBSts                          m_ADASMEBSts;
        ADASMAASts                          m_ADASMAASts;
        // ADCC_ParkingHMIEnv
        ADAS_arr_ParkingDynamicObjects      m_ADAS_arr_ParkingDynamicObjects;
        ADAS_arr_ParkingStaticObjects       m_ADAS_arr_ParkingStaticObjects;
        ADAS_arr_ParkingSlot                m_ADAS_arr_ParkingSlot;

        HmiSomeipTx()
            : m_HornReq_S()
            , m_LowBeamReq_S()
            , m_ADAS_arr_DynamicObjects()
            , m_ADAS_arr_StaticObjects()
            , m_ADAS_arr_LaneLineData()
            , m_ADASRpaPowerOFFReq()
            , m_ADAS_TurnLightReq()
            , m_ADAS_HighBeamReq()
            , m_ADAS_strt_TrafficSign()
            , m_ADAS_strt_ISLIInfo()
            , m_ADAS_strt_ACCInfo()
            , m_ADAS_strt_ALCInfo()
            , m_ADAS_strt_ICAInfo()
            , m_ADAS_strt_IntelligentEvasionInfo()
            , m_ADAS_strt_HNOPfunctionInfo()
            , m_ADAS_strt_UNOPfunctionInfo()
            , m_ADAS_strt_HodDmsInfo()
            , m_ADAS_strt_LSSInfo()
            , m_ADAS_strt_ESSInfo()
            , m_ADAS_strt_DAIInfo()
            , m_ADAS_struct_NRAInfo()
            , m_ADAS_strt_ParkingGenaralInfo()
            , m_ADAS_strt_APARPAInfo()
            , m_ADAS_strt_AdvanceParkingInfo()
            , m_ADAS_strt_MRAInfo()
            , m_ADASMEBSts()
            , m_ADASMAASts()
            , m_ADAS_arr_ParkingDynamicObjects()
            , m_ADAS_arr_ParkingStaticObjects()
            , m_ADAS_arr_ParkingSlot()
        {}
    };
}   // namespace valout
#endif
