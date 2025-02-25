#include "TestCalib.h"
#include "DiagLog.h"

using rb::aradiaggw::RoutineID;
using rb::aradiaggw::SubFunction;
using rb::aradiaggw::SensorId;
using rb::aradiaggw::CalibStatus;

std::map<SensorId, std::string> sensor_map =
{
    {SensorId::SI_UNKNOWN, "SI_UNKNOWN"},
    {SensorId::IMU, "IMU"},
    {SensorId::FRONT_LIDAR, "FRONT_LIDAR"},
    {SensorId::LEFT_LIDAR, "LEFT_LIDAR"},
    {SensorId::RIGHT_LIDAR, "RIGHT_LIDAR"},
    {SensorId::SIDE_VIEW_CAMERA_FRONT_TELE, "SIDE_VIEW_CAMERA_FRONT_TELE"},
    {SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE, "SIDE_VIEW_CAMERA_FRONT_WIDE"},
    {SensorId::SIDE_VIEW_CAMERA_FRONT_LEFT, "SIDE_VIEW_CAMERA_FRONT_LEFT"},
    {SensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT, "SIDE_VIEW_CAMERA_FRONT_RIGHT"},
    {SensorId::SIDE_VIEW_CAMERA_REAR_LEFT, "SIDE_VIEW_CAMERA_REAR_LEFT"},
    {SensorId::SIDE_VIEW_CAMERA_REAR_RIGHT, "SIDE_VIEW_CAMERA_REAR_RIGHT"},
    {SensorId::SIDE_VIEW_CAMERA_REAR, "SIDE_VIEW_CAMERA_REAR"},
    {SensorId::SURROUND_VIEW_CAMERA_FRONT, "SURROUND_VIEW_CAMERA_FRONT"},
    {SensorId::SURROUND_VIEW_CAMERA_REAR, "SURROUND_VIEW_CAMERA_REAR"},
    {SensorId::SURROUND_VIEW_CAMERA_LEFT, "SURROUND_VIEW_CAMERA_LEFT"},
    {SensorId::SURROUND_VIEW_CAMERA_RIGHT, "SURROUND_VIEW_CAMERA_RIGHT"},
    {SensorId::SENSOR_ID_MAX, "SENSOR_ID_MAX"}
};

std::map<CalibStatus, std::string> status_map =
{
    {CalibStatus::CS_UNKNOWN, "CS_UNKNOWN"},
    {CalibStatus::CALIB_SUCCESS, "CALIB_SUCCESS"},
    {CalibStatus::ON_CALIB, "ON_CALIB"},
    {CalibStatus::CALIB_FAIL, "CALIB_FAIL"},
    {CalibStatus::UNCONFIG, "UNCONFIG"},
    {CalibStatus::AFTERSALES_FAIL, "AFTERSALES_FAIL"},
    {CalibStatus::CALIB_STATUS_MAX, "CALIB_STATUS_MAX"}
};

TestCalib::TestCalib(const ara::com::InstanceIdentifier& f_instance)
    : rb::aradiaggw::skeleton::CalibrationSkeleton(f_instance)
{
    DIAG_LOG_I << "TestCalib Construct called";
    try
    {
        this->OfferService();
    }
    catch(...)
    {
        DIAG_LOG_E << "TestCalib: offerService got an excepetion";
    }
}

TestCalib::~TestCalib()
{
    DIAG_LOG_I << "TestCalib Desconstruct called";
    this->StopOfferService();
}

TestCalib& TestCalib::getInstance()
{
    #ifdef VRTE_R2408
    ara::com::InstanceIdentifier calib("1");
    #else
    ara::com::InstanceIdentifier calib("calib");
    #endif
    static TestCalib s_Instance(calib);
    return s_Instance;
}

ara::core::Future<Outputcalibration> TestCalib::calibration(const DignoseRequest req)
{
    DIAG_LOG_I << "calibration called";
    ara::core::Promise<Outputcalibration> promise;
    Outputcalibration resp;

    if (req.routine_id == RoutineID::EOL_CALIBRATION && req.sub_function == SubFunction::START_ROUTINE)
    {
        DIAG_LOG_I << "eol calibration start, request sensor:";
        for (auto sensorId : req.sensor_ids)
        {
            DIAG_LOG_I << sensor_map[sensorId];
        }
        DIAG_LOG_I << "room id is " << req.room_number;
        DIAG_LOG_I << "status return true";
        resp.ret.is_verification= true;
    }
    else if (req.routine_id == RoutineID::EOL_CALIBRATION && req.sub_function == SubFunction::REQUEST_ROUTINE_RESULTS)
    {
        DIAG_LOG_I << "eol calibration request result";
        resp.ret.sensor_ids =
        {
            SensorId::IMU,
            SensorId::SIDE_VIEW_CAMERA_FRONT_TELE,
            SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE,
            SensorId::SIDE_VIEW_CAMERA_FRONT_LEFT,
            SensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT,
            SensorId::SIDE_VIEW_CAMERA_REAR_LEFT,
            SensorId::SIDE_VIEW_CAMERA_REAR_RIGHT,
            SensorId::SIDE_VIEW_CAMERA_REAR,
            SensorId::SURROUND_VIEW_CAMERA_FRONT,
            SensorId::SURROUND_VIEW_CAMERA_REAR,
            SensorId::SURROUND_VIEW_CAMERA_LEFT,
            SensorId::SURROUND_VIEW_CAMERA_RIGHT
        };
        resp.ret.calib_status =
        {
            CalibStatus::CALIB_SUCCESS,
            CalibStatus::ON_CALIB,
            CalibStatus::CALIB_FAIL,
            CalibStatus::UNCONFIG,
            CalibStatus::CALIB_SUCCESS,
            CalibStatus::ON_CALIB,
            CalibStatus::CALIB_FAIL,
            CalibStatus::UNCONFIG,
            CalibStatus::CALIB_SUCCESS,
            CalibStatus::ON_CALIB,
            CalibStatus::CALIB_FAIL,
            CalibStatus::UNCONFIG
        };
        for (uint8_t i = 0; i < resp.ret.sensor_ids.size(); i++)
        {
            DIAG_LOG_I << sensor_map[resp.ret.sensor_ids[i]] << " status : " << status_map[resp.ret.calib_status[i]];
        }
        resp.ret.all_calib_status = CalibStatus::CALIB_SUCCESS;
        DIAG_LOG_I << "over all calib status: " << status_map[resp.ret.all_calib_status];
    }
    else if (req.routine_id == RoutineID::ONLINE_CALIBRATION && req.sub_function == SubFunction::START_ROUTINE)
    {
        DIAG_LOG_I << "online calibration start, request sensor:";
        for (auto sensorId : req.sensor_ids)
        {
            DIAG_LOG_I << sensor_map[sensorId];
        }
        DIAG_LOG_I << "status return true";
        resp.ret.is_verification= true;
    }
    else if (req.routine_id == RoutineID::ONLINE_CALIBRATION && req.sub_function == SubFunction::REQUEST_ROUTINE_RESULTS)
    {
        DIAG_LOG_I << "online calibration request result";
        resp.ret.sensor_ids =
        {
            SensorId::SIDE_VIEW_CAMERA_FRONT_TELE,
            SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE,
            SensorId::SIDE_VIEW_CAMERA_FRONT_LEFT,
            SensorId::SIDE_VIEW_CAMERA_FRONT_RIGHT,
            SensorId::SIDE_VIEW_CAMERA_REAR_LEFT,
            SensorId::SIDE_VIEW_CAMERA_REAR_RIGHT,
            SensorId::SIDE_VIEW_CAMERA_REAR
        };
        resp.ret.calib_status =
        {
            CalibStatus::CALIB_SUCCESS,
            CalibStatus::ON_CALIB,
            CalibStatus::CALIB_FAIL,
            CalibStatus::UNCONFIG,
            CalibStatus::CALIB_SUCCESS,
            CalibStatus::ON_CALIB,
            CalibStatus::CALIB_FAIL,
        };
        for (uint8_t i = 0; i < resp.ret.sensor_ids.size(); i++)
        {
            DIAG_LOG_I << sensor_map[resp.ret.sensor_ids[i]] << " status : " << status_map[resp.ret.calib_status[i]];
        }
        resp.ret.all_calib_status = CalibStatus::CALIB_SUCCESS;
        DIAG_LOG_I << "over all calib status: " << status_map[resp.ret.all_calib_status];
    }
    else
    {
        DIAG_LOG_I << "Unrecognized request";
    }
    promise.set_value(resp);

    return promise.get_future();
}