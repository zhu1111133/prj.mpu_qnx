#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
#include <random>
#include <iomanip>

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/runtime.h>

#include "com/bosch/wave3/calibration/calibrationinterface_proxy.h"
#include "com/bosch/wave3/calibration/impl_type_caliberror.h"
#include "com/bosch/wave3/calibration/impl_type_calibrationfilereadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresult.h"
#include "com/bosch/wave3/calibration/impl_type_deltasensorextrinsic.h"
#include "transform_interface.hpp"
#include "vfc/variation_points/forceinclude/vfc_forceinclude_sca.hpp"

using namespace ara::exec;
using namespace ara::core;
using namespace ara::log;

enum XCALIB_CMD
{
    XCALIB_CMD_READ,
    XCALIB_CMD_WRITE,
    XCALIB_CMD_EOL_RESULT_READ,
    XCALIB_CMD_EOL_RESULT_WRITE,
    XCALIB_CMD_READ_ONLINE,
    XCALIB_CMD_WRITE_ONLINE,
    XCALIB_CMD_READ_IMU,
    XCALIB_CMD_WRITE_IMU
};

#define LOG std::cout

/*Create the Logger "myLogger" */
ara::log::Logger myLogger { ara::log::CreateLogger("XCLI", "PROC_EXEC_VARIANT_Client",
                                                    ara::log::LogLevel::kVerbose) };
void printVrteXxtrinsic(const com::bosch::wave3::calibration::SensorXxtrinsic& data);
class CalibrationClient
{
private:
    std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy> m_calib_proxy;
public:
    void Run(enum XCALIB_CMD cmd, const std::string& path);
};

void transfertrinsic(com::bosch::wave3::calibration::SensorXxtrinsic& xxtrinsic2vrte, const calibration::SensorXxtrinsic& src_data);
void printEolCalibResult(const com::bosch::wave3::calibration::EolCalibResult& data);
void generateRandomEolCalibResult(com::bosch::wave3::calibration::EolCalibResult& data);
void print_imu_data(const com::bosch::wave3::calibration::IMU_Calibrate_Parameter& data);
void generateRandomimuData(com::bosch::wave3::calibration::IMU_Calibrate_Parameter& data);

void CalibrationClient::Run(enum XCALIB_CMD cmd, const std::string& path)
{
    
    // initialize m_TqDem_Proxy, if it hasn't been done before
    myLogger.LogInfo() << "calibration client Run(): Create instance";
    ara::com::InstanceIdentifier l_instance("18");

    /* The required service might not  have been offered by the application
    running on another domain, the while loop is busy waiting for Find Service
    to return a handle.
    */
    auto serviceHandlesResult = com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy::FindService(l_instance);
    if(!serviceHandlesResult.HasValue())
    {
        myLogger.LogError() << "[calibration_client] Run():can not find calibration Service";
        return;
    }
    auto serviceHandles = serviceHandlesResult.Value();
    if (0 != serviceHandles.size())
    {
        m_calib_proxy = std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy>(
                new com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy(serviceHandles[0U]));
    }else
    {
        myLogger.LogError() << "[calibration_client] Run():no handle for calibration Service";
        return;
    }
    if(XCALIB_CMD_WRITE == cmd)
    {
        //get data from yaml
        std::string fixpath = path;
        if(path.find_last_of("/") != path.length()-1)
        {
            fixpath += "/";
        }
        xcalib::CTransformInterface::setCalibrationDataPath(fixpath.c_str());
        calibration::SensorXxtrinsic sensor_xxtrinsic;
        xcalib::CTransformInterface::getInstance().getSensorXxtrinsic(sensor_xxtrinsic);
        com::bosch::wave3::calibration::SensorXxtrinsic xxtrinsic2vrte{0};
        transfertrinsic(xxtrinsic2vrte, sensor_xxtrinsic);
        //set data to persist
        auto result_xx = m_calib_proxy->SensorXxtrinsicSet(xxtrinsic2vrte);
        //check result
        auto res_xx = result_xx.get();
        if(res_xx.ret == com::bosch::wave3::calibration::result::kError)
        {
            myLogger.LogError() << "error SensorXxtrinsicSet!";
            return;
        }else{
            myLogger.LogInfo() << "success SensorXxtrinsicSet!";
        }
    }
    else if(XCALIB_CMD_WRITE_ONLINE == cmd)
    {
        //get data from yaml
        std::string fixpath = path;
        if(path.find_last_of("/") != path.length()-1)
        {
            fixpath += "/";
        }
        xcalib::CTransformInterface::setCalibrationDataPath(fixpath.c_str());
        calibration::SensorXxtrinsic sensor_xxtrinsic;
        xcalib::CTransformInterface::getInstance().getSensorXxtrinsic(sensor_xxtrinsic);
        com::bosch::wave3::calibration::SensorXxtrinsic xxtrinsic2vrte{0};
        transfertrinsic(xxtrinsic2vrte, sensor_xxtrinsic);
        //set data to persist
        auto result_xx = m_calib_proxy->OnlineSensorXxtrinsicSet(xxtrinsic2vrte);
        //check result
        auto res_xx = result_xx.get();
        if(res_xx.ret == com::bosch::wave3::calibration::result::kError)
        {
            myLogger.LogError() << "error OnlineSensorXxtrinsicSet!";
            return;
        }else{
            myLogger.LogInfo() << "success OnlineSensorXxtrinsicSet!";
        }
    }
    else if(XCALIB_CMD_READ == cmd)
    {
        //get from persist
        auto result_getxx = m_calib_proxy->SensorXxtrinsicGet();
        //check result
        auto res_xxget = result_getxx.get();
        if(res_xxget.ret.res == com::bosch::wave3::calibration::result::kError)
        {
            myLogger.LogError() << "error SensorXxtrinsicGet!";
            return;
        }else{
            printVrteXxtrinsic(res_xxget.ret.data);
            myLogger.LogInfo() << "success SensorXxtrinsicGet!";
        }
    }
    else if(XCALIB_CMD_READ_ONLINE == cmd)
    {
        //get from persist
        auto result_getxx = m_calib_proxy->OnlineSensorXxtrinsicGet();
        //check result
        auto res_xxget = result_getxx.get();
        if(res_xxget.ret.res == com::bosch::wave3::calibration::result::kError)
        {
            myLogger.LogError() << "error OnlineSensorXxtrinsicGet!";
            return;
        }else{
            printVrteXxtrinsic(res_xxget.ret.data);
            myLogger.LogInfo() << "success OnlineSensorXxtrinsicGet!";
        }
    }
    else if(XCALIB_CMD_EOL_RESULT_READ == cmd)
    {
        auto result_eol_calib = m_calib_proxy->EolCalibResultGet();
        auto res_eol_get = result_eol_calib.get();
        printEolCalibResult(res_eol_get.ret.data);
    }else if(XCALIB_CMD_EOL_RESULT_WRITE == cmd)
    {
        com::bosch::wave3::calibration::EolCalibResult data;
        generateRandomEolCalibResult(data);
        auto result_eol_calib_write = m_calib_proxy->EolCalibResultSet(data);
        auto res_eol_set = result_eol_calib_write.get();
        if(res_eol_set.ret == com::bosch::wave3::calibration::result::kError)
        {
            myLogger.LogError() << "error EolCalibResultSet!";
            return;
        }else{
            myLogger.LogInfo() << "success EolCalibResultSet!";
        }
    }
    else if(XCALIB_CMD_READ_IMU == cmd)
    {
        auto result_imu_read = m_calib_proxy->IMU_Calibrate_ParameterGet();
        auto res_imu_get = result_imu_read.get();
        print_imu_data(res_imu_get.ret.data);
    }
    else if(XCALIB_CMD_WRITE_IMU == cmd)
    {
        com::bosch::wave3::calibration::IMU_Calibrate_Parameter data;
        generateRandomimuData(data);
        print_imu_data(data);
        auto result_imu_write = m_calib_proxy->IMU_Calibrate_ParameterSet(data);
        auto result_imu_write_get = result_imu_write.get();
        if(result_imu_write_get.ret == com::bosch::wave3::calibration::result::kError)
        {
            myLogger.LogError() << "error IMU_Calibrate_ParameterSet!";
            return;
        }else{
            myLogger.LogInfo() << "success IMU_Calibrate_ParameterSet!";
        }
    }
    
}

std::string str_arr(ara::core::Array<int8_t, 20> arr)
{
    std::string str;
    for(auto i: arr)
    {
        str += std::to_string(i) + " ";
    }
    return str;
}

std::string str_arr(ara::core::Array<int8_t, 32> arr)
{
    std::string str;
    for(auto i: arr)
    {
        str += std::to_string(i) + " ";
    }
    return str;
}

void printUsage()
{
    std::cout << "usage:" << std::endl;
    std::cout << "[./xcalib_cli] [-r] : read the whole xxtrinsic data" << std::endl;
    std::cout << "[./xcalib_cli] [-w] [CONFIG-FILE-PATH]: parse yaml file and set calibration data into persist server" << std::endl;
    std::cout << "[./xcalib_cli] [-e] : read eol calibration result data" << std::endl;
    std::cout << "[./xcalib_cli] [-t] : set random eol calibration result data with 12 sensor, only for test purpose" << std::endl;
    std::cout << "[./xcalib_cli] [-o] : read the online xxtrinsic data" << std::endl;
    std::cout << "[./xcalib_cli] [-f] [CONFIG-FILE-PATH]: parse yaml file and set online calibration data into persist server" << std::endl;
    std::cout << "[./xcalib_cli] [-ir] : read imu data" << std::endl;
    std::cout << "[./xcalib_cli] [-iw] : set random imu data, only for test purpose" << std::endl;
}

string str_sensorid(com::bosch::wave3::calibration::SensorId id)
{
    switch (id)
    {
        case com::bosch::wave3::calibration::SensorId::SI_UNSUPPORT:
            return "SI_UNSUPPORT";
        case com::bosch::wave3::calibration::SensorId::IMU:
            return "IMU";
        case com::bosch::wave3::calibration::SensorId::FRONT_LIDAR:
            return "FRONT_LIDAR";
        case com::bosch::wave3::calibration::SensorId::LEFT_LIDAR:
            return "LEFT_LIDAR";
        case com::bosch::wave3::calibration::SensorId::RIGHT_LIDAR:
            return "RIGHT_LIDAR";
        case com::bosch::wave3::calibration::SensorId::SIDE_VIEW_CAMERA_FRONT_TELE:
            return "SIDE_VIEW_CAMERA_FRONT_TELE";
        case com::bosch::wave3::calibration::SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE:
            return "SIDE_VIEW_CAMERA_FRONT_WIDE";
        case com::bosch::wave3::calibration::SensorId::SIDE_VIEW_CAMERA_FRONT_LEFT:
            return "SIDE_VIEW_CAMERA_FRONT_LEFT";
        case com::bosch::wave3::calibration::SensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT:
            return "SIDE_VIEW_CAMERA_FRONT_RIGHT";
        case com::bosch::wave3::calibration::SensorId::SIDE_VIEW_CAMERA_REAR_LEFT:
            return "SIDE_VIEW_CAMERA_REAR_LEFT";
        case com::bosch::wave3::calibration::SensorId::SIDE_VIEW_CAMERA_REAR_RIGHT:
            return "SIDE_VIEW_CAMERA_REAR_RIGHT";
        case com::bosch::wave3::calibration::SensorId::SIDE_VIEW_CAMERA_REAR:
            return "SIDE_VIEW_CAMERA_REAR";
        case com::bosch::wave3::calibration::SensorId::SURROUND_VIEW_CAMERA_FRONT:
            return "SURROUND_VIEW_CAMERA_FRONT";
        case com::bosch::wave3::calibration::SensorId::SURROUND_VIEW_CAMERA_REAR:
            return "SURROUND_VIEW_CAMERA_REAR";
        case com::bosch::wave3::calibration::SensorId::SURROUND_VIEW_CAMERA_LEFT:
            return "SURROUND_VIEW_CAMERA_LEFT";
        case com::bosch::wave3::calibration::SensorId::SURROUND_VIEW_CAMERA_RIGHT:
            return "SURROUND_VIEW_CAMERA_RIGHT";
        case com::bosch::wave3::calibration::SensorId::SENSOR_ID_MAX:
            return "SENSOR_ID_MAX";
    }
}

void printVrteXxtrinsic(const com::bosch::wave3::calibration::SensorXxtrinsic& data)
{
    LOG << "=======================================" << std::endl;
    LOG << "vin: " << std::endl;
    LOG << str_arr(data.vin.vin) << std::endl;

    LOG << "=======================================" << std::endl;
    LOG << "vehicle_info: " << std::endl;
    LOG << "vehicle_type: " << std::to_string(static_cast<int>(data.vehicle_info.vehicle_type)) << std::endl;
    LOG << "front_suspension_type: " << std::to_string(static_cast<int>(data.vehicle_info.front_suspension_type)) << std::endl;
    LOG << "rear_suspension_type: " << std::to_string(static_cast<int>(data.vehicle_info.rear_suspension_type)) << std::endl;
    LOG << "tire_size: " << std::to_string(static_cast<int>(data.vehicle_info.tire_size)) << std::endl;

    LOG << "=======================================" << std::endl;
    LOG << "vehicle_size: " << std::endl;
    LOG << "length: " << data.vehicle_size.length << std::endl;
    LOG << "width: " << data.vehicle_size.width << std::endl;
    LOG << "wheel_base: " << data.vehicle_size.wheel_base << std::endl;

    LOG << "=======================================" << std::endl;
    LOG << "vehicle_status: " << std::endl;
    LOG << "vehicle_speed: " << data.vehicle_status.vehicle_speed << std::endl;
    LOG << "is_normal_level: " << data.vehicle_status.is_normal_level << std::endl;
    LOG << "front_left_height: " << data.vehicle_status.front_left_height << std::endl;
    LOG << "front_right_height: " << data.vehicle_status.front_right_height << std::endl;
    LOG << "rear_left_height: " << data.vehicle_status.rear_left_height << std::endl;
    LOG << "rear_right_height: " << data.vehicle_status.rear_right_height << std::endl;

    LOG << "=======================================" << std::endl;
    LOG << "sensor_ids: " << std::endl;
    string str_sensor_ids;
    int a = 0;
    for(auto i : data.sensor_ids)
    {
        LOG << "sensor" << to_string(a++) << ": " << str_sensorid(i) << std::endl;
        //str_sensor_ids += to_string(static_cast<int>(i)) + " ";
    }
    //LOG << str_sensor_ids << std::endl;

    LOG << "=======================================" << std::endl;
    LOG << "calib_info: " << std::endl;
    LOG << "date: " << data.calib_info.date << std::endl;
    LOG << "calib_module: " << static_cast<int>(data.calib_info.calib_module) << std::endl;
    LOG << "version_major: " << std::to_string(data.calib_info.version_major) << std::endl;
    LOG << "version_minor: " << std::to_string(data.calib_info.version_minor) << std::endl;
    LOG << "vversion_subminor: " << std::to_string(data.calib_info.vversion_subminor) << std::endl;

    LOG << "=======================================" << std::endl;
    LOG << "intrinsic: " << std::endl;
    int count = 0;
    for(auto i: data.sensor_intrinsics)
    {
        LOG << "intrinsic for sensor" << count << " (" << str_sensorid(data.sensor_ids[count]) << "):" << std::endl;
        LOG << "cx: "<< i.cx << std::endl;
        LOG << "cy: " << i.cy << std::endl;
        LOG << "fx: " << i.fx << std::endl;
        LOG << "fy: " << i.fy << std::endl;
        LOG << "height: " << i.height << std::endl;
        LOG << "width: " << i.width << std::endl;
        LOG << "serial_num: " << str_arr(i.serial_num) << std::endl;
        LOG << "max_reprojection_error: "<< i.max_reprojection_error << std::endl;
        LOG << "mean_reprojection_error: "<< i.mean_reprojection_error << std::endl;
        LOG << "camera_model: " << (int)i.camera_model << std::endl;
        LOG << "parameters: " << std::endl;
        std::setiosflags(std::ios::scientific);
        for(auto j : i.parameters)
        {
            LOG << j << " ";
        }
        LOG << std::endl;
        std::resetiosflags(std::ios_base::basefield);
        count++;
    }


    LOG << "=======================================" << std::endl;
    count = 0;
    LOG << "extrinsic: " << std::endl;
    for(auto i: data.sensor_extrinsics)
    {
        LOG << "extrinsic for sensor" << count << " (" << str_sensorid(data.sensor_ids[count]) << "):" << std::endl;
        LOG << "rx: " << i.rx << std::endl;
        LOG << "ry: " << i.ry << std::endl;
        LOG << "rz: " << i.rz << std::endl;
        LOG << "tx: " << i.tx << std::endl;
        LOG << "ty: " << i.ty << std::endl;
        LOG << "tz: " << i.tz << std::endl;
        // LOG << "transform_vehicle: " << std::endl;
        // string str_transform_vehicle;
        // for(auto j : i.transform_vehicle)
        // {
        //     str_transform_vehicle += to_string(j) + " ";
        // }
        // LOG << str_transform_vehicle << std::endl;
        LOG << "transform_world: " << std::endl;
        string str_transform_world;
        for(auto j : i.transform_world)
        {
            str_transform_world += to_string(j) + " ";
        }
        LOG << str_transform_world << std::endl;
        count++;
    }

}

void generateRandomEolCalibResult(com::bosch::wave3::calibration::EolCalibResult& data)
{
//sensor id
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(2));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(12));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(13));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(14));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(15));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(5));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(6));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(7));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(8));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(9));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(10));
            data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(11)); //12

//eol_calib_statuses
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(2));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(2));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(2));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(2));
            data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(0));
//DeltaSensorExtrinsic
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<double> dis(0.0, 1.0);
            for(double i = 1; i < 12.9; i=i+1)
            {
                com::bosch::wave3::calibration::DeltaSensorExtrinsic ss{i+dis(gen), i+dis(gen), i+dis(gen), i+dis(gen), i+dis(gen), i+dis(gen)};
                data.delta_sensor_extrinsics.push_back(ss);
            }
//calib_errors
            data.eol_calib_errors.push_back(static_cast<com::bosch::wave3::calibration::CalibError>(0));
}


void printEolCalibResult(const com::bosch::wave3::calibration::EolCalibResult& data)
{
    std::cout << "sensor ids" << std::endl;
    string str_sensor_ids;
    for(auto i : data.sensor_ids)
    {
        str_sensor_ids += to_string(static_cast<int>(i)) + " ";
    }
    std::cout << str_sensor_ids << std::endl;

    std::cout << "calib errors:" << std::endl;
    string str_eol_calib_errors;
    for(auto i : data.eol_calib_errors)
    {
        str_eol_calib_errors += to_string(static_cast<int>(i)) + " ";
    }
    std::cout << str_eol_calib_errors << std::endl;
    
    std::cout << "eol_calib_statuses:" << std::endl;
    string str_eol_calib_statuses;
    for(auto i : data.eol_calib_statuses)
    {
        str_eol_calib_statuses += to_string(static_cast<int>(i)) + " ";
    }
    std::cout << str_eol_calib_statuses << std::endl;
    
    std::cout << "delta_sensor_extrinsics" << std::endl;
    int count = 0;
    for(auto i : data.delta_sensor_extrinsics)
    {
        std::cout << "sensor" << std::to_string(count++) << std::endl;
        std::cout << "delta_pitch: " << i.delta_pitch;
        std::cout << ", delta_roll: " << i.delta_roll;
        std::cout << ", delta_yaw: " << i.delta_yaw;
        std::cout << ", delta_x: " << i.delta_x;
        std::cout << ", delta_y: " << i.delta_y;
        std::cout << ", delta_z: " << i.delta_z << std::endl;
    }
}

void print_imu_data(const com::bosch::wave3::calibration::IMU_Calibrate_Parameter& data)
{
    std::cout << "code: " << std::to_string(static_cast<uint8_t>(data.code)) << std::endl;
    std::cout << "roll  : " << data.roll << std::endl;
    std::cout << "pitch : " << data.pitch << std::endl;
    std::cout << "yaw   : " << data.yaw << std::endl;
    std::cout << "calib_errors:" << std::endl;
    for(auto i: data.calib_errors)
    {
        std::cout << std::to_string(static_cast<uint8_t>(i)) << " ";
    }
    std::cout << std::endl;
}

void generateRandomimuData(com::bosch::wave3::calibration::IMU_Calibrate_Parameter& data)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(-10.0, 10.0);
    data.code = com::bosch::wave3::calibration::TYPE_IMU_CALI_RES_CODE::Fully_Calibration;
    data.roll = dis(gen);
    data.pitch = dis(gen);
    data.yaw = dis(gen);
    for(uint8_t i = 0; i < 5; ++i)
    {
        data.calib_errors.push_back(static_cast<com::bosch::wave3::calibration::imu_CalibError>(i));
    }
}

void transfertrinsic(com::bosch::wave3::calibration::SensorXxtrinsic& xxtrinsic2vrte, const calibration::SensorXxtrinsic& src_data)
{
    namespace vrte_calib = com::bosch::wave3::calibration;

    std::copy(std::begin(src_data.vin.vin), std::end(src_data.vin.vin), std::begin(xxtrinsic2vrte.vin.vin));

    xxtrinsic2vrte.vehicle_info.vehicle_type =
        static_cast<vrte_calib::VehicleModelCode>(src_data.vehicle_info.vehicle_model_code);
    xxtrinsic2vrte.vehicle_info.front_suspension_type =
        static_cast<vrte_calib::SuspensionType>(src_data.vehicle_info.front_suspension_type);
    xxtrinsic2vrte.vehicle_info.rear_suspension_type =
        static_cast<vrte_calib::SuspensionType>(src_data.vehicle_info.rear_suspension_type);
    xxtrinsic2vrte.vehicle_info.tire_size = static_cast<vrte_calib::TireSize>(src_data.vehicle_info.tire_size);

    xxtrinsic2vrte.vehicle_size = {
        src_data.vehicle_size.length, src_data.vehicle_size.width, src_data.vehicle_size.wheel_base};

    xxtrinsic2vrte.vehicle_status.vehicle_speed = src_data.vehicle_status.vehicle_speed;
    xxtrinsic2vrte.vehicle_status.is_normal_level = src_data.vehicle_status.is_normal_level;
    xxtrinsic2vrte.vehicle_status.front_left_height = src_data.vehicle_status.front_left_height;
    xxtrinsic2vrte.vehicle_status.front_right_height = src_data.vehicle_status.front_right_height;
    xxtrinsic2vrte.vehicle_status.rear_left_height = src_data.vehicle_status.rear_left_height;
    xxtrinsic2vrte.vehicle_status.rear_right_height = src_data.vehicle_status.rear_right_height;

    xxtrinsic2vrte.calib_info.date = src_data.calib_info.date;
    xxtrinsic2vrte.calib_info.calib_module = static_cast<vrte_calib::CalibModule>(src_data.calib_info.calib_module);
    xxtrinsic2vrte.calib_info.version_major = src_data.calib_info.version_major;
    xxtrinsic2vrte.calib_info.version_minor = src_data.calib_info.version_minor;
    xxtrinsic2vrte.calib_info.vversion_subminor = src_data.calib_info.version_subminor;

    for (size_t i = 0U; i < src_data.sensor_ids.size(); ++i)
    {
        xxtrinsic2vrte.sensor_ids[i] = static_cast<vrte_calib::SensorId>(src_data.sensor_ids[i]);
    }

    for (size_t i = 0U; i < src_data.sensor_intrinsics.size(); ++i)
    {
        xxtrinsic2vrte.sensor_intrinsics[i].width = src_data.sensor_intrinsics[i].width;
        xxtrinsic2vrte.sensor_intrinsics[i].height = src_data.sensor_intrinsics[i].height;
        xxtrinsic2vrte.sensor_intrinsics[i].fx = src_data.sensor_intrinsics[i].fx;
        xxtrinsic2vrte.sensor_intrinsics[i].fy = src_data.sensor_intrinsics[i].fy;
        xxtrinsic2vrte.sensor_intrinsics[i].cx = src_data.sensor_intrinsics[i].cx;
        xxtrinsic2vrte.sensor_intrinsics[i].cy = src_data.sensor_intrinsics[i].cy;
        xxtrinsic2vrte.sensor_intrinsics[i].mean_reprojection_error =
            src_data.sensor_intrinsics[i].mean_reprojection_error;
        xxtrinsic2vrte.sensor_intrinsics[i].max_reprojection_error =
            src_data.sensor_intrinsics[i].max_reprojection_error;
        xxtrinsic2vrte.sensor_intrinsics[i].camera_model =
            static_cast<vrte_calib::CameraModel>(src_data.sensor_intrinsics[i].camera_model);
        std::copy(std::begin(src_data.sensor_intrinsics[i].serial_num),
                  std::end(src_data.sensor_intrinsics[i].serial_num),
                  std::begin(xxtrinsic2vrte.sensor_intrinsics[i].serial_num));
        std::copy(std::begin(src_data.sensor_intrinsics[i].parameters),
                  std::end(src_data.sensor_intrinsics[i].parameters),
                  std::begin(xxtrinsic2vrte.sensor_intrinsics[i].parameters));
    }

    for (size_t i = 0U; i < src_data.sensor_extrinsics.size(); ++i)
    {
        xxtrinsic2vrte.sensor_extrinsics[i].rx = src_data.sensor_extrinsics[i].rx;
        xxtrinsic2vrte.sensor_extrinsics[i].ry = src_data.sensor_extrinsics[i].ry;
        xxtrinsic2vrte.sensor_extrinsics[i].rz = src_data.sensor_extrinsics[i].rz;
        xxtrinsic2vrte.sensor_extrinsics[i].tx = src_data.sensor_extrinsics[i].tx;
        xxtrinsic2vrte.sensor_extrinsics[i].ty = src_data.sensor_extrinsics[i].ty;
        xxtrinsic2vrte.sensor_extrinsics[i].tz = src_data.sensor_extrinsics[i].tz;
        std::copy(std::begin(src_data.sensor_extrinsics[i].transform),
                  std::end(src_data.sensor_extrinsics[i].transform),
                  std::begin(xxtrinsic2vrte.sensor_extrinsics[i].transform_world));
    }
}

int main(int argc, char** argv)
{
    enum XCALIB_CMD cmd;
    std::string path("");
    if (argc <= 1)
    {
        printUsage();
        return 0;
    }
    if (argc >= 2)
    {
        if (!strcmp("-r", argv[1]))
        {
            cmd = XCALIB_CMD_READ;
        }
        else if (!strcmp("-w", argv[1]))
        {
            cmd = XCALIB_CMD_WRITE;
            if(argc < 3)
            {
                std::cout << "please input config path" << std::endl;
                return -1;
            }
            path = argv[2];
        }
        else if(!strcmp("-e", argv[1]))
        {
            cmd = XCALIB_CMD_EOL_RESULT_READ;
        }
        else if(!strcmp("-t", argv[1]))
        {
            cmd = XCALIB_CMD_EOL_RESULT_WRITE;
        }
        else if(!strcmp("-o", argv[1]))
        {
            cmd = XCALIB_CMD_READ_ONLINE;
        }
        else if(!strcmp("-f", argv[1]))
        {
            cmd = XCALIB_CMD_WRITE_ONLINE;
            if(argc < 3)
            {
                std::cout << "please input config path" << std::endl;
                return -1;
            }
            path = argv[2];
        }
        else if(!strcmp("-ir", argv[1]))
        {
            cmd = XCALIB_CMD_READ_IMU;
        }
        else if(!strcmp("-iw", argv[1]))
        {
            cmd = XCALIB_CMD_WRITE_IMU;
        }
        else if(!strcmp("-h", argv[1]))
        {
            printUsage();
            return 0;
        }
        else
        {
            std::cout << "unknown command" << std::endl;
            return -1;
        }
    }
    ara::core::Result<void> rt { ara::core::Initialize() };
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec { rt.Error() };
        myLogger.LogError() << "ara::core could not be initialized. Error: " << ec.Message() << "["
                            << ec.SupportData() << "]";
        return EXIT_FAILURE;
    }

    const std::string APP_NAME { "/xcalib_cli" };    // unique identifier
    // This function initialises COM-Runtime
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    myLogger.LogInfo() << "xcalib_cli v1.0.0";
    CalibrationClient t_client;
    t_client.Run(cmd, path.c_str());

    ExecutionClient exec_client;
    exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    // Shutdown the components
    myLogger.LogInfo() << "component shutdown";

    ara::core::Deinitialize();
    return EXIT_SUCCESS;
}
