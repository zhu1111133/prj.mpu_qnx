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
#include "com/bosch/wave3/persistency/persistencyinterface_proxy.h"
#include "com/bosch/wave3/calibration/impl_type_caliberror.h"
#include "com/bosch/wave3/calibration/impl_type_calibrationfilereadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresult.h"
#include "com/bosch/wave3/calibration/impl_type_deltasensorextrinsic.h"
#include "transform_interface.hpp"
#include "update_xxtrinsics.hpp"

#include <dlt/dlt.h>
#include "dlt/dlt_common.h"
#include "dlt/dlt_protocol.h"
//#include <dlt_types.h>
#include <iostream>
#include <thread>
#include <string>

bool initDlt(std::string appID, std::string contextID, DltContext& dltcontext)
{
    DltReturnValue result;

    result = dlt_register_app(appID.c_str(), "DLT AppID for LogServerDLT");

    if(DLT_RETURN_OK != result){
        return false;
    }

    result = dlt_register_context(&dltcontext, contextID.c_str(), "DLT Dltcontext for LogServerDLT" );

    if(DLT_RETURN_OK != result){
        return false;
    }
    return true;
}

bool deinit(DltMessage& msg)
{
    try
    {
        dlt_message_free(&msg, 0);

        dlt_unregister_app();
        dlt_free();
    }
    catch(const std::exception& e)
    {
        std::cout << "exception: " << e.what() << std::endl;
    }
    return true;
}

using namespace ara::exec;
using namespace ara::core;
using namespace ara::log;

#define LOG std::cout

/*Create the Logger "myLogger" */
ara::log::Logger myLogger { ara::log::CreateLogger("ASW", "update intrinsics",
                                                    ara::log::LogLevel::kVerbose) };
class CalibrationService
{
private:
    std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy> m_calib_proxy;
public:
    bool init();
    bool getxxtrinsicFromServer(com::bosch::wave3::calibration::SensorXxtrinsic& data);
    bool setxxtrinsicToServer(const com::bosch::wave3::calibration::SensorXxtrinsic& data);
};

class PersistencyService
{
    private:
    std::unique_ptr<com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy> m_psis_proxy;
public:
    bool init();
    bool setKV(const string& key, const string& val);
    bool getKV(const string& key, string& val);
};

bool CalibrationService::init()
{
    // initialize m_TqDem_Proxy, if it hasn't been done before
    myLogger.LogInfo() << "calibration client getxxtrinsicFromServer(): Create instance";
    ara::com::InstanceIdentifier l_instance("18");

    /* The required service might not  have been offered by the application
    running on another domain, the while loop is busy waiting for Find Service
    to return a handle.
    */
    auto serviceHandlesResult = com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy::FindService(l_instance);
    if(!serviceHandlesResult.HasValue())
    {
        myLogger.LogError() << "[calibration_client] getxxtrinsicFromServer():can not find calibration Service";
        return false;
    }
    auto serviceHandles = serviceHandlesResult.Value();
    if (0 != serviceHandles.size())
    {
        m_calib_proxy = std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy>(
                new com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy(serviceHandles[0U]));
    }else
    {
        myLogger.LogError() << "[calibration_client] getxxtrinsicFromServer():no handle for calibration Service";
        return false;
    }
    return true;
}

bool PersistencyService::init()
{
    // initialize m_TqDem_Proxy, if it hasn't been done before
    myLogger.LogInfo() << "persistency client (): Create instance";
    ara::com::InstanceIdentifier l_instance("19");

    /* The required service might not  have been offered by the application
    running on another domain, the while loop is busy waiting for Find Service
    to return a handle.
    */
    auto serviceHandlesResult = com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy::FindService(l_instance);
    if(!serviceHandlesResult.HasValue())
    {
        myLogger.LogError() << "[persistency_client] ():can not find calibration Service";
        return false;
    }
    auto serviceHandles = serviceHandlesResult.Value();
    if (0 != serviceHandles.size())
    {
        m_psis_proxy = std::unique_ptr<com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy>(
                new com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy(serviceHandles[0U]));
    }else
    {
        myLogger.LogError() << "[persistency_client] ():no handle for calibration Service";
        return false;
    }
    return true;
}

bool CalibrationService::getxxtrinsicFromServer(com::bosch::wave3::calibration::SensorXxtrinsic& data)
{
    auto result_getxx = m_calib_proxy->SensorXxtrinsicGet();
    //check result
    auto res_xxget = result_getxx.get();
    if(res_xxget.ret.res == com::bosch::wave3::calibration::result::kError)
    {
        myLogger.LogError() << "error SensorXxtrinsicGet!";
        return false;
    }else{
        //data = res_xxget.ret.data;
        memcpy(&data, &res_xxget.ret.data, sizeof(data));
        myLogger.LogInfo() << "success SensorXxtrinsicGet!";
    }
    return true;
}

bool CalibrationService::setxxtrinsicToServer(const com::bosch::wave3::calibration::SensorXxtrinsic& data)
{
    auto result_xx = m_calib_proxy->SensorXxtrinsicSet(data);
    //check result
    auto res_xx = result_xx.get();
    if(res_xx.ret == com::bosch::wave3::calibration::result::kError)
    {
        myLogger.LogError() << "error SensorXxtrinsicSet!";
        return false;
    }else{
        myLogger.LogInfo() << "success SensorXxtrinsicSet!";
    }
    return true;
}

bool PersistencyService::setKV(const string& key, const string& val)
{
    auto result_set = m_psis_proxy->psisSetVal(key, val);
        //check result

    auto res = result_set.get().res;

    if(res == opresult::kSuccess)
    {
        return true;
    }else
    {
        return false;
    }
}

bool PersistencyService::getKV(const string& key, string& val)
{
    auto result_get = m_psis_proxy->psisGetVal(key);
        //check result

    val = result_get.get().val;

    //myLogger.LogInfo() << "get " << key << " value is " << val;
    return true;
}

void xxtrinsic_vrte_to_aos(const com::bosch::wave3::calibration::SensorXxtrinsic& src_data,
                                calibration::SensorXxtrinsic* sample)
{
        sample->vin.vin.resize(src_data.vin.vin.size());
        std::ignore = std::copy(std::begin(src_data.vin.vin), std::end(src_data.vin.vin), std::begin(sample->vin.vin));

        sample->vehicle_info.vehicle_model_code =
            static_cast<ara_com_gw::VehicleModelCode>(src_data.vehicle_info.vehicle_type);
        sample->vehicle_info.front_suspension_type =
            static_cast<ara_com_gw::SuspensionType>(src_data.vehicle_info.front_suspension_type);
        sample->vehicle_info.rear_suspension_type =
            static_cast<ara_com_gw::SuspensionType>(src_data.vehicle_info.rear_suspension_type);
        sample->vehicle_info.tire_size = static_cast<ara_com_gw::TireSize>(src_data.vehicle_info.tire_size);

        sample->vehicle_size = {
            src_data.vehicle_size.length, src_data.vehicle_size.width, src_data.vehicle_size.wheel_base};

        sample->vehicle_status.vehicle_speed = src_data.vehicle_status.vehicle_speed;
        sample->vehicle_status.is_normal_level = src_data.vehicle_status.is_normal_level;
        sample->vehicle_status.front_left_height = src_data.vehicle_status.front_left_height;
        sample->vehicle_status.front_right_height = src_data.vehicle_status.front_right_height;
        sample->vehicle_status.rear_left_height = src_data.vehicle_status.rear_left_height;
        sample->vehicle_status.rear_right_height = src_data.vehicle_status.rear_right_height;

        sample->calib_info.date = src_data.calib_info.date;
        sample->calib_info.calib_module = static_cast<calibration::CalibModule>(src_data.calib_info.calib_module);
        sample->calib_info.version_major = src_data.calib_info.version_major;
        sample->calib_info.version_minor = src_data.calib_info.version_minor;
        sample->calib_info.version_subminor = src_data.calib_info.vversion_subminor;

        sample->sensor_ids.resize(src_data.sensor_ids.size());
        memcpy(static_cast<void*>(&sample->sensor_ids[0]),
               static_cast<const void*>(&src_data.sensor_ids[0]),
               src_data.sensor_ids.size() * sizeof(src_data.sensor_ids[0]));

        sample->sensor_intrinsics.resize(src_data.sensor_intrinsics.size());
        for (size_t i = 0U; i < src_data.sensor_intrinsics.size(); ++i)
        {
            sample->sensor_intrinsics[i].width = src_data.sensor_intrinsics[i].width;
            sample->sensor_intrinsics[i].height = src_data.sensor_intrinsics[i].height;
            sample->sensor_intrinsics[i].fx = src_data.sensor_intrinsics[i].fx;
            sample->sensor_intrinsics[i].fy = src_data.sensor_intrinsics[i].fy;
            sample->sensor_intrinsics[i].cx = src_data.sensor_intrinsics[i].cx;
            sample->sensor_intrinsics[i].cy = src_data.sensor_intrinsics[i].cy;
            sample->sensor_intrinsics[i].mean_reprojection_error =
                static_cast<vfc::float32_t>(src_data.sensor_intrinsics[i].mean_reprojection_error);
            sample->sensor_intrinsics[i].max_reprojection_error =
                static_cast<vfc::float32_t>(src_data.sensor_intrinsics[i].max_reprojection_error);
            sample->sensor_intrinsics[i].camera_model =
                static_cast<calibration::CameraModel>(src_data.sensor_intrinsics[i].camera_model);

            sample->sensor_intrinsics[i].serial_num.resize(
                static_cast<int32_t>(src_data.sensor_intrinsics[i].serial_num.size()));
            std::copy(std::begin(src_data.sensor_intrinsics[i].serial_num),
                      std::end(src_data.sensor_intrinsics[i].serial_num),
                      std::begin(sample->sensor_intrinsics[i].serial_num));

            sample->sensor_intrinsics[i].parameters.resize(
                static_cast<int32_t>(src_data.sensor_intrinsics[i].parameters.size()));
            std::copy(std::begin(src_data.sensor_intrinsics[i].parameters),
                      std::end(src_data.sensor_intrinsics[i].parameters),
                      std::begin(sample->sensor_intrinsics[i].parameters));
        }

        sample->sensor_extrinsics.resize(src_data.sensor_extrinsics.size());
        for (size_t i = 0U; i < src_data.sensor_extrinsics.size(); ++i)
        {
            sample->sensor_extrinsics[i].rx = src_data.sensor_extrinsics[i].rx;
            sample->sensor_extrinsics[i].ry = src_data.sensor_extrinsics[i].ry;
            sample->sensor_extrinsics[i].rz = src_data.sensor_extrinsics[i].rz;
            sample->sensor_extrinsics[i].tx = src_data.sensor_extrinsics[i].tx;
            sample->sensor_extrinsics[i].ty = src_data.sensor_extrinsics[i].ty;
            sample->sensor_extrinsics[i].tz = src_data.sensor_extrinsics[i].tz;

            sample->sensor_extrinsics[i].transform.resize(
                static_cast<int32_t>(src_data.sensor_extrinsics[i].transform_world.size()));
            std::ignore = std::copy(std::begin(src_data.sensor_extrinsics[i].transform_world),
                                    std::end(src_data.sensor_extrinsics[i].transform_world),
                                    std::begin(sample->sensor_extrinsics[i].transform));
        }
}

void xxtrinsic_aos_to_vrte(const calibration::SensorXxtrinsic& src_data, com::bosch::wave3::calibration::SensorXxtrinsic& xxtrinsic2vrte)
{
    namespace vrte_calib = com::bosch::wave3::calibration;
    // agw::aracom::debugPrint(src_data);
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

    for (size_t i = 0U; i < static_cast<size_t>(src_data.sensor_ids.size()); ++i)
    {
        xxtrinsic2vrte.sensor_ids[i] = static_cast<vrte_calib::SensorId>(src_data.sensor_ids[i]);
    }

    for (size_t i = 0U; i < static_cast<size_t>(src_data.sensor_intrinsics.size()); ++i)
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

    for (size_t i = 0U; i < static_cast<size_t>(src_data.sensor_extrinsics.size()); ++i)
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
    // agw::aracom::debugPrint(xxtrinsic2vrte);
}

int main(int argc, char** argv)
{
    std::cout << "start" << std::endl;
    dlt_init();
    DltContext ctx;
    //DltMessage msg;
    initDlt("ASW", "inup", ctx);

    dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] start");
    ara::core::Result<void> rt { ara::core::Initialize() };
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec { rt.Error() };
        dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] ara::core could not be initialized");
        return EXIT_FAILURE;
    }

    const std::string APP_NAME { "/intrinsicUpdateService" };    // unique identifier
    // This function initialises COM-Runtime
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));


//step 1: check flag
    PersistencyService psis_client;
    if(!psis_client.init())
    {
        dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] persistency Service not be initialized");
        return 0;
    }
    
    string val = "dummy";
    psis_client.getKV("LAST_RESULT", val);
    if(!val.empty())
    {
        myLogger.LogInfo() << "LAST_RESULT is " << val;
        string msg = "[IntrinsicUpdater] step1======== flag checked, will not update, val is " + val + ", finish =========";
        dlt_log_string(&ctx, DLT_LOG_INFO, msg.c_str());
        return 0;
    }
    dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] step1======== flag checked, will update =========");

//step 1 end


//step 2: get data from server
    CalibrationService t_client;
    if(!t_client.init())
    {
        dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] calibrationSercice init fail");

        return 0;
    }
    com::bosch::wave3::calibration::SensorXxtrinsic data;
    calibration::SensorXxtrinsic data_aos_input;
    
    if(!t_client.getxxtrinsicFromServer(data))
    {
        dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] error get xxtrinsic from serverl");
        return 0;
    }
    xxtrinsic_vrte_to_aos(data, &data_aos_input);
    dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] step2======== get data from server success =========");
//step2 end


//step3: call function
    calibration::SensorXxtrinsic data_aos_output = data_aos_input; //assign initial value from persistency storage to avoid risk
    auto ret = updateXxtrinsics(data_aos_input, data_aos_output);
    string last_result = std::to_string(static_cast<uint8_t>(ret));
    string message = "[IntrinsicUpdater] step3======== trsnaform data ret is " + last_result + "=========";
    if(ret != XxtrinsicWriteStatus::SUCCESS)
    {
        bool setret = psis_client.setKV("LAST_RESULT", last_result);
        dlt_log_string(&ctx, DLT_LOG_INFO, message.c_str());
        if(!setret)
        {
            dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] fail to update flag");
            return 0;
        }else
        {
            dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] step3 ======== writing last_result success =========");
        }

        return 0;
    }
    dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] step3======== trsnaform data success =========");
//step3 end


//step 4: write to server
    com::bosch::wave3::calibration::SensorXxtrinsic data_output;
    //xxtrinsic_aos_to_vrte(data_aos_input,data_output);
    xxtrinsic_aos_to_vrte(data_aos_output,data_output);
    if(!t_client.setxxtrinsicToServer(data_output))
    {
        dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] error set xxtrinsic to server");
        return 0;
    }
    dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] step4======== write data to server success =========");
//step4 end


//step5 write flag to server
    bool setret = psis_client.setKV("LAST_RESULT", last_result);
    if(!setret)
    {
        dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] fail to update flag");
        return 0;
    }
    ExecutionClient exec_client;
    exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    dlt_log_string(&ctx, DLT_LOG_INFO, "[IntrinsicUpdater] step5======== flag write success! =========");
//step5 end


    ara::core::Deinitialize();
    return EXIT_SUCCESS;
}
