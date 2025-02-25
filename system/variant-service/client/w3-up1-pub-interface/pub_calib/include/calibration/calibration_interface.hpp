#ifndef CALIBRATION_INTERFACE_HPP
#define CALIBRATION_INTERFACE_HPP

#include "vfc/container/vfc_fixedvector.hpp"
#include "calibrationFaultEvent.hpp"
#include "ara_com_gw_interface.hpp"

#define MAX_LIDAR_NUM 3u              
#define MAX_CAMERA_NUM 11u                 
#define MAX_CALIB_ERROR 24u           
#define MAX_CAMERA_SERIAL_NUM 20u      
#define MAX_CAMERA_MODEL_PARAMETER 30u 
#define MAX_SIDE_TARGET_NUM 40u        
#define MAX_SURROUND_TARGET_NUM 4u     
#define MAX_FEATURE_POINT_NUM 2000u
#define TRANSFORM_NUM 16u              

namespace calibration {

/***********************************************************************************************************************
* Eth SOME/IP service interface
***********************************************************************************************************************/
enum class FoldedStatus : vfc::uint8_t
{
    FS_UNKNOWN = 0u,
    FOLD,
    EXPAND,
    FOLDED_STATUS_MAX
};

enum class PowerStatus : vfc::uint8_t
{
    PS_UNKNOWN = 0u,
    OFF,
    COMFORTBLE,
    ON,
    POWER_STATUS_MAX
};

struct BCM_TPMS // tire pressure
{
    vfc::uint8_t fltpms_preval{0u}; // unit:bar 0-255
    vfc::uint8_t frtpms_preval{0u};
    vfc::uint8_t rltpms_preval{0u};
    vfc::uint8_t rrtpms_preval{0u};
};

enum class DHTStatus : vfc::uint8_t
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
    vfc::float64_t vehicle_speed{0.0f};      // unit:km/h
    bool is_normal_level{false};             // air suspension level
    vfc::float64_t front_left_height{0.0f};  // unit:m
    vfc::float64_t front_right_height{0.0f}; // unit:m
    vfc::float64_t rear_left_height{0.0f};   // unit:m
    vfc::float64_t rear_right_height{0.0f};  // unit:m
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

enum class CameraModel : vfc::uint8_t 
{
    CM_NOT_SUPPORT = 0u, 
    CM_PINHOLE,           // [k1 k2 k3 p1 p2] total=5
    CM_FISHEYE,           // [d1 d2 d3 d4] total=4
    CM_SCARAMUZZA,        // [ac ad ae] [pol0 ... pol4] [inv_pol0 ... inv_pol19] total=28
    CM_MAX
};

struct CameraIntrinsic 
{
    vfc::TFixedVector<vfc::char_t, MAX_CAMERA_SERIAL_NUM> serial_num{}; 
    vfc::uint16_t width{0u};                                                  
    vfc::uint16_t height{0u};                                                  
    vfc::float32_t fx{0.0f};                                                  
    vfc::float32_t fy{0.0f};                                                   
    vfc::float32_t cx{0.0f};                                                  
    vfc::float32_t cy{0.0f};                                                   
    vfc::float32_t mean_reprojection_error{0.0f};                              
    vfc::float32_t max_reprojection_error{0.0f};                               
    CameraModel camera_model{CameraModel::CM_NOT_SUPPORT};                     
    vfc::TFixedVector<vfc::float32_t, MAX_CAMERA_MODEL_PARAMETER> parameters{}; 
};

struct CameraIntrinsicSet
{
    vfc::TFixedVector<ara_com_gw::SensorId, MAX_CAMERA_NUM> camera_ids{};
    vfc::TFixedVector<CameraIntrinsic, MAX_CAMERA_NUM> camera_intrinsics{};
};

struct SensorExtrinsic 
{
    vfc::float64_t rx{0.0f};
    vfc::float64_t ry{0.0f};
    vfc::float64_t rz{0.0f};
    vfc::float64_t tx{0.0f};
    vfc::float64_t ty{0.0f};
    vfc::float64_t tz{0.0f};
    vfc::TFixedVector<vfc::float64_t, TRANSFORM_NUM> transform{}; // T_vehicle_sensor
};

struct DeltaSensorExtrinsic 
{
    vfc::float64_t delta_roll{0.0f};
    vfc::float64_t delta_pitch{0.0f};
    vfc::float64_t delta_yaw{0.0f};
    vfc::float64_t delta_x{0.0f};
    vfc::float64_t delta_y{0.0f};
    vfc::float64_t delta_z{0.0f};
};


/***********************************************************************************************************************
* diagnoise interface
***********************************************************************************************************************/
enum class CalibStatus : vfc::uint8_t 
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
    vfc::TFixedVector<ara_com_gw::SensorId, system_cfg::MAX_SENSOR_ID> sensor_ids{};                     
    vfc::TFixedVector<CalibStatus, system_cfg::MAX_SENSOR_ID> calib_status{};
    CalibStatus all_calib_status{CalibStatus::CS_UNKNOWN};                       
    vfc::TFixedVector<vfc::uint8_t, MAX_SIDE_TARGET_NUM> side_targets{};         // 0x4083: side view target inquire
    vfc::TFixedVector<vfc::uint8_t, MAX_SURROUND_TARGET_NUM> surround_targets{}; // 0x4083: surround view target inquire
    vfc::uint8_t is_capture_success{0u};                                         // 0x4088: target capture result
    bool is_verification{true};                                                  
};

struct VehicleSize
{
    vfc::float64_t length{0.0f};     // unit:m
    vfc::float64_t width{0.0f};      // unit:m
    vfc::float64_t wheel_base{0.0f}; // unit:m
};

enum class CalibError : vfc::uint8_t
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

enum class ResultStatus : vfc::uint8_t 
{
    RS_XXTRINSIC_VALID = 0u,
    RS_INTRINSIC_INVALID,
    RS_EXTRINSIC_INVALID,
    RS_XXTRINSIC_INVALID,
    RS_MAX
};

enum class CalibModule : vfc::uint8_t 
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
    vfc::uint64_t date{0u};                            
    CalibModule calib_module{CalibModule::CM_UNKNOWN}; 
    vfc::uint8_t version_major{0u};                   
    vfc::uint8_t version_minor{0u};
    vfc::uint8_t version_subminor{0u};
};

struct OfflineCalibResult
{
    vfc::TFixedVector<ara_com_gw::SensorId, system_cfg::MAX_SENSOR_ID> sensor_ids{};
    vfc::TFixedVector<ResultStatus, system_cfg::MAX_SENSOR_ID> result_statuses{};                 
    vfc::TFixedVector<DeltaSensorExtrinsic, system_cfg::MAX_SENSOR_ID> delta_sensor_extrinsics{}; 
    vfc::TFixedVector<CalibError, MAX_CALIB_ERROR> calib_errors;                      
};

struct SensorXxtrinsic
{
    ara_com_gw::VehicleIdentificationNumber vin;
    ara_com_gw::VehicleInfo vehicle_info;        
    VehicleSize vehicle_size;       
    VehicleStatus vehicle_status;
    CalibInfo calib_info;            
    vfc::TFixedVector<ara_com_gw::SensorId, system_cfg::MAX_SENSOR_ID> sensor_ids{};
    vfc::TFixedVector<CameraIntrinsic, system_cfg::MAX_SENSOR_ID> sensor_intrinsics{};
    vfc::TFixedVector<SensorExtrinsic, system_cfg::MAX_SENSOR_ID> sensor_extrinsics{};
};

struct CalibEventFault
{
    Degrade::CalibrationFaultEventList calib_fault_events;
};


/***********************************************************************************************************************
* online monitor and calibration
***********************************************************************************************************************/
enum class OnlineTask : vfc::uint8_t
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

enum class OnlineMonitorStatus : vfc::uint8_t
{
    OMS_UNKNOWN = 0u,
    OMS_GOOD,
    OMS_WARNING, // optimize by online calibration
    OMS_DEGRADE, // trigger functional degradation
    OMS_UNCONFIRM,
    OMS_MAX
};

enum class FeaturePointType : vfc::uint8_t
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
    vfc::float32_t x{0.0f};
    vfc::float32_t y{0.0f};
    vfc::float32_t z{0.0f};
    vfc::uint8_t intensity{0u};
    vfc::uint8_t ring{0u};
    vfc::uint8_t beam{0u};
};

struct LidarOutput
{
    ara_com_gw::SensorId sensor_id{ara_com_gw::SensorId::SI_NOT_SUPPORT};
    vfc::uint64_t timestamp{0u}; // for sensor data synchronization
    vfc::TFixedVector<FeaturePoint, MAX_FEATURE_POINT_NUM> feature_points;
    vfc::TFixedVector<vfc::float32_t, 4> ground_coefficient{};
    vfc::float32_t ground_inliers_ratio{0.0f};
    vfc::TFixedVector<vfc::float32_t, 6> road_edge_vector{};
    OnlineMonitorStatus online_monitor_status{OnlineMonitorStatus::OMS_UNKNOWN};
    vfc::TFixedVector<vfc::float32_t, 6> online_monitor_output;
    vfc::TFixedVector<vfc::float32_t, 6> online_calib_output;
};

struct CalibPreprocessInfo
{
    vfc::TFixedVector<LidarOutput, MAX_LIDAR_NUM> lidar_outputs{};
};

enum class FeaturePointStatus : vfc::uint8_t
{
    FPS_UNKNOWN = 0,
    FPS_NOTHING,
    FPS_ENOUGH,
    FPS_LESS,
    FPS_MAX
};

enum class OnlineOptimizeStatus : vfc::uint8_t
{
    OOS_UNKNOWN = 0,
    OOS_INIT_FAIL,
    OOS_NO_CONVERGE,
    OOS_OPTIMIZE_DONE,
    OOS_MAX
};

struct VehicleMovementStatus
{
    vfc::uint64_t timestamp{0u}; // - local_loc
    vfc::float32_t vehicle_speed{0.0f};
    vfc::float32_t vehicle_speed_filter{0.0f};
    vfc::float32_t yaw_rate{0.0f};
    vfc::float32_t yaw_rate_filter{0.0f};
    vfc::float32_t x_acceleration{0.0f};
    vfc::float32_t x_acceleration_filter{0.0f};
    vfc::float32_t y_acceleration{0.0f};
    vfc::float32_t y_acceleration_filter{0.0f};
    vfc::float32_t centrifugal_acceleration{0.0f};
    vfc::float32_t left_intercept{0.0f};
    vfc::float32_t right_intercept{0.0f};
    vfc::float32_t left_slope{0.0f};
    vfc::float32_t right_slope{0.0f};
    bool is_straight_driving{false};
};

struct OnlineStatisticalAnalysis
{
    ara_com_gw::SensorId sensor_id{ara_com_gw::SensorId::SI_NOT_SUPPORT};
    vfc::uint64_t timestamp{0u}; // - viper_lane
    vfc::TFixedVector<vfc::float32_t, 3> euler_angle{0.0f,0.0f,0.0f}; // - yaw / pitch / roll
    vfc::TFixedVector<vfc::float32_t, 3> euler_angle_filter{0.0f,0.0f,0.0f};
    vfc::TFixedVector<vfc::float32_t, 3> delta_euler_angle{0.0f,0.0f,0.0f};
    vfc::TFixedVector<vfc::float32_t, 3> delta_mean{0.0f,0.0f,0.0f};
    vfc::TFixedVector<vfc::float32_t, 3> delta_std{0.0f,0.0f,0.0f};
    bool is_valid{false};
};


struct OnlineKeyInfo
{
    vfc::uint64_t timestamp{0u};
    OnlineTask online_tasks{OnlineTask::OT_UNKNOWN};
    vfc::TFixedVector<OnlineMonitorStatus, system_cfg::MAX_SENSOR_ID> online_monitor_status;
    vfc::TFixedVector<FeaturePointStatus, system_cfg::MAX_SENSOR_ID> feature_point_status;
    vfc::TFixedVector<vfc::float32_t, system_cfg::MAX_SENSOR_ID> residuals;
    OnlineOptimizeStatus online_optimize_status{OnlineOptimizeStatus::OOS_UNKNOWN};
    VehicleMovementStatus vehicle_movement_status;
    vfc::TFixedVector<OnlineStatisticalAnalysis, system_cfg::MAX_SENSOR_ID> online_statistical_analysis{};
};

} // namespace calibration

#endif
