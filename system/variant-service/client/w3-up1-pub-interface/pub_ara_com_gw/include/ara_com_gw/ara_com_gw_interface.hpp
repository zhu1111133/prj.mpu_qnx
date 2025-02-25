#ifndef ARA_COM_GW_INTERFACE_HPP_INCLUDED
#define ARA_COM_GW_INTERFACE_HPP_INCLUDED

#include "vfc/container/vfc_fixedvector.hpp"
#include "calibrationFaultEvent.hpp"
namespace system_cfg {
constexpr vfc::uint16_t MAX_SENSOR_ID = (16u);
}

namespace ara_com_gw {
constexpr vfc::uint16_t MAX_VEHICLE_VIN_LEN = (20u);

enum class VehicleModelCode : vfc::uint8_t 
{
    VMC_UNKNOWN = 0u, 
    VMC_E03,
    VMC_E0Y,
    VMC_EH3,
    VMC_MAX
};

enum class SuspensionType : vfc::uint8_t 
{
    ST_UNKNOWN = 0u, 
    ST_COIL_SPRING,
    ST_AIR_SPRING,
    ST_MAX
};

enum class TireSize : vfc::uint8_t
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

enum class DomainControllerType : vfc::uint8_t
{
    DCT_UNKNOWN = 0u,
    DCT_NO_DOMAIN_CONTRLLER,
    DCT_DOMAIN_CONTRLLER_A,
    DCT_DOMAIN_CONTRLLER_B,
    DCT_DOMAIN_CONTRLLER_TYPE_MAX
};

enum class RoutineID : vfc::uint8_t 
{
    RI_UNKNOWN = 0u,        
    RI_EOL_CALIBRATION,        // 0x4081
    RI_AFTERSALES_CALIBRATION, // 0x4082
    RI_TARGET_INQUIRE,         // 0x4083
    RI_TARGET_CAPTURE,         // 0x4088
    RI_ONLINE_CALIBRATION,     // 0x4084
    RI_MAX
};

enum class SubFunction : vfc::uint8_t 
{
    SF_UNKNOWN = 0u,        
    SF_START_ROUTINE,           // 0x01
    SF_REQUEST_ROUTINE_RESULTS, // 0x03
    SF_MAX
};

/***********************************************************************************************************************
* sensor xxtrinsic
***********************************************************************************************************************/
enum class SensorId : vfc::uint8_t 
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

enum class LCConfig : vfc::uint8_t
{
    LC10 = 0u,  //500KM
    LC12,       //600KM
    LC16,       //700KM
    LC13 = 3u,  //550KM
    LC14,       //660KM
    LC19,       //905KM
    LC24 = 6u,  //640KM
    LC_MAX
};

struct VehicleInfo // input: VehicleVariantInterfaceType
{
    VehicleModelCode vehicle_model_code;
    SuspensionType front_suspension_type{SuspensionType::ST_UNKNOWN}; 
    SuspensionType rear_suspension_type{SuspensionType::ST_UNKNOWN};  
    TireSize tire_size{TireSize::TS_UNKNOWN};
    DomainControllerType domain_control_type{DomainControllerType::DCT_UNKNOWN};
    bool is_blind_lidar_exist{false};
    LCConfig LC{LCConfig::LC_MAX};    
};

struct DiagnoseRequest // input: StartRoutinueRequestInterfaceType / output: RoutineResultResponseInterfaceType
{
    RoutineID routine_id{RoutineID::RI_UNKNOWN};             
    SubFunction sub_function{SubFunction::SF_UNKNOWN};       
    vfc::TFixedVector<SensorId, system_cfg::MAX_SENSOR_ID> sensor_ids{}; 
    vfc::uint8_t room_id{0u}; 
    vfc::uint8_t target_id{0u};                           
};

struct VehicleIdentificationNumber // input: VehicleIdentificationNumberInterfaceType
{
    vfc::TFixedVector<vfc::char_t, MAX_VEHICLE_VIN_LEN> vin{};
};

}   // namespace ara_com_gw
#endif // ARA_COM_GW_INTERFACE_HPP_INCLUDED
