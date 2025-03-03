#pragma once

// #include "vfc/container/vfc_fixedvector.hpp"
// #include "calibrationFaultEvent.hpp"
#include "ara_com_gw_interface.hpp"

namespace calibration
{

#define MAX_LIDAR_NUM 3u
#define MAX_CAMERA_NUM 11u
#define MAX_SENSOR_ID 16u
#define MAX_CALIB_ERROR 24u
#define MAX_CAMERA_SERIAL_NUM 20u
#define MAX_CAMERA_MODEL_PARAMETER 30u
#define MAX_SIDE_TARGET_NUM 40u
#define MAX_SURROUND_TARGET_NUM 4u
#define MAX_FEATURE_POINT_NUM 2000u
#define TRANSFORM_NUM 16u



/***********************************************************************************************************************
* Eth SOME/IP service interface
***********************************************************************************************************************/
enum class FoldedStatus : uint8_t
{
    FS_UNKNOWN = 0u,
    FOLD,
    EXPAND,
    FOLDED_STATUS_MAX
};

enum class PowerStatus : uint8_t
{
    PS_UNKNOWN = 0u,
    OFF,
    COMFORTBLE,
    ON,
    POWER_STATUS_MAX
};

struct BCM_TPMS // tire pressure
{
    uint8_t fltpms_preval{0u}; // unit:bar 0-255
    uint8_t frtpms_preval{0u};
    uint8_t rltpms_preval{0u};
    uint8_t rrtpms_preval{0u};
};

enum class DHTStatus : uint8_t
{
    DS_UNKNOWN = 0u,
    CLOSE,
    AJAR,
    FULL_OPEN,
    DHT_STATUS_MAX
};

/***********************************************************************************************************************
* CAN interface
***********************************************************************************************************************/

struct VehicleStatus // input: VehicleStatusInterfaceType
{
    float64_t vehicle_speed{0.0f};      // unit:km/h
    bool is_normal_level{false};             // air suspension level
    float64_t front_left_height{0.0f};  // unit:m
    float64_t front_right_height{0.0f}; // unit:m
    float64_t rear_left_height{0.0f};   // unit:m
    float64_t rear_right_height{0.0f};  // unit:m
};

struct CalibPrecondition // input: CalibPreconditionInterfaceType
{
    DHTStatus front_left_door{DHTStatus::DS_UNKNOWN};
    DHTStatus front_right_door{DHTStatus::DS_UNKNOWN};
    DHTStatus rear_left_door{DHTStatus::DS_UNKNOWN};
    DHTStatus rear_right_door{DHTStatus::DS_UNKNOWN};
    DHTStatus hood{DHTStatus::DS_UNKNOWN};
    DHTStatus trunk{DHTStatus::DS_UNKNOWN};
    FoldedStatus rearview_mirror{FoldedStatus::FS_UNKNOWN};
    PowerStatus power_status{PowerStatus::PS_UNKNOWN};
    bool is_front_wiper_close{false};
    bool is_headbeam_close{false};
    BCM_TPMS tire_pressure;
};

/***********************************************************************************************************************
* sensor xxtrinsic
***********************************************************************************************************************/

enum class CameraModel : uint8_t
{
    CM_NOT_SUPPORT = 0u,
    CM_PINHOLE,           // [k1 k2 k3 p1 p2] total=5
    CM_FISHEYE,           // [d1 d2 d3 d4] total=4
    CM_SCARAMUZZA,        // [ac ad ae] [pol0 ... pol4] [inv_pol0 ... inv_pol19] total=28
    CM_MAX
};

struct CameraIntrinsic
{
    TFixedVector<char_t, MAX_CAMERA_SERIAL_NUM> serial_num{};
    uint16_t width{0u};
    uint16_t height{0u};
    float32_t fx{0.0f};
    float32_t fy{0.0f};
    float32_t cx{0.0f};
    float32_t cy{0.0f};
    float32_t mean_reprojection_error{0.0f};
    float32_t max_reprojection_error{0.0f};
    CameraModel camera_model{CameraModel::CM_NOT_SUPPORT};
    TFixedVector<float32_t, MAX_CAMERA_MODEL_PARAMETER> parameters{};
};

struct CameraIntrinsicSet
{
    TFixedVector<ara_com_gw::SensorId, MAX_CAMERA_NUM> camera_ids{};
    TFixedVector<CameraIntrinsic, MAX_CAMERA_NUM> camera_intrinsics{};
};

struct SensorExtrinsic
{
    float64_t rx{0.0f};
    float64_t ry{0.0f};
    float64_t rz{0.0f};
    float64_t tx{0.0f};
    float64_t ty{0.0f};
    float64_t tz{0.0f};
    TFixedVector<float64_t, TRANSFORM_NUM> transform{}; // T_vehicle_sensor
};

struct DeltaSensorExtrinsic
{
    float64_t delta_roll{0.0f};
    float64_t delta_pitch{0.0f};
    float64_t delta_yaw{0.0f};
    float64_t delta_x{0.0f};
    float64_t delta_y{0.0f};
    float64_t delta_z{0.0f};
};


/***********************************************************************************************************************
* diagnoise interface
***********************************************************************************************************************/
enum class CalibStatus : uint8_t
{
    CS_UNKNOWN = 0u,
    CS_CALIB_SUCCESS,
    CS_ON_CALIB,
    CS_CALIB_FAIL,
    CS_UNCONFIG,
    CS_AFTERSALES_FAIL,
    CS_MAX
};

struct DiagnoseResponse
{
    ara_com_gw::RoutineID routine_id{ara_com_gw::RoutineID::RI_UNKNOWN};
    ara_com_gw::SubFunction sub_function{ara_com_gw::SubFunction::SF_UNKNOWN};
    TFixedVector<ara_com_gw::SensorId, MAX_SENSOR_ID> sensor_ids{};
    TFixedVector<CalibStatus, MAX_SENSOR_ID> calib_status{};
    CalibStatus all_calib_status{CalibStatus::CS_UNKNOWN};
    TFixedVector<uint8_t, MAX_SIDE_TARGET_NUM> side_targets{};         // 0x4083: side view target inquire
    TFixedVector<uint8_t, MAX_SURROUND_TARGET_NUM> surround_targets{}; // 0x4083: surround view target inquire
    uint8_t is_capture_success{0u};                                         // 0x4088: target capture result
    bool is_verification{true};
};

struct VehicleSize
{
    double length{0.0f};     // unit:m
    double width{0.0f};      // unit:m
    double wheel_base{0.0f}; // unit:m
};

enum class CalibError : uint8_t
{
    CALIB_SUCCESS = 0u,
    CALIB_ERROR_FRONT_LEFT_DOOR_OPEN,       // offline calibration pre-condition check
    CALIB_ERROR_FRONT_RIGHT_DOOR_OPEN,
    CALIB_ERROR_REAR_LEFT_DOOR_OPEN,
    CALIB_ERROR_REAR_RIGHT_DOOR_OPEN,
    CALIB_ERROR_HOOD_OPEN,
    CALIB_ERROR_TRUNK_OPEN,
    CALIB_ERROR_REARVIEW_MIRROR_FOLD,       // left and right
    CALIB_ERROR_NO_SENSOR_INSTALL,
    CALIB_ERROR_POWER_OFF,
    CALIB_ERROR_FRONT_WIPER_OPEN,
    CALIB_ERROR_HEADBEAM_OPEN,
    CALIB_ERROR_LIDAR_POINTCLOUD_ABNORMAL,  // sensor data check
    CALIB_ERROR_CAMERA_IMAGE_ABNORMAL,
    CALIB_ERROR_CAMERA_INTRINSIC_ABNORMAL,
    CALIB_ERROR_VEHICLE_SPEED_NO_ZERO,      // vehicle information and status check
    CALIB_ERROR_VEHICLE_INFO_ABNORMAL,
    CALIB_ERROR_SUSPENSION_NOT_NORMAL_LEVEL,
    CALIB_ERROR_TIRE_PRESSURE_ABNORMAL,
    CALIB_ERROR_NO_TARGET_GROUNDTRUTH,      // target check
    CALIB_ERROR_TARGET_DETECT_ABNORMAL,
    CALIB_ERROR_RESERVE,
    CALIB_ERROR_DIAGNOISE_IO,               // diagnoise input/output check
    CALIB_ERROR_TIMEOUT,
    CALIB_ERROR_MAX
};

enum class ResultStatus : uint8_t
{
    RS_XXTRINSIC_VALID = 0u,
    RS_INTRINSIC_INVALID,
    RS_EXTRINSIC_INVALID,
    RS_XXTRINSIC_INVALID,
    RS_MAX
};

enum class CalibModule : uint8_t
{
    CM_UNKNOWN = 0u,
    CM_EOL_CALIBRATION,
    CM_AFTERSALES_CALIBRATION,
    CM_ONLINE_MONITOR,
    CM_ONLINE_CALIBRATION,
    CM_MAX
};

struct CalibInfo
{
    uint64_t date{0u};
    CalibModule calib_module{CalibModule::CM_UNKNOWN};
    uint8_t version_major{0u};
    uint8_t version_minor{0u};
    uint8_t version_subminor{0u};
};

struct OfflineCalibResult
{
    TFixedVector<ara_com_gw::SensorId, MAX_SENSOR_ID> sensor_ids{};
    TFixedVector<ResultStatus, MAX_SENSOR_ID> result_statuses{};
    TFixedVector<DeltaSensorExtrinsic, MAX_SENSOR_ID> delta_sensor_extrinsics{};
    TFixedVector<CalibError, MAX_CALIB_ERROR> calib_errors;
};

struct SensorXxtrinsic
{
    ara_com_gw::VehicleIdentificationNumber vin;
    ara_com_gw::VehicleInfo vehicle_info;
    VehicleSize vehicle_size;
    VehicleStatus vehicle_status;
    CalibInfo calib_info;
    TFixedVector<ara_com_gw::SensorId, MAX_SENSOR_ID> sensor_ids{};
    TFixedVector<CameraIntrinsic, MAX_SENSOR_ID> sensor_intrinsics{};
    TFixedVector<SensorExtrinsic, MAX_SENSOR_ID> sensor_extrinsics{};
};

struct CalibEventFault
{
    // Degrade::CalibrationFaultEventList calib_fault_events;
};


/***********************************************************************************************************************
* online monitor and calibration
***********************************************************************************************************************/
enum class OnlineTask : uint8_t
{
    OT_UNKNOWN = 0u,
    OT_CAMERA_ONLINE_MONITOR,
    OT_LIDAR_ONLINE_MONITOR,
    OT_CAMERA_ONLINE_CALIBRATION,
    OT_LIDAR_ONLINE_CALIBRATION,
    OT_LIDAR_CAMERA_ONLINE_CALIBRATION,
    OT_CAMERA_CAMERA_ONLINE_CALIBRATION,
    OT_LIDAR_IMU_ONLINE_CALIBRATION,
    OT_CAMERA_IMU_ONLINE_CALIBRATION,
    OT_MAX
};

enum class OnlineMonitorStatus : uint8_t
{
    OMS_UNKNOWN = 0u,
    OMS_GOOD,
    OMS_WARNING, // optimize by online calibration
    OMS_DEGRADE, // trigger functional degradation
    OMS_UNCONFIRM,
    OMS_MAX
};

enum class FeaturePointType : uint8_t
{
    FPT_UNKNOWN = 0,
    FPT_EDGE,
    FPT_PLANE,
    FPT_GROUND,
    FPT_MAX
};

struct FeaturePoint
{
    FeaturePointType type{FeaturePointType::FPT_UNKNOWN};
    float32_t x{0.0f};
    float32_t y{0.0f};
    float32_t z{0.0f};
    uint8_t intensity{0u};
    uint8_t ring{0u};
    uint8_t beam{0u};
};

struct LidarOutput
{
    ara_com_gw::SensorId sensor_id{ara_com_gw::SensorId::SI_NOT_SUPPORT};
    uint64_t timestamp{0u}; // for sensor data synchronization
    TFixedVector<FeaturePoint, MAX_FEATURE_POINT_NUM> feature_points;
    TFixedVector<float32_t, 4> ground_coefficient{};
    float32_t ground_inliers_ratio{0.0f};
    TFixedVector<float32_t, 6> road_edge_vector{};
    OnlineMonitorStatus online_monitor_status{OnlineMonitorStatus::OMS_UNKNOWN};
    TFixedVector<float32_t, 6> online_monitor_output;
    TFixedVector<float32_t, 6> online_calib_output;
};

struct CalibPreprocessInfo
{
    TFixedVector<LidarOutput, MAX_LIDAR_NUM> lidar_outputs{};
};

enum class FeaturePointStatus : uint8_t
{
    FPS_UNKNOWN = 0,
    FPS_NOTHING,
    FPS_ENOUGH,
    FPS_LESS,
    FPS_MAX
};

enum class OnlineOptimizeStatus : uint8_t
{
    OOS_UNKNOWN = 0,
    OOS_INIT_FAIL,
    OOS_NO_CONVERGE,
    OOS_OPTIMIZE_DONE,
    OOS_MAX
};

struct OnlineKeyInfo
{
    uint64_t timestamp{0u};
    OnlineTask online_tasks{OnlineTask::OT_UNKNOWN};
    TFixedVector<OnlineMonitorStatus, MAX_SENSOR_ID> online_monitor_status;
    TFixedVector<FeaturePointStatus, MAX_SENSOR_ID> feature_point_status;
    TFixedVector<float32_t, MAX_SENSOR_ID> residuals;
    OnlineOptimizeStatus online_optimize_status{OnlineOptimizeStatus::OOS_UNKNOWN};
};

} // namespace calibration
