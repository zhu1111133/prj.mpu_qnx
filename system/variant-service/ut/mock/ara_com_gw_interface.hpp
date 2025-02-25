#pragma once

using float64_t = double;
using float32_t = float;
using char_t = char;

template<typename T, uint32_t M>
class TFixedVector
{
};

namespace ara_com_gw {

#define MAX_SENSOR_ID 16u
#define MAX_VEHICLE_VIN_LEN 20u

enum class VehicleModelCode : uint8_t
{
    VMC_UNKNOWN = 0u,
    VMC_E03,
    VMC_E0Y,
    VMC_EH3,
    VMC_MAX
};

enum class SuspensionType : uint8_t
{
    ST_UNKNOWN = 0u,
    ST_COIL_SPRING,
    ST_AIR_SPRING,
    ST_MAX
};

enum class TireSize : uint8_t
{
    TS_UNKNOWN = 0u,
    TS_R19_255_55,
    TS_R20_255_50,
    TS_R21_265_45,
    TS_R18_245_55,
    TS_R19_245_50,
    TS_R20_245_45,
    TS_R21_255_40,
    TS_MAX
};

enum class DomainControllerType : uint8_t
{
    DCT_UNKNOWN = 0u,
    DCT_NO_DOMAIN_CONTRLLER,
    DCT_DOMAIN_CONTRLLER_A,
    DCT_DOMAIN_CONTRLLER_B,
    DCT_DOMAIN_CONTRLLER_TYPE_MAX
};

enum class RoutineID : uint8_t
{
    RI_UNKNOWN = 0u,
    RI_EOL_CALIBRATION,        // 0x4081
    RI_AFTERSALES_CALIBRATION, // 0x4082
    RI_TARGET_INQUIRE,         // 0x4083
    RI_TARGET_CAPTURE,         // 0x4088
    RI_ONLINE_CALIBRATION,     // 0x4084
    RI_MAX
};

enum class SubFunction : uint8_t
{
    SF_UNKNOWN = 0u,
    SF_START_ROUTINE,           // 0x01
    SF_REQUEST_ROUTINE_RESULTS, // 0x03
    SF_MAX
};

/***********************************************************************************************************************
* sensor xxtrinsic
***********************************************************************************************************************/
enum class SensorId : uint8_t
{
    SI_NOT_SUPPORT = 0u,
    SI_IMU,
    SI_FRONT_LIDAR,                  // Front Lidar Module       (FLM)
    SI_LEFT_LIDAR,                   // Front Left Lidar Module  (FLLM)
    SI_RIGHT_LIDAR,                  // Front Right Lidar Module (FRLM)
    SI_SIDE_VIEW_CAMERA_FRONT_TELE,  // Front Long View Camera   (FLVC)
    SI_SIDE_VIEW_CAMERA_FRONT_WIDE,  // Front Wide View Camera   (FWVC)
    SI_SIDE_VIEW_CAMERA_FRONT_LEFT,  // Left Front Wing Camera   (LFWC)
    SI_SIDE_VIEW_CAMERA_FRONT_RIGHT, // Right Front Wing Camera  (RFWC)
    SI_SIDE_VIEW_CAMERA_REAR_LEFT,   // Left Rear Wing Camera    (LRWC)
    SI_SIDE_VIEW_CAMERA_REAR_RIGHT,  // Right RearWing Camera    (RRWC)
    SI_SIDE_VIEW_CAMERA_REAR,        // Rear Center Camera       (RCC)
    SI_SURROUND_VIEW_CAMERA_FRONT,   // Front Center Around View Camera (FCAVC)
    SI_SURROUND_VIEW_CAMERA_REAR,    // Rear Center Around View Camera  (RCAVC)
    SI_SURROUND_VIEW_CAMERA_LEFT,    // Left Side Around View Camera    (LSAVC)
    SI_SURROUND_VIEW_CAMERA_RIGHT,   // Right Side Around View Camera   (RSAVC)
    SI_MAX
};

struct VehicleInfo // input: VehicleVariantInterfaceType
{
    VehicleModelCode vehicle_model_code;
    SuspensionType front_suspension_type{SuspensionType::ST_UNKNOWN};
    SuspensionType rear_suspension_type{SuspensionType::ST_UNKNOWN};
    TireSize tire_size{TireSize::TS_UNKNOWN};
    DomainControllerType domain_control_type{DomainControllerType::DCT_UNKNOWN};
    bool is_blind_lidar_exist{false};
};

struct DiagnoseRequest // input: StartRoutinueRequestInterfaceType / output: RoutineResultResponseInterfaceType
{
    RoutineID routine_id{RoutineID::RI_UNKNOWN};
    SubFunction sub_function{SubFunction::SF_UNKNOWN};
    TFixedVector<SensorId, MAX_SENSOR_ID> sensor_ids{};
    uint8_t room_id{0u};
    uint8_t target_id{0u};
};

struct VehicleIdentificationNumber // input: VehicleIdentificationNumberInterfaceType
{
    TFixedVector<char_t, MAX_VEHICLE_VIN_LEN> vin{};
};

}   // namespace ara_com_gw