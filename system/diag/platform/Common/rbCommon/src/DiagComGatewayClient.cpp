/* PRQA S 2446 EOF #RB_DEVIATION_PJ-W3_qacpp_2446*/
/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
/* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
/* PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010 */
/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
#include "DiagComGatewayClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include <bitset>
#include <cmath>
namespace diag {
namespace rbcommon {
namespace proxy {

std::unique_ptr<hd::map::data::proxy::Svi_HdMapDataDataTransferProxy> DiagComGatewayClient::m_HdMapData_proxy = nullptr;
std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy> DiagComGatewayClient::m_calibrationInterface_proxy = nullptr;
std::unique_ptr<rb::aradiaggw::proxy::CalibrationProxy> DiagComGatewayClient::m_Calibration_Proxy = nullptr;
std::unique_ptr<com::bosch::gnss::proxy::GnssDiagInfoProxy> DiagComGatewayClient::m_Gnss_Proxy = nullptr;
static std::map<SensorId, uint8_t> mSensorIdList =
{
    // {SensorId::SI_UNSUPPORT,                     15},//Byte0 bit7:Reserved
    {SensorId::IMU,                              14},//Byte0 bit6:IHU
    {SensorId::FRONT_LIDAR,                      13},//Byte0 bit5:FLM
    {SensorId::RIGHT_LIDAR,                      12},//Btye0 bit4:FRLM
    {SensorId::LEFT_LIDAR,                       11},//Byte0 bit3:FLLM
    {SensorId::SURROUND_VIEW_CAMERA_FRONT,       10},//Byte0 bit2:FCAVC
    {SensorId::SURROUND_VIEW_CAMERA_REAR,         9},//Byte0 bit1:RCAVC
    {SensorId::SURROUND_VIEW_CAMERA_LEFT,         8},//Byte0 bit0:LSAVC
    {SensorId::SURROUND_VIEW_CAMERA_RIGHT,        7},//Byte1 bit7:RSAVC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_TELE,       6},//Byte1 bit6:FLVC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE,       5},//Byte1 bit5:FWVC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_LEFT,       4},//Byte1 bit4:LFWC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT,      3},//Byte1 bit3:RFWC
    {SensorId::SIDE_VIEW_CAMERA_REAR_LEFT,        2},//Byte1 bit2:LRWC
    {SensorId::SIDE_VIEW_CAMERA_REAR_RIGHT,       1},//Byte1 bit1:RRWC
    {SensorId::SIDE_VIEW_CAMERA_REAR,             0}//Byte1 bit0:RCC
};

static std::map<CalibError,uint8_t> cameraCalibError =
{
    {CalibError::CALIB_ERROR_REARVIEW_MIRROR_FOLD,                         31},//Byte2 bit7:external mirror
    // {CalibError::CALIB_SUCCESS,                                            30},//Byte2 bit6:reserve
    {CalibError::CALIB_ERROR_TRUNK_OPEN,                                   29},//Byte2 bit5:Trunk Open
    {CalibError::CALIB_ERROR_HOOD_OPEN,                                    28},//Byte2 bit4:Hood Open
    {CalibError::CALIB_ERROR_REAR_RIGHT_DOOR_OPEN,                         27},//Byte2 bit3:Rear Right door open
    {CalibError::CALIB_ERROR_REAR_LEFT_DOOR_OPEN,                          26},//Byte2 bit2:Rear left door open
    {CalibError::CALIB_ERROR_FRONT_RIGHT_DOOR_OPEN,                        25},//Byte2 bit1:Front right door open
    {CalibError::CALIB_ERROR_FRONT_LEFT_DOOR_OPEN,                         24},//Byte2 bit0:Front left door open
    {CalibError::CALIB_ERROR_HEADBEAM_OPEN,                                23},//Byte3 bit7:head beam open
    {CalibError::CALIB_ERROR_SUSPENSION_HIGH_ABNORMAL,                     22},//Byte3 bit6:suspension high
    {CalibError::CALIB_ERROR_FRONT_WIPER_OPEN,                             21},//Byte3 bit5:Front wiper open
    {CalibError::CALIB_ERROR_POWER_OFF,                                    20},//Byte3 bit4:Power off
    {CalibError::CALIB_ERROR_VEHICLE_SPEED_NO_ZERO,                        19},//Byte3 bit3:Vehicle speed no zero
    {CalibError::CALIB_ERROR_CAMERA_IMAGE_ABNORMAL,                        18},//Byte3 bit2:Camera status abnormal
    {CalibError::CALIB_ERROR_CAMERA_INTRINSIC_ABNORMAL,                    17},//Byte3 bit1:Intrinsic invalid
    {CalibError::CALIB_ERROR_LIDAR_POINTCLOUD_ABNORMAL,                    16},//Byte3 bit0:Lindar status
    {CalibError::CALIB_ERROR_VEHICLE_INFO_ABNORMAL,                        15},//Byte4 bit7:Vehicle Configuration info
    {CalibError::CALIB_ERROR_NO_SENSOR_INSTALL,                            14},//Byte4 bit6:Sensor installation info
    {CalibError::CALIB_ERROR_TIRE_PRESSURE_ABNORMAL,                       13},//Byte4 bit5:Tire pressure
    {CalibError::CALIB_ERROR_NO_TARGET_GROUNDTRUTH,                        12},//Byte4 bit4:target groundtruth
    {CalibError::CALIB_ERROR_TIMEOUT,                                      11},//Byte4 bit3:calib time out
    {CalibError::CALIB_ERROR_DIAGNOISE_IO,                                 10},//Byte4 bit2:diagnostic input/output status
    {CalibError::CALIB_ERROR_SUSPENSION_NOT_NORMAL_LEVEL,                   9},//Byte4 bit1:suspension level status
    {CalibError::CALIB_ERROR_TARGET_DETECT_ABNORMAL,                        8},//Byte4 bit0:target detection abnormal
    // Byte5 bit6~7 is reserved
    {CalibError::CALIB_ERROR_VEHICLE_VIN_ABNORMAL,                          5},//Byte5 bit5:vehicle VIN
    {CalibError::CALIB_ERROR_PRE_CONDITION_CHASIS_PORT_ABNORMAL,            4},//Byte5 bit4:chasis port status
    {CalibError::CALIB_ERROR_PRE_CONDITION_BODY_PORT_ABNORMAL,              3},//Byte5 bit3:body port status
    {CalibError::CALIB_ERROR_CONFIG_FILE_DAMAGE,                            2},//Byte5 bit2:config file status
    {CalibError::CALIB_ERROR_INIT_FAIL,                                     1},//Byte5 bit1:init status
    {CalibError::CALIB_ERROR_RESULT_ABNORMAL,                               0} //Byte5 bit0:resut status
};

static std::map<imu_CalibError, uint8_t> imuCalibError =
{
    {imu_CalibError::CALIB_ERROR_Cali_Timeout,                              6},     // Byte0 Bit6
    {imu_CalibError::CALIB_ERROR_PowerMode,                                 5},     // Byte0 Bit5
    {imu_CalibError::CALIB_ERROR_Suspension_Level,                          4},     // Byte0 Bit4
    {imu_CalibError::CALIB_ERROR_Tyre_Pressure,                             3},     // Byte0 Bit3
    {imu_CalibError::CALIB_ERROR_Result_Out_Of_Range,                       2},     // Byte0 Bit2
    {imu_CalibError::CALIB_ERROR_Vehilcle_Not_Standstill,                   1},     // Byte0 Bit1
    {imu_CalibError::CALIB_ERROR_Signal_Invalid,                            0}      // Byte0 Bit0
};

static std::vector<SensorId> mSensorIdNum =
{
    {SensorId::FRONT_LIDAR},//FLM
    {SensorId::RIGHT_LIDAR},//FRLM
    {SensorId::LEFT_LIDAR},//FLLM
    {SensorId::SURROUND_VIEW_CAMERA_FRONT},//FCAVC
    {SensorId::SURROUND_VIEW_CAMERA_REAR},//RCAVC
    {SensorId::SURROUND_VIEW_CAMERA_LEFT},//LSAVC
    {SensorId::SURROUND_VIEW_CAMERA_RIGHT},//RSAVC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_TELE},//FLVC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE},//FWVC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_LEFT},//LFWC
    {SensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT},//RFWC
    {SensorId::SIDE_VIEW_CAMERA_REAR_LEFT},//LRWC
    {SensorId::SIDE_VIEW_CAMERA_REAR_RIGHT},//RRWC
    {SensorId::SIDE_VIEW_CAMERA_REAR} //RCC
};

DiagComGatewayClient::DiagComGatewayClient() = default;

DiagComGatewayClient::~DiagComGatewayClient()
{
    if(m_HdMapData_proxy)
    {
        m_HdMapData_proxy.reset(nullptr);
    }

    if(m_calibrationInterface_proxy)
    {
        m_calibrationInterface_proxy.reset(nullptr);
    }

    if(m_Calibration_Proxy)
    {
        m_Calibration_Proxy.reset(nullptr);
    }

    if(m_Gnss_Proxy)
    {
        m_Gnss_Proxy.reset(nullptr);
    }
}

bool DiagComGatewayClient::findAndSubscribeToHdMap()
{
    DIAG_LOG_I << "enter findAndSubscribeHdMapIf";
    bool ret{false};

    if (m_HdMapData_proxy == nullptr)
    {
        #ifdef VRTE_R2408
        const ara::com::InstanceIdentifier insIden("1");
        #else
        const ara::com::InstanceIdentifier insIden("hdmap");
        #endif

        const auto serviceHandlesResult =
            hd::map::data::proxy::Svi_HdMapDataDataTransferProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeHdMapIf(): Get proxy";
                m_HdMapData_proxy = std::make_unique<hd::map::data::proxy::Svi_HdMapDataDataTransferProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeHdMapIf(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeHdMapIf(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeHdMapIf(): server has found, not need to find";
    }

    DIAG_LOG_I << "exit findAndSubscribeHdMapIf";
    return ret;
}

bool DiagComGatewayClient::findAndSubscribeToCalib()
{
    DIAG_LOG_I << "enter findAndSubscribeCalibrationIf";
    bool ret{false};

    if (m_calibrationInterface_proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("18");
        const auto serviceHandlesResult =
            com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeCalibrationIf(): Get proxy";
                m_calibrationInterface_proxy = std::make_unique<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeCalibrationIf(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeCalibrationIf(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeCalibrationIf(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeCalibrationIf";
    return ret;
}

bool DiagComGatewayClient::findAndSubscribeToComGateway()
{
    DIAG_LOG_I << "enter findAndSubscribeCalibration";
    bool ret{false};

    if (nullptr == m_Calibration_Proxy)
    {
        #ifdef VRTE_R2408
        const ara::com::InstanceIdentifier insIden("1");
        #else
        const ara::com::InstanceIdentifier insIden("calib");
        #endif

        const auto serviceHandlesResult =
            rb::aradiaggw::proxy::CalibrationProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeCalibration(): Get proxy";
                m_Calibration_Proxy = std::make_unique<rb::aradiaggw::proxy::CalibrationProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeCalibration(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeCalibration(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeCalibration(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeCalibration";
    return ret;   
}

bool DiagComGatewayClient::findAndSubscribeToGnss()
{
    DIAG_LOG_I << "enter findAndSubscribeToGnss";
    bool ret{false};

    if (nullptr  == m_Gnss_Proxy)
    {
        #ifdef VRTE_R2408
        const ara::com::InstanceIdentifier insIden("1");
        #else
        const ara::com::InstanceIdentifier insIden("gnss");
        #endif
        const auto serviceHandlesResult =
            com::bosch::gnss::proxy::GnssDiagInfoProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeToGnss(): Get proxy";
                m_Gnss_Proxy = std::make_unique<com::bosch::gnss::proxy::GnssDiagInfoProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeToGnss(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeToGnss(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeToGnss(): server has found, not need to find";
    }

    DIAG_LOG_I << "exit findAndSubscribeToGnss";
    return ret;
}

bool DiagComGatewayClient::getHdMapAccountErrorData(uint32_t& mapError)
{
    bool isSuccess{false};
    if(!findAndSubscribeToHdMap())
    {
        DIAG_LOG_E << "[getHdMapAccountErrorData] can not find service : HdMap";
        return isSuccess;
    }

    auto hdMapInfoFuture = m_HdMapData_proxy->HdMapAccountErrorData();

    hd::map::data::OutputHdMapAccountErrorData output{};

    if(getFutureResult(output, std::move(hdMapInfoFuture), 20000)) /*PRQA S 3228 ++*/
    {
        mapError = output.ret;
        DIAG_LOG_D << "Read() get hdmap error code is " << mapError;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "HdMapAccountErrorData timeout";
    }
    return isSuccess;
}

bool DiagComGatewayClient::getEolCalibResult(std::vector<uint8_t>& status)
{
    bool isSuccess{false};
    if(!findAndSubscribeToCalib())
    {
        DIAG_LOG_E << "[getEolCalibResult] can not find service : CalibInterface ";
        return isSuccess;
    }
    std::vector<uint8_t> data;
    std::vector<uint8_t> dt;

    auto calibrationFuture = m_calibrationInterface_proxy->EolCalibResultGet();
    com::bosch::wave3::calibration::OutputEolCalibResultGet output{};

    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto retdata = output.ret;
        DIAG_LOG_I << "retdata.res value" << static_cast<uint8_t>(retdata.res);
        if(com::bosch::wave3::calibration::result::kSuccess == retdata.res)
        {
            const auto retids = convertSensorId(retdata.data.sensor_ids);//Sensor id config
            DIAG_LOG_I << "retids value" << static_cast<uint16_t>(retids);
            data.push_back(static_cast<uint8_t>((retids)>>8));
            data.push_back(static_cast<uint8_t>((retids)));

            const auto retcaliberror = convertCameraCalibError(retdata.data.eol_calib_errors);//calib error status
            DIAG_LOG_I << "retcaliberror value" << static_cast<uint32_t>(retcaliberror);
            data.push_back(static_cast<uint8_t>((retcaliberror)>>24));
            data.push_back(static_cast<uint8_t>((retcaliberror)>>16));
            data.push_back(static_cast<uint8_t>((retcaliberror)>>8));
            data.push_back(static_cast<uint8_t>(retcaliberror));

            if (retdata.data.delta_sensor_extrinsics.size() != 0)
            {
                for(uint8_t i = 0; i < static_cast<uint8_t>(mSensorIdNum.size());i++)   /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
                {
                    DIAG_LOG_I << "sensor id" << static_cast<uint8_t>(mSensorIdNum[i]);
                    const auto iter = std::find(retdata.data.sensor_ids.begin(), retdata.data.sensor_ids.end(), mSensorIdNum[i]);
                    if(iter != retdata.data.sensor_ids.end())
                    {
                        const uint8_t index = static_cast<uint8_t>(iter - retdata.data.sensor_ids.begin());
                        convertVectorSensorToVectorU8(retdata.data.delta_sensor_extrinsics[index],retdata.data.eol_calib_statuses[index],dt);//Sensor extrinsics
                    }
                    else
                    {
                        // sensor not calib
                        constexpr DeltaSensorExtrinsic default_value = {0, 0, 0, 0, 0, 0};
                        convertVectorSensorToVectorU8(default_value, ResultStatus::XXTRINSIC_VALID, dt);
                    }
                    data.insert(data.end(),dt.begin(),dt.end());    /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
                }
                DIAG_LOG_I << "retdata.res size"<< data.size();
                status.assign(data.begin(), data.end());
                isSuccess = true;
            }
            else
            {
                DIAG_LOG_E << "retdata.data.delta_sensor_extrinsics is empty";
            }
        }
        else
        {
            DIAG_LOG_E << "ret error value"<< (static_cast<uint8_t>(retdata.res));
        }
    }
    else
    {
        DIAG_LOG_E << "getEolCalibResult timeout";
    }
    
    return isSuccess;
}

bool DiagComGatewayClient::getImuCalibResult(std::vector<uint8_t>& status)
{
    bool isSuccess{false};
    if(!findAndSubscribeToCalib())
    {
        DIAG_LOG_E << "[getEolCalibResult] can not find service : CalibInterface ";
        return isSuccess;
    }
    std::vector<uint8_t> data;
    const std::vector<uint8_t> dt;

    auto imuCalibFuture = m_calibrationInterface_proxy->IMU_Calibrate_ParameterGet();
    com::bosch::wave3::calibration::OutputIMU_Calibrate_ParameterGet output{};
    if(getFutureResult(output, std::move(imuCalibFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto& retData = output.ret;
        DIAG_LOG_I << "retData.res value" << static_cast<uint8_t>(retData.res);
        if (retData.res == com::bosch::wave3::calibration::result::kSuccess)
        {
            // calib error
            const auto calibError = convertImuCalibError(retData.data.calib_errors);
            data.push_back(static_cast<uint8_t>(calibError));       // imu calib error only has one byte
            // calib status
            data.push_back(static_cast<uint8_t>(retData.data.code));
            // parameters
            const uint16_t roll_u16 = convertdoubleRxRyRzToUint16_t(retData.data.roll);
            DIAG_LOG_D << "roll raw value: " << retData.data.roll << " U16 value: " << roll_u16;
            data.push_back(static_cast<uint8_t>(roll_u16>>8));
            data.push_back(static_cast<uint8_t>(roll_u16));
            const uint16_t pitch_u16 = convertdoubleRxRyRzToUint16_t(retData.data.pitch);
            DIAG_LOG_D << "pitch raw value: " << retData.data.pitch << " U16 value: " << pitch_u16;
            data.push_back(static_cast<uint8_t>(pitch_u16>>8));
            data.push_back(static_cast<uint8_t>(pitch_u16));
            const uint16_t yaw_u16 = convertdoubleRxRyRzToUint16_t(retData.data.yaw);
            DIAG_LOG_D << "yaw raw value: " << retData.data.yaw << " U16 value: " << yaw_u16;
            data.push_back(static_cast<uint8_t>(yaw_u16>>8));
            data.push_back(static_cast<uint8_t>(yaw_u16));
            status.assign(data.begin(), data.end());
            isSuccess = true;
        }
        else
        {
            DIAG_LOG_E << "IMU_Calibrate_ParameterGet res error";
        }
    }
    else
    {
        DIAG_LOG_E << "IMU_Calibrate_ParameterGet timeout";
    }

    return isSuccess;
}

uint16_t DiagComGatewayClient::convertSensorId(const std::vector<SensorId>& ids)
{
    uint16_t ret_value = 0;

    DIAG_LOG_I << "ids size" << static_cast<uint8_t>(ids.size());
    DIAG_LOG_I << "ids[0] value" << static_cast<uint8_t>(ids[0]);

    for(const auto& id : ids)
    {

        const auto iter = mSensorIdList.find(id);     /*PRQA S 3000 # RB_DEVIATION_PJ-W3_qac_3000*/

        if(iter != mSensorIdList.end())
        {
            DIAG_LOG_I << "mSensorIdList first" << static_cast<uint8_t>(iter->first)
                                << "mSensorIdList second" << static_cast<uint8_t>(iter->second);
            ret_value = static_cast<uint16_t>(ret_value | (1u << (iter->second)));      // for compile warning: conversion from 'unsigned int' to 'uint16_t'
        }
        else
        {
            DIAG_LOG_I << "mSensorIdList find error " << static_cast<uint8_t>(id);    /*PRQA S 3000 # RB_DEVIATION_PJ-W3_qac_3000*/
        }
    }

    DIAG_LOG_I << "sensor id value" << ara::log::HexFormat(ret_value);
    return ret_value;
}

uint32_t DiagComGatewayClient::convertCameraCalibError(const std::vector<CalibError>& calibError)
{
    uint32_t ret_value = 0;
    DIAG_LOG_I << "calibError size" << static_cast<uint8_t>(calibError.size());

    for(const auto& error : calibError)
    {
        const auto iter = cameraCalibError.find(error);        /*PRQA S 3000 # RB_DEVIATION_PJ-W3_qac_3000*/

        if(iter != cameraCalibError.end())
        {
            DIAG_LOG_I << "cameraCalibError first" << static_cast<uint8_t>(iter->first)
                                << "cameraCalibError second" << static_cast<uint8_t>(iter->second);
            ret_value |= (1u << (iter->second));
        }
        else
        {
            DIAG_LOG_I << "cameraCalibError find error " << static_cast<uint8_t>(error);   /*PRQA S 3000 # RB_DEVIATION_PJ-W3_qac_3000*/
        }
    }
    DIAG_LOG_I << "cameraCalibError value" << ara::log::HexFormat(ret_value);
    return ret_value;
}

uint32_t DiagComGatewayClient::convertImuCalibError(const std::vector<imu_CalibError>& imu_calibError)
{
    uint32_t ret_value = 0;
    DIAG_LOG_I << "imu_calibError size" << static_cast<uint8_t>(imu_calibError.size());

    for(const auto& error : imu_calibError)
    {
        const auto iter = imuCalibError.find(error);        /*PRQA S 3000 # RB_DEVIATION_PJ-W3_qac_3000*/

        if(iter != imuCalibError.end())
        {
            DIAG_LOG_I << "imuCalibError first" << static_cast<uint8_t>(iter->first)
                                << "imuCalibError second" << static_cast<uint8_t>(iter->second);
            ret_value |= (1u << (iter->second));
        }
        else
        {
            DIAG_LOG_I << "imuCalibError find error " << static_cast<uint8_t>(error);   /*PRQA S 3000 # RB_DEVIATION_PJ-W3_qac_3000*/
        }
    }
    DIAG_LOG_I << "imuCalibError value" << ara::log::HexFormat(ret_value);
    return ret_value;
}

void DiagComGatewayClient::convertVectorSensorToVectorU8(const DeltaSensorExtrinsic& input, const ResultStatus& input1,std::vector<uint8_t>& output)
{
    output.clear();
    output.push_back(static_cast<uint8_t>(input1));
    DIAG_LOG_I << "ResultStatus value"<< ara::log::HexFormat(static_cast<uint8_t>(input1));
    DIAG_LOG_I << "delta_roll = "<< input.delta_roll << "delta_pitch = "<< input.delta_pitch << "delta_yaw = "<< input.delta_yaw;
    DIAG_LOG_I << "delta_x = "<< input.delta_x << "delta_y = "<< input.delta_y << "delta_z = "<< input.delta_z;
    output.push_back(static_cast<uint8_t>(convertdoubleRxRyRzToUint16_t(input.delta_roll)>>8));
    output.push_back(static_cast<uint8_t>(convertdoubleRxRyRzToUint16_t(input.delta_roll)));
    output.push_back(static_cast<uint8_t>(convertdoubleRxRyRzToUint16_t(input.delta_pitch)>>8));
    output.push_back(static_cast<uint8_t>(convertdoubleRxRyRzToUint16_t(input.delta_pitch)));
    output.push_back(static_cast<uint8_t>(convertdoubleRxRyRzToUint16_t(input.delta_yaw)>>8));
    output.push_back(static_cast<uint8_t>(convertdoubleRxRyRzToUint16_t(input.delta_yaw)));
    output.push_back(static_cast<uint8_t>(convertdoubleTxTyTzToUint16_t(input.delta_x)>>8));
    output.push_back(static_cast<uint8_t>(convertdoubleTxTyTzToUint16_t(input.delta_x)));
    output.push_back(static_cast<uint8_t>(convertdoubleTxTyTzToUint16_t(input.delta_y)>>8));
    output.push_back(static_cast<uint8_t>(convertdoubleTxTyTzToUint16_t(input.delta_y)));
    output.push_back(static_cast<uint8_t>(convertdoubleTxTyTzToUint16_t(input.delta_z)>>8));
    output.push_back(static_cast<uint8_t>(convertdoubleTxTyTzToUint16_t(input.delta_z)));
    DIAG_LOG_D << "convertVectorSensorToVectorU8() output = " << Diag::bin2hexstr(output, true);
}

uint16_t DiagComGatewayClient::convertdoubleRxRyRzToUint16_t(const double& in)    /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/   /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint16_t ret = 0;
    ret = static_cast<uint16_t>(std::round((in+10.0)/0.001));  /*PRQA S 3132 # RB_DEVIATION_PJ-W3_qac_3132*/ /*PRQA S 3015 # RB_DEVIATION_PJ-W3_qac_3015*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/

    return ret;
}

uint16_t DiagComGatewayClient::convertdoubleTxTyTzToUint16_t(const double& in)    /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/   /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint16_t ret = 0;

    ret = static_cast<uint16_t>(std::round((in+200.0)/1.0));  /*PRQA S 3132 # RB_DEVIATION_PJ-W3_qac_3132*/ /*PRQA S 3015 # RB_DEVIATION_PJ-W3_qac_3015*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/

    return ret;
}

bool DiagComGatewayClient::calibrationEolAlignment(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& eolcalibresult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationEolAlignment] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseResponse result{};
    
    if(!CaliabrationVRequest(RoutineID::EOL_CALIBRATION,SubFunction::START_ROUTINE, sensorinfo, result))
    {
        DIAG_LOG_E << "[calibrationEolAlignment] can not find service : CalibInterface ";
    }
    else
    {
        eolcalibresult.assign(sensorinfo.begin(),sensorinfo.end());
        const uint8_t verification = result.is_verification ? 0u : 1u;
        eolcalibresult.push_back(verification);
        isSuccess = true;
    }
    
    return isSuccess;
}

bool DiagComGatewayClient::calibrationEolAlignmentResult(std::vector<uint8_t>& eolcalibresult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationEolAlignment] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseRequest v_req{
        RoutineID::RI_UNKNOWN,      // routine_id
        SubFunction::SF_UNCONFIG,   // sub_function
        {GwSensorId::SI_UNKNOWN},   // sensor_ids
        0u,                         // room_number
        0u,                         // target_ids
        0u                          // fatory_id
    };

    v_req.routine_id = RoutineID::EOL_CALIBRATION;
    v_req.sub_function = SubFunction::REQUEST_ROUTINE_RESULTS;
    
    std::vector<uint8_t> data(16, 0xff);

    auto calibrationFuture = m_Calibration_Proxy->calibration(std::move(v_req));
    
    rb::aradiaggw::Outputcalibration output{};

    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto results = output.ret;

        DIAG_LOG_D << "res.calib_size is " << results.calib_status.size();
        if(results.calib_status.size() != 0)
        {
            for(uint8_t i = 0; i < static_cast<uint8_t>(results.calib_status.size()); i++)  /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
            {
                data[static_cast<uint8_t>(results.sensor_ids[i])] = CalibrationResult(results.calib_status[i]);
            }
            DIAG_LOG_D << "data is " << Diag::bin2hexstr(data, true);
            eolcalibresult.push_back((static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::IMU)] << 6) & 0xC0)
                |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::FRONT_LIDAR)] << 4) & 0x30)
                |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::RIGHT_LIDAR)] << 2) & 0x0C)
                |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::LEFT_LIDAR)]) & 0x03));
            eolcalibresult.push_back((static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_FRONT)] << 6) & 0xC0)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_REAR)] << 4) & 0x30)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_LEFT)] << 2) & 0x0C)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_RIGHT)]) & 0x03));
            eolcalibresult.push_back(static_cast<uint8_t>(0x00) //bit7-bit6 reserved
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_TELE)] << 4) & 0x30)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_WIDE)] << 2) & 0x0C)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_LEFT)])& 0x03));
            eolcalibresult.push_back((static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT)] << 6) & 0xC0)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR_LEFT)] << 4) & 0x30)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR_RIGHT)] << 2) & 0x0C)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR)]) & 0x03));
            DIAG_LOG_D << "results.all_calib_status is " << static_cast<uint8_t>(results.all_calib_status);
            eolcalibresult.push_back(static_cast<uint8_t>(CalibrationOverAllResult(results.all_calib_status)));//all calibration status
            isSuccess = true;
        }
        else
        {
            DIAG_LOG_E << "res.calib_status error size 0" ;
        }
    }
    else
    {
        DIAG_LOG_E << "calibrationEolAlignmentResult timeout";  
    }
    return isSuccess;
}

bool DiagComGatewayClient::calibrationAfterSaleAlignment(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& salecalibresult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationAfterSaleAlignment] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseResponse result{};
    
    if(!CaliabrationVRequest(RoutineID::AFTERSALES_CALIBRATION,SubFunction::START_ROUTINE, sensorinfo, result))
    {
        DIAG_LOG_E << "[calibrationAfterSaleAlignment] can not find service : CalibInterface ";
    }
    else
    {
        salecalibresult.assign(sensorinfo.begin(),sensorinfo.end());
        const uint8_t verification = result.is_verification ? 0u : 1u;
        salecalibresult.push_back(verification);
        isSuccess = true;
    }

    return isSuccess; 
}

bool DiagComGatewayClient::calibrationAfterSaleAlignmentResult(std::vector<uint8_t>& salecalibresult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationAfterSaleAlignmentResult] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseRequest v_req{
        RoutineID::RI_UNKNOWN,      // routine_id
        SubFunction::SF_UNCONFIG,   // sub_function
        {GwSensorId::SI_UNKNOWN},   // sensor_ids
        0u,                         // room_number
        0u,                         // target_ids
        0u                          // fatory_id
    };

    std::vector<uint8_t> data(16, 0xff);

    v_req.routine_id = RoutineID::AFTERSALES_CALIBRATION;
    v_req.sub_function = SubFunction::REQUEST_ROUTINE_RESULTS;


    auto calibrationFuture = m_Calibration_Proxy->calibration(std::move(v_req));
    rb::aradiaggw::Outputcalibration output{};
    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto results = output.ret;

        DIAG_LOG_D << "res.calib_size is " << results.calib_status.size();
        if(results.calib_status.size() != 0)
        {
            for(uint8_t i = 0; i < static_cast<uint8_t>(results.calib_status.size()); i++)  /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
            {
                data[static_cast<uint8_t>(results.sensor_ids[i])] = CalibrationResult(results.calib_status[i]);
            }
            DIAG_LOG_D << "data is " << Diag::bin2hexstr(data, true);
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::FRONT_LIDAR)]) & 0x07));
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::RIGHT_LIDAR)] << 3) & 0x38)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::LEFT_LIDAR)]) & 0x07));
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_FRONT)] << 3) & 0x38)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_REAR)]) & 0x07));
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_LEFT)] << 3) & 0x38)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_RIGHT)]) & 0x07));
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_TELE)] << 3) & 0x38)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_WIDE)]) & 0x07));
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_LEFT)] << 3) & 0x38)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT)]) & 0x07));
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR_LEFT)] << 3) & 0x38)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR_RIGHT)]) & 0x07));
            salecalibresult.push_back((static_cast<uint8_t>(0x00))
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR)]) & 0x07));
            DIAG_LOG_D << "results.all_calib_status is " << static_cast<uint8_t>(results.all_calib_status);
            salecalibresult.push_back(static_cast<uint8_t>(CalibrationOverAllResult(results.all_calib_status)));//all calibration status
            isSuccess = true;
        }
        else
        {
            DIAG_LOG_E << "res.calib_status error size 0" ;
        }
    }
    else
    {
        DIAG_LOG_E << "calibration timeout";
    }

    return isSuccess;
}

bool DiagComGatewayClient::calibrationTargetInquire(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& inquireresult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationTargetInquire] can not find service : CalibInterface ";
        return isSuccess;
    }

    std::vector<uint8_t> dt(6,0);
    DignoseResponse ret{};
    
    if(!CaliabrationVRequest(RoutineID::TARGET_INQUIRE,SubFunction::START_ROUTINE, sensorinfo, ret))
    {
        DIAG_LOG_E << "[calibrationTargetInquire] can not find service : CalibInterface ";
    }
    else
    {
        if((ret.side_targets.size()!=0)&&(ret.surround_targets.size()!= 0))
        {
            DIAG_LOG_D << "ret.side_targets is " << Diag::bin2hexstr(ret.side_targets, true);
            DIAG_LOG_D << "ret.surround_targets is " << Diag::bin2hexstr(ret.surround_targets, true);
            for(uint8_t i = 0; i < dt.size()-1;i++)     /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
            {
                dt[i] = static_cast<uint8_t>(               /*PRQA S 3135 ++*/
                        (static_cast<uint8_t>((ret.side_targets[i*8]) & 0x01u)) |
                        (static_cast<uint8_t>(((ret.side_targets[i*8+1])<<1) & 0x02u)) |
                        (static_cast<uint8_t>(((ret.side_targets[i*8+2])<<2) & 0x04u)) |
                        (static_cast<uint8_t>(((ret.side_targets[i*8+3])<<3) & 0x08u)) |
                        (static_cast<uint8_t>(((ret.side_targets[i*8+4])<<4) & 0x10u)) |
                        (static_cast<uint8_t>(((ret.side_targets[i*8+5])<<5) & 0x20u)) |
                        (static_cast<uint8_t>(((ret.side_targets[i*8+6])<<6) & 0x40u)) |
                        (static_cast<uint8_t>(((ret.side_targets[i*8+7])<<7) & 0x80u)));
            }

            dt[5] = static_cast<uint8_t>(
                    ((ret.surround_targets[0]) & 0x01) |
                    (((ret.surround_targets[1])<<1) & 0x02) |
                    (((ret.surround_targets[2])<<2) & 0x04) |
                    (((ret.surround_targets[3])<<3) & 0x08));

            const uint8_t verification = ret.is_verification ? 0u : 1u;
            inquireresult.push_back(verification);
            inquireresult.insert(inquireresult.end(), dt.begin(), dt.end());  /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
            isSuccess = true;
        }
        else
        {
            DIAG_LOG_E << "res.calib_status error size 0" ;
        }
    }

    return isSuccess;
}

bool DiagComGatewayClient::calibrationDynamicAlignment(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& dynamicresult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationDynamicAlignment] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseResponse result{};
    
    if(!CaliabrationVRequest(RoutineID::ONLINE_CALIBRATION,SubFunction::START_ROUTINE, sensorinfo, result))
    {
        DIAG_LOG_E << "[calibrationAfterSaleAlignment] can not find service : CalibInterface ";
    }
    else
    {
        dynamicresult.assign(sensorinfo.begin(),sensorinfo.end());
        const uint8_t verification = result.is_verification ? 0u : 1u;
        dynamicresult.push_back(verification);
        isSuccess = true;
    }

    return isSuccess;
}

bool DiagComGatewayClient::calibrationDynamicAlignmentResult(std::vector<uint8_t>& dynamiccalibresult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationDynamicAlignmentResult] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseRequest v_req{
        RoutineID::RI_UNKNOWN,      // routine_id
        SubFunction::SF_UNCONFIG,   // sub_function
        {GwSensorId::SI_UNKNOWN},   // sensor_ids
        0u,                         // room_number
        0u,                         // target_ids
        0u                          // fatory_id
    };

    v_req.routine_id = RoutineID::ONLINE_CALIBRATION;
    v_req.sub_function = SubFunction::REQUEST_ROUTINE_RESULTS;

    std::vector<uint8_t> data(16, 0xff);

    auto calibrationFuture = m_Calibration_Proxy->calibration(std::move(v_req));
    rb::aradiaggw::Outputcalibration output{};
    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto results = output.ret;

        DIAG_LOG_D << "res.calib_size is " << results.calib_status.size();
        if(results.calib_status.size() != 0)
        {
            for(uint8_t i = 0; i < static_cast<uint8_t>(results.calib_status.size()); i++)  /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
            {
                data[static_cast<uint8_t>(results.sensor_ids[i])] = CalibrationResult(results.calib_status[i]);
            }
            DIAG_LOG_D << "data is " << Diag::bin2hexstr(data, true);
            dynamiccalibresult.push_back((static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::IMU)] << 6) & 0xC0)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::FRONT_LIDAR)] << 4) & 0x30)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::RIGHT_LIDAR)] << 2) & 0x0C)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::LEFT_LIDAR)]) & 0x03));
            dynamiccalibresult.push_back((static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_FRONT)] << 6) & 0xC0)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_REAR)] << 4) & 0x30)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_LEFT)] << 2) & 0x0C)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SURROUND_VIEW_CAMERA_RIGHT)]) & 0x03));
            dynamiccalibresult.push_back(static_cast<uint8_t>(0x00) //bit7-bit6 reserved
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_TELE)] << 4) & 0x30)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_WIDE)] << 2) & 0x0C)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_LEFT)])& 0x03));
            dynamiccalibresult.push_back((static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT)] << 6) & 0xC0)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR_LEFT)] << 4) & 0x30)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR_RIGHT)] << 2) & 0x0C)
                    |(static_cast<uint8_t>(data[static_cast<uint8_t>(GwSensorId::SIDE_VIEW_CAMERA_REAR)]) & 0x03));
            DIAG_LOG_D << "results.all_calib_status is " << static_cast<uint8_t>(results.all_calib_status);
            dynamiccalibresult.push_back(static_cast<uint8_t>(CalibrationOverAllResult(results.all_calib_status)));//all calibration status
            isSuccess = true;
        }
        else
        {
            DIAG_LOG_E << "res.calib_status error size 0" ;
        }
    }
    else
    {
        DIAG_LOG_E << "calibration timeout";
    }

    return isSuccess;
}

bool DiagComGatewayClient::calibrationTargetColliection(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& colliectionResult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationTargetColliection] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseRequest v_req{
        RoutineID::RI_UNKNOWN,      // routine_id
        SubFunction::SF_UNCONFIG,   // sub_function
        {},                         // sensor_ids
        0u,                         // room_number
        0u,                         // target_ids
        0u                          // fatory_id
    };
    v_req.routine_id = RoutineID::TARGET_CAPTURE;
    v_req.sub_function = SubFunction::START_ROUTINE;
    v_req.target_ids = sensorinfo[0];

    auto calibrationFuture = m_Calibration_Proxy->calibration(std::move(v_req));
    rb::aradiaggw::Outputcalibration output{};

    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto& result = output.ret;
        const uint8_t verification = result.is_verification ? 0u : 1u;
        DIAG_LOG_D << "vResult.is_verification" << verification;
        colliectionResult.push_back(sensorinfo[0]);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Start() calibration Colliection timeout";
    }

    return isSuccess;  
}

bool DiagComGatewayClient::calibrationTargetColliectionResult(std::vector<uint8_t>& colliectionResult)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationTargetColliection] can not find service : CalibInterface ";
        return isSuccess;
    }

    DignoseRequest v_req{
        RoutineID::RI_UNKNOWN,      // routine_id
        SubFunction::SF_UNCONFIG,   // sub_function
        {GwSensorId::SI_UNKNOWN},   // sensor_ids
        0u,                         // room_number
        0u,                         // target_ids
        0u                          // fatory_id
    };

    v_req.routine_id = RoutineID::TARGET_CAPTURE;
    v_req.sub_function = SubFunction::REQUEST_ROUTINE_RESULTS;

    auto calibrationFuture = m_Calibration_Proxy->calibration(std::move(v_req));
    rb::aradiaggw::Outputcalibration output{};
    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto& results = output.ret;
        DIAG_LOG_D << "vResult.is_capture_success" << static_cast<uint8_t>(results.is_capture_success);
        colliectionResult.push_back(static_cast<uint8_t>(results.is_capture_success));
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "calibration timeout";
    }

    return isSuccess;
}

bool DiagComGatewayClient::CaliabrationVRequest(RoutineID id, SubFunction sub, const std::vector<uint8_t>& dt, DignoseResponse& vResult)
{
    DignoseRequest v_req{
        RoutineID::RI_UNKNOWN,      // routine_id
        SubFunction::SF_UNCONFIG,   // sub_function
        {GwSensorId::SI_UNKNOWN},   // sensor_ids
        0u,                         // room_number
        0u,                         // target_ids
        0u                          // fatory_id
    };
    bool ret = false;

    v_req.routine_id = id;
    v_req.sub_function = sub;
    v_req.sensor_ids.erase(v_req.sensor_ids.begin(),v_req.sensor_ids.end());    /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/

    if(0x01 == ((dt[0]>>7) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SI_UNKNOWN);//IMU
    }

    if(0x01 == ((dt[0]>>6) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::IMU);//IMU
    }

    if(0x01 == ((dt[0]>>5) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::FRONT_LIDAR);//FLM
    }

    if(0x01 == ((dt[0]>>4) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::RIGHT_LIDAR);//FRLM
    }

    if(0x01 == ((dt[0]>>3) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::LEFT_LIDAR);//FLLM
    }

    if(0x01 == ((dt[0]>>2) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SURROUND_VIEW_CAMERA_FRONT);//FCAVC
    }

    if(0x01 == ((dt[0]>>1) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SURROUND_VIEW_CAMERA_REAR);//RCAVC
    }

    if(0x01 == (dt[0] & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SURROUND_VIEW_CAMERA_LEFT);//LSAVC
    }

    if(0x01 == ((dt[1]>>7) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SURROUND_VIEW_CAMERA_RIGHT);//RSAVC
    }

    if(0x01 == ((dt[1]>>6) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SIDE_VIEW_CAMERA_FRONT_TELE);//FLVC
    }

    if(0x01 == ((dt[1]>>5) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SIDE_VIEW_CAMERA_FRONT_WIDE);//FWVC
    }

    if(0x01 == ((dt[1]>>4) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SIDE_VIEW_CAMERA_FRONT_LEFT);//LFWC
    }

    if(0x01 == ((dt[1]>>3) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT);//RFWC
    }

    if(0x01 == ((dt[1]>>2) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SIDE_VIEW_CAMERA_REAR_LEFT);//LRWC
    }

    if(0x01 == ((dt[1]>>1) & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SIDE_VIEW_CAMERA_REAR_RIGHT);//RRWC
    }

    if(0x01 == (dt[1] & 0x01))
    {
        v_req.sensor_ids.push_back(GwSensorId::SIDE_VIEW_CAMERA_REAR);//RCC
    }

    if(dt.size() > 2)
    {
        v_req.room_number = dt[2];//EOL Alignment room number
    }
    DIAG_LOG_D << "dt is " << Diag::bin2hexstr(dt, true);

    DIAG_LOG_I << "v_req.routine_id" << static_cast<uint8_t>(v_req.routine_id)
                        << "v_req.sub_function" << static_cast<uint8_t>(v_req.sub_function)
                        << "v_req.sensor_ids 0" << static_cast<uint8_t>(v_req.sensor_ids[0])
                        << "v_req.sensor_ids 1" << static_cast<uint8_t>(v_req.sensor_ids[1])
                        << "v_req.room_number" << static_cast<uint8_t>(v_req.room_number);

    auto calibrationFuture = m_Calibration_Proxy->calibration(std::move(v_req));
    rb::aradiaggw::Outputcalibration output{};

    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        vResult = output.ret;

        DIAG_LOG_D << "vResult.routine_id()" << static_cast<uint8_t>(vResult.routine_id);
        DIAG_LOG_D << "vResult.sub_function" << static_cast<uint8_t>(vResult.sub_function);
        DIAG_LOG_D << "vResult.is_verification" << static_cast<uint8_t>(vResult.is_verification);
        ret = true;
    }
    else
    {
        DIAG_LOG_E << "CaliabrationVRequest timeout";
    }
    return ret;
}

uint8_t DiagComGatewayClient::CalibrationResult(CalibStatus st)       /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint8_t ret = 0x03;  // default is unconfig
    switch (st)
    {
        case CalibStatus::CALIB_SUCCESS:
        {
            ret = 0x00; //calibration success
            break;
        }
        case CalibStatus::ON_CALIB:
        {
            ret = 0x01; //on calibration
            break;
        }
        case CalibStatus::CALIB_FAIL:
        {
            ret = 0x02; //calibration failed
            break;
        }
        case CalibStatus::UNCONFIG:
        {
            ret = 0x03; //no configuration
            break;
        }
        case CalibStatus::AFTERSALES_FAIL:
        {
            ret = 0x04; //after sales failed
            break;
        }
        default:
        {
            break;
        }
    }

    return ret;
}

uint8_t DiagComGatewayClient::CalibrationOverAllResult(CalibStatus st)        /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint8_t ret = 0x02;  // default is failed
    switch (st)
    {
        case CalibStatus::CALIB_SUCCESS:
        {
            ret = 0x00; //calibration success
            break;
        }
        case CalibStatus::ON_CALIB:
        {
            ret = 0x01; //on calibration
            break;
        }
        case CalibStatus::CALIB_FAIL:
        {
            ret = 0x02; //calibration failed
            break;
        }
        case CalibStatus::AFTERSALES_FAIL:
        {
            ret = 0x03; //after sales failed
            break;
        }
        default:
        {
            break;
        }
    }

    return ret;
}

bool DiagComGatewayClient::getGnssInfo(std::vector<uint8_t>& gnssInfo)
{
    bool isSuccess{false};
    if(!findAndSubscribeToGnss())
    {
        DIAG_LOG_E << "[findAndSubscribeToGnss] can not find service : gnssInterface ";
        return isSuccess;
    }

    auto info = m_Gnss_Proxy->getGnssInfo();

    com::bosch::gnss::OutputgetGnssInfo output{};

    if(getFutureResult(output, std::move(info), 20000)) /*PRQA S 3228 ++*/
    {
        const auto& dt = output.gnssdata;

        DIAG_LOG_D << "gnss num satellite" << (dt.m_gnss_num_sats);
        DIAG_LOG_D << "gnss num satellite used" << (dt.m_gnss_num_sats_used);
        DIAG_LOG_D << "gnss used snr avg" << (dt.m_snr_avg);
        DIAG_LOG_D << "gnss pos types" << (dt.m_pos_type);
        DIAG_LOG_D << "gnss latitude" << (dt.m_longitude);
        DIAG_LOG_D << "gnss latitude" << (dt.m_latitude);
        DIAG_LOG_D << "gnss antenna status" << (dt.gnss_antenna_status);

        gnssInfo.push_back(dt.m_gnss_num_sats);
        gnssInfo.push_back(dt.m_gnss_num_sats_used);
        gnssInfo.push_back(dt.m_snr_avg);
        gnssInfo.push_back(dt.m_pos_type);
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslongitudeToUint32_t(dt.m_longitude) >> 24));
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslongitudeToUint32_t(dt.m_longitude) >> 16));
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslongitudeToUint32_t(dt.m_longitude) >> 8));
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslongitudeToUint32_t(dt.m_longitude)));
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslatitudeToUint32_t(dt.m_latitude)>>24));
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslatitudeToUint32_t(dt.m_latitude)>>16));
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslatitudeToUint32_t(dt.m_latitude)>>8));
        gnssInfo.push_back(static_cast<uint8_t>(convertdoubleGnsslatitudeToUint32_t(dt.m_latitude)));
        gnssInfo.push_back(dt.gnss_antenna_status);

        DIAG_LOG_D << "gnssInfo raw data is " << Diag::bin2hexstr(gnssInfo, true);

        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "CaliabrationVRequest timeout";
    }

    return isSuccess;
}

bool DiagComGatewayClient::getImuInfo(std::vector<uint8_t>& imuInfo)
{
    bool isSuccess{false};
    if(!findAndSubscribeToGnss())
    {
        DIAG_LOG_E << "[findAndSubscribeToGnss] can not find service : gnssInterface ";
        return isSuccess;
    }

    auto info = m_Gnss_Proxy->getImuInfo();

    com::bosch::gnss::OutputgetImuInfo output{};

    if(getFutureResult(output, std::move(info), 20000)) /*PRQA S 3228 ++*/
    {
        const auto& dt = output.imudata;

        DIAG_LOG_D  << "Gyro res gyro x: " << dt.angular_velocity[0]
                    << "Gyro res gyro y:" << dt.angular_velocity[1]
                    << "Gyro res gyro z:" << dt.angular_velocity[2];

        DIAG_LOG_D  << "Accele res accele x: " << dt.linear_acceleration[0]
                    << "Accele res accele y:" << dt.linear_acceleration[1]
                    << "Accele res accele z:" << dt.linear_acceleration[2];

        DIAG_LOG_D << "IMU Status" << dt.imu_status;

        imuInfo.push_back(static_cast<uint8_t>(convertdoubleGyroxyzToUint16_t(dt.angular_velocity[0])>> 8));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleGyroxyzToUint16_t(dt.angular_velocity[0])));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleGyroxyzToUint16_t(dt.angular_velocity[1])>> 8));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleGyroxyzToUint16_t(dt.angular_velocity[1])));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleGyroxyzToUint16_t(dt.angular_velocity[2])>> 8));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleGyroxyzToUint16_t(dt.angular_velocity[2])));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[0])>> 24));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[0])>> 16));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[0])>> 8));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[0])));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[1])>> 24));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[1])>> 16));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[1])>> 8));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[1])));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[2])>> 24));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[2])>> 16));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[2])>> 8));
        imuInfo.push_back(static_cast<uint8_t>(convertdoubleAccxyzToUint32_t(dt.linear_acceleration[2])));
        imuInfo.push_back(dt.imu_status);

        DIAG_LOG_D << "gnssInfo raw data is " << Diag::bin2hexstr(imuInfo, true);

        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "CaliabrationVRequest timeout";
    }

    return isSuccess;
}

uint32_t DiagComGatewayClient::convertdoubleGnsslongitudeToUint32_t(const double& in)    /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/   /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint32_t ret = 0;
    ret = static_cast<uint32_t>(std::round((in+180.0f)/0.001));  /*PRQA S 3132 # RB_DEVIATION_PJ-W3_qac_3132*/ /*PRQA S 3015 # RB_DEVIATION_PJ-W3_qac_3015*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/
    // DIAG_LOG_I << "const double value" << in << "convert ret value"<< ara::log::HexFormat(ret);
    return ret;
}

uint32_t DiagComGatewayClient::convertdoubleGnsslatitudeToUint32_t(const double& in)    /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/   /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint32_t ret = 0;

    ret = static_cast<uint32_t>(std::round((in+90.0f)/0.001));  /*PRQA S 3132 # RB_DEVIATION_PJ-W3_qac_3132*/ /*PRQA S 3015 # RB_DEVIATION_PJ-W3_qac_3015*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/
    // DIAG_LOG_I << "const double value" << in << "convert ret value"<< ara::log::HexFormat(ret);
    return ret;
}

uint16_t DiagComGatewayClient::convertdoubleGyroxyzToUint16_t(const double& in)    /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/   /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint16_t ret = 0;
    ret = static_cast<uint16_t>(std::round((in+5.235f)/0.001));  /*PRQA S 3132 # RB_DEVIATION_PJ-W3_qac_3132*/ /*PRQA S 3015 # RB_DEVIATION_PJ-W3_qac_3015*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/
    // DIAG_LOG_I << "const double value" << in << "convert ret value"<< ara::log::HexFormat(ret);
    return ret;
}

uint32_t DiagComGatewayClient::convertdoubleAccxyzToUint32_t(const double& in)    /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/   /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    uint32_t ret = 0;

    ret = static_cast<uint32_t>(std::round((in+60.0f)/0.001));  /*PRQA S 3132 # RB_DEVIATION_PJ-W3_qac_3132*/ /*PRQA S 3015 # RB_DEVIATION_PJ-W3_qac_3015*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/
    // DIAG_LOG_I << "const double value" << in << "convert ret value"<< ara::log::HexFormat(ret);
    return ret;
}

bool DiagComGatewayClient::getGnssLBandInfo(std::vector<uint8_t>& data)
{
    bool isSuccess{false};
    if(!findAndSubscribeToGnss())
    {
        DIAG_LOG_E << "[findAndSubscribeToGnss] can not find service : gnssInterface ";
        return isSuccess;
    }

    auto info = m_Gnss_Proxy->getGnssLBandInfo();

    com::bosch::gnss::OutputgetGnssLBandInfo output{};

    if(getFutureResult(output, std::move(info), 1000)) /*PRQA S 3228 ++*/
    {
        const auto bandinfo = output.lbanddata.MonEntries[0].Cno;
        
        data.push_back(static_cast<uint8_t>(bandinfo));
        
        DIAG_LOG_D << "getGnssLBandInfo raw data" << static_cast<uint8_t>(bandinfo);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "getGnssLBandInfo timeout";
    }

    return isSuccess;    
}
#ifdef jetour_qnx  
bool DiagComGatewayClient::getGnssMEDataInfo(std::vector<uint8_t>& data)
{
    bool isSuccess{false};
    if(!findAndSubscribeToGnss())
    {
        DIAG_LOG_E << "[findAndSubscribeToGnss] can not find service : gnssInterface ";
        return isSuccess;
    }

    auto info = m_Gnss_Proxy->getGnssMEDataInfo();

    com::bosch::gnss::OutputgetGnssMEDataInfo output{};

    if(getFutureResult(output, std::move(info), 1000)) /*PRQA S 3228 ++*/
    {
        const auto sats_l1 = output.medata.TrackedSats_L1;
        const auto cno_l1 = output.medata.ObsCno_L1;
        const auto sats_l5 = output.medata.TrackedSats_L5;
        const auto cno_l5 = output.medata.ObsCno_L5;
        
        data.push_back(static_cast<uint8_t>(sats_l1));
        data.push_back(static_cast<uint8_t>(cno_l1));
        data.push_back(static_cast<uint8_t>(sats_l5));
        data.push_back(static_cast<uint8_t>(cno_l5));
        
        DIAG_LOG_D << "getGnssMEDataInfo raw data" << Diag::bin2hexstr(data, true);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "getGnssLBandInfo timeout";
    }

    return isSuccess;    
}
#endif
bool DiagComGatewayClient::calibration(const DignoseRequest& req, DignoseResponse& resp)
{
    bool isSuccess{false};
    if(!findAndSubscribeToComGateway())
    {
        DIAG_LOG_E << "[calibrationTargetInquire] can not find service : CalibInterface ";
        return isSuccess;
    }

    auto calibrationFuture = m_Calibration_Proxy->calibration(req);
    rb::aradiaggw::Outputcalibration output{};

    if(getFutureResult(output, std::move(calibrationFuture), 20000)) /*PRQA S 3228 ++*/
    {
        resp = output.ret;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "CaliabrationVRequest timeout";
    }
    return isSuccess;
}

} //proxy
} //rbcommon
} //diag
