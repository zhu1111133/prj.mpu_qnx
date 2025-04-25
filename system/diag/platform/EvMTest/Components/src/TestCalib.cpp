#include "TestCalib.h"
#include "DiagLog.h"

using rb::aradiaggw::RoutineID;
using rb::aradiaggw::SubFunction;
using rb::aradiaggw::SensorId;
using rb::aradiaggw::CalibStatus;
using rb::aradiaggw::CalibCompleteStatus;
using rb::aradiaggw::CalibError;
using rb::aradiaggw::ImuCalibError;
using rb::aradiaggw::DynamicCalibError;
using rb::aradiaggw::DeltaSensorExtrinsic;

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
    else if (req.routine_id == RoutineID::SVS_EOL_CALIBRATION && req.sub_function == SubFunction::START_ROUTINE)
    {
        DIAG_LOG_I << "RID 3055 start";
        for (auto sensorId : req.sensor_ids)
        {
            DIAG_LOG_I << sensor_map[sensorId];
        }
        DIAG_LOG_D << "comlete status return CS_CALIB_Execeted";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_Execeted;
    }
    else if (req.routine_id == RoutineID::SVS_EOL_CALIBRATION && req.sub_function == SubFunction::STOP_ROUTINE)
    {
        DIAG_LOG_I << "RID 3055 stop";
        DIAG_LOG_D << "comlete status return CS_CALIB_COMPLETED";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_COMPLETED;
    }
    else if (req.routine_id == RoutineID::SVS_EOL_CALIBRATION && req.sub_function == SubFunction::REQUEST_ROUTINE_RESULTS)
    {
        DIAG_LOG_I << "RID 3055 request result";
        DIAG_LOG_D << "comlete status return CS_CALIB_ABORTED";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_ABORTED;
        DIAG_LOG_D << "calib_errors return CalibError::CALIB_ERROR_CAMERA_INTRINSIC_ABNORMAL, CalibError::CALIB_ERROR_SUSPENSION_HIGH_ABNORMAL";
        resp.ret.calib_errors = {CalibError::CALIB_ERROR_CAMERA_INTRINSIC_ABNORMAL, CalibError::CALIB_ERROR_SUSPENSION_HIGH_ABNORMAL};
    }
    else if (req.routine_id == RoutineID::IMU_EOL_CALIBRATION && req.sub_function == SubFunction::START_ROUTINE)
    {
        DIAG_LOG_I << "RID 8014 start";
        for (auto sensorId : req.sensor_ids)
        {
            DIAG_LOG_I << sensor_map[sensorId];
        }
        DIAG_LOG_D << "comlete status return CS_CALIB_Execeted";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_Execeted;
    }
    else if (req.routine_id == RoutineID::IMU_EOL_CALIBRATION && req.sub_function == SubFunction::STOP_ROUTINE)
    {
        DIAG_LOG_I << "RID 8014 stop";
        DIAG_LOG_D << "comlete status return CS_CALIB_COMPLETED";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_COMPLETED;
    }
    else if (req.routine_id == RoutineID::IMU_EOL_CALIBRATION && req.sub_function == SubFunction::REQUEST_ROUTINE_RESULTS)
    {
        DIAG_LOG_I << "RID 8014 request result";
        DIAG_LOG_D << "comlete status return CS_CALIB_ABORTED";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_ABORTED;
        DIAG_LOG_D << "Imu_calib_errors return ImuCalibError::CALIB_ONGOING";
        resp.ret.Imu_calib_errors = {ImuCalibError::CALIB_ONGOING};
    }
    else if (req.routine_id == RoutineID::DYNAMIC_EOL_CALIBRATION && req.sub_function == SubFunction::START_ROUTINE)
    {
        DIAG_LOG_I << "RID 3055 start";
        for (auto sensorId : req.sensor_ids)
        {
            DIAG_LOG_I << sensor_map[sensorId];
        }
        DIAG_LOG_D << "fatory id is " << req.fatory_id;
        DIAG_LOG_D << "comlete status return CS_CALIB_Execeted";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_Execeted;
        DIAG_LOG_D << "calib_errors return CalibError::CALIB_SUCCESS";
        resp.ret.calib_errors = {CalibError::CALIB_SUCCESS};
    }
    else if (req.routine_id == RoutineID::DYNAMIC_EOL_CALIBRATION && req.sub_function == SubFunction::STOP_ROUTINE)
    {
        DIAG_LOG_I << "RID 3055 stop";
        DIAG_LOG_D << "comlete status return CS_CALIB_COMPLETED";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_COMPLETED;
    }
    else if (req.routine_id == RoutineID::DYNAMIC_EOL_CALIBRATION && req.sub_function == SubFunction::REQUEST_ROUTINE_RESULTS)
    {
        DIAG_LOG_I << "RID 3055 request result";
    
        DIAG_LOG_D << "comlete status return CS_CALIB_ABORTED";
        resp.ret.Calib_Complete_Status = CalibCompleteStatus::CS_CALIB_ABORTED;

        DIAG_LOG_D << "track toltal return ON_CALIB";
        resp.ret.all_calib_status = CalibStatus::ON_CALIB;

        DIAG_LOG_D << "FNC_calib_errors return DynamicCalibError::CALIB_ONGOING";
        resp.ret.FNC_calib_errors = {DynamicCalibError::CALIB_ONGOING};

        DIAG_LOG_D << "FWC_calib_errors return DynamicCalibError::CALIB_ERROR_TRANSLATION_OVER_RANGE, DynamicCalibError::CALIB_ERROR_2D_3D_POINT_MATCH_FAILURE";
        resp.ret.FWC_calib_errors = {DynamicCalibError::CALIB_ERROR_TRANSLATION_OVER_RANGE, DynamicCalibError::CALIB_ERROR_2D_3D_POINT_MATCH_FAILURE};

        DIAG_LOG_D << "RC_calib_errors return DynamicCalibError::CALIB_ERROR_FAIL_TO_GET_INTRINSIC, DynamicCalibError::CALIB_ERROR_DATA_INSUFFICENT";
        resp.ret.RC_calib_errors = {DynamicCalibError::CALIB_ERROR_FAIL_TO_GET_INTRINSIC, DynamicCalibError::CALIB_ERROR_DATA_INSUFFICENT};

        DIAG_LOG_D << "calib_errors return CalibError::CALIB_ERROR_TIRE_PRESSURE_ABNORMAL";
        resp.ret.calib_errors = {CalibError::CALIB_ERROR_TIRE_PRESSURE_ABNORMAL};

        DIAG_LOG_D << "sensor_ids return SensorId::SIDE_VIEW_CAMERA_FRONT_TELE, SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE, SensorId::SIDE_VIEW_CAMERA_REAR";
        resp.ret.sensor_ids = {SensorId::SIDE_VIEW_CAMERA_FRONT_TELE, SensorId::SIDE_VIEW_CAMERA_FRONT_WIDE, SensorId::SIDE_VIEW_CAMERA_REAR};
        resp.ret.delta_sensor_extrinsics = 
        {
            {1.111f, 1.222f, 1.333f, 1.444f, 1.555f, 1.666f},
            {2.111f, 2.222f, 2.333f, 2.444f, 2.555f, 2.666f},
            {3.111f, 3.222f, 3.333f, 3.444f, 3.555f, 3.666f}
        };
        for (const DeltaSensorExtrinsic& delta : resp.ret.delta_sensor_extrinsics)
        {
            DIAG_LOG_D << "delta_roll = " << delta.delta_roll;
            DIAG_LOG_D << "delta_pitch = " << delta.delta_pitch;
            DIAG_LOG_D << "delta_yaw = " << delta.delta_yaw;
            DIAG_LOG_D << "delta_x = " << delta.delta_x;
            DIAG_LOG_D << "delta_y = " << delta.delta_y;
            DIAG_LOG_D << "delta_z = " << delta.delta_z;
        }
    }
    else
    {
        DIAG_LOG_I << "Unrecognized request";
    }
    promise.set_value(resp);

    return promise.get_future();
}