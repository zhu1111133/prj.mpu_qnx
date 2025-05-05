#include "CalibrationServer.hpp"
#include <ara/core/initialization.h>    /*PRQA S 1012 EOF*/
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>

// using namespace com::bosch::wave3::sysinfo; /*PRQA S 2521, 2519 EOF*/
// using namespace rb::bosch::variant::hu;
namespace rb
{
namespace vrte
{
using namespace ara::core;   /*PRQA S 2519 EOF*/
using namespace ara::per;
using namespace com::bosch::wave3::calibration; /*PRQA S 2522, 2519 EOF*/
CalibrationServer::CalibrationServer(const ara::com::InstanceIdentifier &f_instance, const ara::com::MethodCallProcessingMode& mode)
    : com::bosch::wave3::calibration::skeleton::CalibrationInterfaceSkeleton(f_instance, mode)  /*PRQA S 4050, 4052 EOF*/
    , m_logger(ara::log::CreateLogger("VAR", "CalibrationServer SoftwareComponent",
                                  ara::log::LogLevel::kVerbose))
    , m_thread{}
    , m_timer_thread{}
    , m_promise{}
    , m_timerRunning{}
    , mymutex{}
    , m_kvsHandle{}
    , m_sensor_xxtrinsic{}
    , m_online_sensor_xxtrinsic{}
    , m_prov_data{}
{
    m_logger.LogInfo() << "CalibrationServer::CalibrationServer";
}
/*PRQA S 2446 EOF #RB_DEVIATION_PJ-W3_qacpp_2446*/
void CalibrationServer::print_EolCalibResult(const EolCalibResult& data)
{
    std::string str_sensor_ids = "[";
    for(const auto i: data.sensor_ids)
    {
        str_sensor_ids += std::to_string(static_cast<uint8_t>(i));
        str_sensor_ids += ", ";
    }
    str_sensor_ids = str_sensor_ids.substr(0, str_sensor_ids.length()-2) +"]";

    std::string str_eol_calib_statuses = "[";
    for(const auto i: data.eol_calib_statuses)
    {
        str_eol_calib_statuses += std::to_string(static_cast<uint8_t>(i));
        str_eol_calib_statuses += ", ";
    }
    str_eol_calib_statuses = str_eol_calib_statuses.substr(0, str_eol_calib_statuses.length()-2) +"]";

    int32_t count = 0;
    std::string str_delta_sensor_extrinsics;
    for(const auto& i : data.delta_sensor_extrinsics)
    {
        ++count;
        if(count%6 == 1) {str_delta_sensor_extrinsics += "{" + std::to_string(i.delta_roll) + ",";}
        else if(count%6 == 2) {str_delta_sensor_extrinsics += std::to_string(i.delta_pitch) + ",";}
        else if(count%6 == 3) {str_delta_sensor_extrinsics += std::to_string(i.delta_yaw) + ",";}
        else if(count%6 == 4) {str_delta_sensor_extrinsics += std::to_string(i.delta_x) + ",";}
        else if(count%6 == 5) {str_delta_sensor_extrinsics += std::to_string(i.delta_y) + ",";}
        else {str_delta_sensor_extrinsics += std::to_string(i.delta_z) + "} ";}
    }
    std::string str_eol_calib_errors = "[";
    for(const auto i: data.eol_calib_errors)
    {
        str_eol_calib_errors += std::to_string(static_cast<uint8_t>(i));
        str_eol_calib_errors += ", ";
    }
    str_eol_calib_errors = str_eol_calib_errors.substr(0, str_eol_calib_errors.length()-2) +"]";

    m_logger.LogInfo() << "EolCalibResult is";
    m_logger.LogInfo() << "sensor_ids:       " << str_sensor_ids;
    m_logger.LogInfo() << "eol_calib_statuses: " << str_eol_calib_statuses;
    m_logger.LogInfo() << "delta_sensor_extrinsics:" << str_delta_sensor_extrinsics;
    m_logger.LogInfo() << "eol_calib_errors: " << str_eol_calib_errors;
}
/*PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
void CalibrationServer::print_SensorXxtrinsic(const SensorXxtrinsic& data)
{
    m_logger.LogInfo() << "SensorXxtrinsic is";
    const string str_vin(data.vin.vin.begin(), data.vin.vin.end());
    m_logger.LogInfo() << "vin: " << str_vin;
}

ara::core::Future<OutputEolCalibResultSet> CalibrationServer::EolCalibResultSet(const EolCalibResult input0) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
{
    m_logger.LogInfo() << "CalibrationServer::EolCalibResultSet";
    // auto sensor_ids       = input0.sensor_ids;
    // auto eol_calib_statuses = input0.eol_calib_statuses;
    // auto delta_sensor_extrinsics= input0.delta_sensor_extrinsics;
    // auto eol_calib_errors = input0.eol_calib_errors;
    print_EolCalibResult(input0);
    std::vector<uint8_t> sensor_ids;
    for(const auto i : input0.sensor_ids)
    {
        sensor_ids.push_back(static_cast<uint8_t>(i));
    }
    std::vector<uint8_t> eol_calib_statuses;
    for(const auto i: input0.eol_calib_statuses)
    {
        eol_calib_statuses.push_back(static_cast<uint8_t>(i));
    }
    ara::core::Vector<double> delta_sensor_extrinsics;
    for(const auto& i : input0.delta_sensor_extrinsics)
    {
        delta_sensor_extrinsics.push_back(i.delta_roll);
        delta_sensor_extrinsics.push_back(i.delta_pitch);
        delta_sensor_extrinsics.push_back(i.delta_yaw);
        delta_sensor_extrinsics.push_back(i.delta_x);
        delta_sensor_extrinsics.push_back(i.delta_y);
        delta_sensor_extrinsics.push_back(i.delta_z);
    }
    std::vector<uint8_t> eol_calib_errors;
    for(const auto i : input0.eol_calib_errors)
    {
        eol_calib_errors.push_back(static_cast<uint8_t>(i));
    }

    {
    const std::lock_guard<std::mutex> guard(mymutex);
    std::ignore = set_uint8_v("sensor_ids", sensor_ids);
    std::ignore = set_uint8_v("eol_calib_statuses", eol_calib_statuses);
    std::ignore = set_double_v("delta_sensor_extrinsics", delta_sensor_extrinsics);
    std::ignore = set_uint8_v("eol_calib_errors", eol_calib_errors);
    std::ignore = m_kvsHandle->SyncToStorage();
    }

    ara::core::Promise<OutputEolCalibResultSet> promise;
    OutputEolCalibResultSet output;
    output.ret = result::kSuccess;
    promise.set_value(output);
    return promise.get_future();
}

ara::core::Future<OutputEolCalibResultGet> CalibrationServer::EolCalibResultGet(void)
{
    m_logger.LogInfo() << "CalibrationServer::EolCalibResultGet";
    ara::core::Promise<OutputEolCalibResultGet> promise;
    OutputEolCalibResultGet output;
    output.ret.res = result::kSuccess;

    std::vector<uint8_t> sensor_ids;
    std::vector<uint8_t> eol_calib_statuses;
    ara::core::Vector<double> delta_sensor_extrinsics;
    std::vector<uint8_t> eol_calib_errors;

    {
    const std::lock_guard<std::mutex> guard(mymutex);
    std::ignore = get_uint8_v("sensor_ids", sensor_ids);
    std::ignore = get_uint8_v("eol_calib_statuses", eol_calib_statuses);
    std::ignore = get_double_v("delta_sensor_extrinsics", delta_sensor_extrinsics);
    std::ignore = get_uint8_v("eol_calib_errors", eol_calib_errors);
    }

    for(const auto i : sensor_ids)
    {
        output.ret.data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(i)); /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    }
    for(const auto i : eol_calib_statuses)
    {
        output.ret.data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(i));
    }
    struct DeltaSensorExtrinsic ss;
    int32_t count = 0;
    for(const auto i : delta_sensor_extrinsics)
    {
        ++count;
        if(count%6 == 1) 
        {
            ss.delta_roll = i; /*PRQA S 4060 EOF*/
        }
        else if(count%6 == 2) {ss.delta_pitch = i;}
        else if(count%6 == 3) {ss.delta_yaw = i;}
        else if(count%6 == 4) {ss.delta_x = i;}
        else if(count%6 == 5) {ss.delta_y = i;}
        else {ss.delta_z = i; output.ret.data.delta_sensor_extrinsics.push_back(ss);}
    }
    for(const auto i : eol_calib_errors)
    {
        output.ret.data.eol_calib_errors.push_back(static_cast<com::bosch::wave3::calibration::CalibError>(i));
    }

    print_EolCalibResult(output.ret.data);
    promise.set_value(output);
    return promise.get_future();
}
/* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_certcppcm_3705 */
/*PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008*/
ara::core::Future<OutputSensorXxtrinsicSet> CalibrationServer::SensorXxtrinsicSet(const SensorXxtrinsic input0)
{
    m_logger.LogInfo() << "CalibrationServer::SensorXxtrinsicSet";
    ara::core::Promise<OutputSensorXxtrinsicSet> promise;
    OutputSensorXxtrinsicSet output{};
    output.ret = result::kSuccess;

    constexpr int32_t size{sizeof(input0)};
    const uint8_t* const buffer = reinterpret_cast<const uint8_t*>(&input0);

    {
    const std::lock_guard<std::mutex> guard(mymutex);
    m_sensor_xxtrinsic.assign(buffer, buffer+size);
    if(0 != set_uint8_v("sensor_xxtrinsic", m_sensor_xxtrinsic))
    {
        output.ret = result::kError;
    }else
    {
        std::ignore = m_kvsHandle->SyncToStorage();
    }
    }
    onUpdateXxtrinsic(input0);
    const uint8_t* const bf = buffer;
    std::ignore = writetoFile(m_calib_backupFile, bf, size);

    promise.set_value(output);
    return promise.get_future();
}
ara::core::Future<OutputSensorXxtrinsicGet> CalibrationServer::SensorXxtrinsicGet(void)
{
    m_logger.LogInfo() << "CalibrationServer::SensorXxtrinsicGet";
    ara::core::Promise<OutputSensorXxtrinsicGet> promise;
    OutputSensorXxtrinsicGet output{};
    std::ignore = memset(&output.ret.data, 0, sizeof(output.ret.data));   /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
    output.ret.res = result::kSuccess;

    {
    const std::lock_guard<std::mutex> guard(mymutex);
    if(0 != get_uint8_v("sensor_xxtrinsic", m_sensor_xxtrinsic))
    {
        output.ret.res = result::kError;
    }else
    {
        std::ignore = memcpy(&(output).ret.data, m_sensor_xxtrinsic.data(), m_sensor_xxtrinsic.size());
    }
    }

    promise.set_value(output);
    return promise.get_future();
}
ara::core::Future<OutputOnlineSensorXxtrinsicSet> CalibrationServer::OnlineSensorXxtrinsicSet(const SensorXxtrinsic input0)
{
    m_logger.LogInfo() << "CalibrationServer::OnlineSensorXxtrinsicSet";
    ara::core::Promise<OutputOnlineSensorXxtrinsicSet> promise;
    OutputOnlineSensorXxtrinsicSet output{};
    output.ret = result::kSuccess;

    constexpr int32_t size{sizeof(input0)};
    const uint8_t* const buffer = reinterpret_cast<const uint8_t*>(&input0);


    {
    const std::lock_guard<std::mutex> guard(mymutex);
    m_online_sensor_xxtrinsic.assign(buffer, buffer+size);
    if(0 != set_uint8_v("online_sensor_xxtrinsic", m_online_sensor_xxtrinsic))
    {
        output.ret = result::kError;
    }else
    {
        std::ignore = m_kvsHandle->SyncToStorage();
    }
    }
    onUpdateOnlineXxtrinsic(input0);
    const uint8_t* const bf = buffer;
    std::ignore = writetoFile(m_online_calib_backupFile, bf, size);

    promise.set_value(output);
    return promise.get_future();
}
ara::core::Future<OutputOnlineSensorXxtrinsicGet> CalibrationServer::OnlineSensorXxtrinsicGet(void)
{
    m_logger.LogInfo() << "CalibrationServer::OnlineSensorXxtrinsicGet";
    ara::core::Promise<OutputOnlineSensorXxtrinsicGet> promise;
    OutputOnlineSensorXxtrinsicGet output{};
    output.ret.res = result::kSuccess;

    {
    const std::lock_guard<std::mutex> guard(mymutex);
    const int32_t ret = get_uint8_v("online_sensor_xxtrinsic", m_online_sensor_xxtrinsic);
    //for online calibration data, is key not exist, means update from OTA1, then regard ara::per::PerErrc::kKeyNotFound as success
    if(-1 == ret)
    {
        output.ret.res = result::kError;
    }else
    {
        std::ignore = memcpy(&(output).ret.data, m_online_sensor_xxtrinsic.data(), m_online_sensor_xxtrinsic.size());
    }
    }

    promise.set_value(output);
    return promise.get_future();
}
ara::core::Future<OutputcalibrationFileSet> CalibrationServer::calibrationFileSet(const string _input0)
{
    //not used yet
    // static_cast<void>(input0);
    m_logger.LogInfo() << "CalibrationServer::calibrationFileSet";
    ara::core::Promise<OutputcalibrationFileSet> promise;
    //TODO: fill code, set to persistency
    OutputcalibrationFileSet output;
    output.ret = result::kSuccess;
    promise.set_value(output);
    return promise.get_future();
}

ara::core::Future<OutputcalibrationFileGet> CalibrationServer::calibrationFileGet(void)
{
    //not used yet
    m_logger.LogInfo() << "CalibrationServer::calibrationFileGet";
    ara::core::Promise<OutputcalibrationFileGet> promise;
    OutputcalibrationFileGet output;
    output.ret.res = result::kSuccess;
    output.ret.data = "{success}"; //TODO: fill actual data
    promise.set_value(output);
    return promise.get_future();
}
/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
int32_t CalibrationServer::readfromFile(const std::string& path, uint8_t* buffer, uint32_t len)
{
    std::ifstream ifs;
    ifs.open(path, std::ios::in|std::ios::binary);
    if(!ifs.is_open())
    {
        return -1;
    }
    std::ignore = ifs.read((char*)buffer, len);
    ifs.close();
    return 0;
}

int32_t CalibrationServer::writetoFile(const std::string& path, const uint8_t* buffer, int32_t len)
{
    std::ofstream ofs(path);
    //ofs.open(path, std::ios::in|std::ios::binary);
    if(!ofs.is_open())
    {
        m_logger.LogError() << "error write to file " << path;
        return -1;
    }
    std::ignore = ofs.write(reinterpret_cast<const char*>(buffer), len);
    ofs.close();
    return 0;
}

ara::core::Future<OutputprovisionDataGet> CalibrationServer::provisionDataGet(void)
{
    m_logger.LogInfo() << "CalibrationServer::provisionDataGet";
    uint8_t buffer[900];    /*PRQA S 2410 EOF*/
    std::vector<uint8_t> vec(900, 0xff); //TODO: fill actual data, no need to store in persistency
    if(0 == readfromFile("/persis/provisionData", &buffer[0], 900)){/*PRQA S 3840 EOF*/
        vec.assign(&buffer[0],&buffer[0]+900);
    }
    ara::core::Promise<OutputprovisionDataGet> promise;
    OutputprovisionDataGet output;
    output.ret.res = result::kSuccess;
    //output.ret.data = vec;
    if(0 != m_prov_data.size())
    {
        output.ret.data = m_prov_data;
    }else
    {
        output.ret.data = vec; //for test purpose
    }
    promise.set_value(output);
    return promise.get_future();
}

void CalibrationServer::ThreadTx(std::future<std::int32_t> &&future)    // TODO: MISRA A8-4-8
{
    while (true)
    {
        // Get a timestamp for the beginning of this iteration
        const auto start = std::chrono::high_resolution_clock::now();/*PRQA S 2325 EOF*/
        if (future.wait_until(start + std::chrono::milliseconds(1000)) == std::future_status::ready)
        {
            m_logger.LogInfo() << "[CalibrationServer] ThreadTx(): reason for stopping: " << future.get();
            break;
        }

        // publishBuildInfo();
    }
    m_logger.LogInfo() << "[CalibrationServer] ThreadTx(): Event tx thread stopping...";
}

int32_t CalibrationServer::set_uint8_v(const string& key, const std::vector<uint8_t> v)
{
    const auto res = m_kvsHandle->SetValue<std::vector<uint8_t> >(key, v);
    if(!res.HasValue())/*PRQA S 3145 EOF*/
    {
        m_logger.LogError() << "error set value to db: " << key << " due to " << res.Error().Message().data();
        return -1;
    }else
    {
        m_logger.LogInfo() << "success set value to db " << key;
    }
    return 0;
}

int32_t CalibrationServer::get_uint8_v(const string& key, std::vector<uint8_t>& v)
{
    const auto res = m_kvsHandle->GetValue<std::vector<uint8_t> >(key);
    if(!res.HasValue())
    {
        m_logger.LogError() << "error get value from db: " << key << " due to " << res.Error().Message().data();
        if(res.Error() == ara::per::PerErrc::kKeyNotFound)
        {
            m_logger.LogError() << "key not found";
            return -2;
        }else
        {
            //general error
            return -1;
        }
    }
    v = res.Value();
    return 0;
}

int32_t CalibrationServer::set_double_v(const string& key, std::vector<double> v) /*PRQA S 2666 EOF*/
{
    //ara::core::Vector<uint8_t> tmpv{3, 3};
    //auto res = m_kvsHandle->SetValue<ara::core::Vector<uint8_t> >(key, tmpv); //will success

    //VRTE persistency does not support config data with type vector<double>, only support vector<uint8_t>
    //as a workaround, need to create key runtime using another key name
    const string key_2 = key + "_2";
    const auto res = m_kvsHandle->SetValue<ara::core::Vector<double> >(key_2, v); //will report error
    if(!res.HasValue())
    {
        m_logger.LogError() << "error set value to db: " << key << " due to " << res.Error().Message().data();
        return -1;
    }else
    {
        m_logger.LogInfo() << "success set value to db " << key;
    }
    return 0;
}

int32_t CalibrationServer::get_double_v(const string& key, ara::core::Vector<double>& v)
{
    //VRTE persistency does not support config data with type vector<double>, only support vector<uint8_t>
    //as a workaround, need to create key runtime using another key name
    const string key_2 = key + "_2";
    const auto res = m_kvsHandle->GetValue<ara::core::Vector<double> >(key_2);
    if(!res.HasValue())
    {
        m_logger.LogError() << "error get value from db: " << key << " due to " << res.Error().Message().data();
        return -1;
    }
    v = res.Value();
    return 0;
}

int32_t CalibrationServer::Init()
{
    m_logger.LogInfo() << "CalibrationServer::Init";
    const std::string APP_NAME{"/CalibrationServer"};    // unique identifier
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    const auto openResult = OpenKeyValueStorage(InstanceSpecifier("calibrationInfo"));
    if (openResult.HasValue())
    {
        m_kvsHandle = openResult.Value();
    }
    else
    {
        const auto openErmsg = openResult.Error().Message();      /*PRQA S 2325 EOF*/
        m_logger.LogError() << "Failed to open key-value-storage due to: "
                            << openErmsg.data();
        // recovery data
        const auto recoverResult = RecoverKeyValueStorage(InstanceSpecifier("calibrationInfo"));
        if (!recoverResult.HasValue()) { /*PRQA S 3145 EOF*/
            //  If Persistency is not able to recover using the redundancy, it shall report kValidationFailed
            const auto recoverErmsg = recoverResult.Error().Message();
            m_logger.LogError() << "Failed to recovery key-value-storage due to: "
                                << recoverErmsg.data();

            const auto resetResult = ResetKeyValueStorage(InstanceSpecifier("calibrationInfo"));
            if (!resetResult.HasValue()) {
                const auto resetErmsg = resetResult.Error().Message();
                m_logger.LogError() << "Failed to reset key-value-storage due to: "
                                    << resetErmsg.data();
                return -1;
            }
        }
        m_logger.LogInfo() << "calibrationInfo recovery complete";
        const auto openResult2 = OpenKeyValueStorage(InstanceSpecifier("calibrationInfo"));
        if (openResult2.HasValue())
        {
            m_kvsHandle = openResult2.Value();
        }else
        {
            m_logger.LogError() << "after recover, failed to open key-value-storage due to: "
                            << openErmsg.data();
            return -1;
        }
    }
    variantIncHandler::getInstance().registDataCallback(std::bind(&CalibrationServer::eincDataHandler, this,  std::placeholders::_1));

    const std::vector<uint8_t> req{REQ_SINGLE, 0, PROV_DATA};
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, MASTER_MCU, PROV_DATA, req, wave3::einc::CHAN_NAME_SYSTEM_INFO);

    std::ignore = this->OfferService();
    return 0;
}

int32_t CalibrationServer::Run()
{
    m_logger.LogInfo() << "CalibrationServer::Run";
        // start thread
    if (m_thread.joinable() == false)
    {
        m_thread = std::thread(&CalibrationServer::ThreadTx, this, std::move(m_promise.get_future()));
        m_logger.LogInfo() << "[CalibrationServer] Run(): ThreadTx created";
    }
    return 0;
}

int32_t CalibrationServer::Shutdown()
{
    // Stop offer server
    m_logger.LogInfo() << "[CalibrationServer] Shutdown(): Stop offering Service";
    this->StopOfferService();
    // join thread // Wait for shutdown
    //#todo: add reason for shutdown
    if (m_thread.joinable() == true)
    {
        m_promise.set_value(1U);    // will cause MISRA errors
        m_thread.join();
    }
    return 0;
}

void CalibrationServer::eincDataHandler(IncData data)
{
    m_logger.LogInfo() << "calibrationServer: get einc data";
    if(data.msg_data[0] != RET_SUCCESS)
    {
        m_logger.LogError() << "error return code " << data.msg_data[0];
        return;
    }
    /* PRQA S 4018 EOF #RB_DEVIATION_PJ-W3_qacpp_4018 */
    switch(data.msg_id)
    {
        case PROV_DATA:
        {
            if(1+PROV_DATA_SIZE != data.msg_data.size())
            {
                m_logger.LogError() << "error receive mcu prov data, actual size is " << data.msg_data.size();
                return;
            }else
            {
                m_prov_data.assign(&data.msg_data[1], &data.msg_data[PROV_DATA_SIZE+1]);
                m_logger.LogInfo() << "get PROV_DATA: ";
            }
            break;
        }
            
        default:
        {
            m_logger.LogDebug() << "calibrationServer skip msg_id: " << data.msg_id;
            break;
        }

    }
}

void CalibrationServer::onUpdateXxtrinsic(const SensorXxtrinsic& data)
{
    m_logger.LogInfo() << "[CalibrationServer] onUpdateXxtrinsic()";

    // allocate memory for event object
    auto allocate_result = this->xxtrinsic.Allocate(); //event
    auto l_topic = std::move(allocate_result).Value();

    l_topic->calib_info = data.calib_info;         /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    l_topic->sensor_extrinsics = data.sensor_extrinsics;
    l_topic->sensor_ids = data.sensor_ids;
    l_topic->sensor_intrinsics = data.sensor_intrinsics;
    l_topic->vehicle_info = data.vehicle_info;
    l_topic->vehicle_size = data.vehicle_size;
    l_topic->vehicle_status = data.vehicle_status;
    l_topic->vin = data.vin;

    std::ignore = this->xxtrinsic.Send(std::move(l_topic));
    m_logger.LogInfo() << "[CalibrationServer] onUpdateXxtrinsic finished";
}

void CalibrationServer::onUpdateOnlineXxtrinsic(const SensorXxtrinsic& data)
{
    m_logger.LogInfo() << "[CalibrationServer] onUpdateOnlineXxtrinsic()";

    // allocate memory for event object
    auto allocate_result = this->onlinexxtrinsic.Allocate(); //event
    auto l_topic = std::move(allocate_result).Value();

    l_topic->calib_info = data.calib_info;
    l_topic->sensor_extrinsics = data.sensor_extrinsics;
    l_topic->sensor_ids = data.sensor_ids;
    l_topic->sensor_intrinsics = data.sensor_intrinsics;
    l_topic->vehicle_info = data.vehicle_info;
    l_topic->vehicle_size = data.vehicle_size;
    l_topic->vehicle_status = data.vehicle_status;
    l_topic->vin = data.vin;

    std::ignore = this->onlinexxtrinsic.Send(std::move(l_topic));
    m_logger.LogInfo() << "[CalibrationServer] onUpdateOnlineXxtrinsic finished";
}

void CalibrationServer::RecoverData()
{
    m_logger.LogInfo() << "performing recover Xxtrinsic";

    constexpr uint32_t size = sizeof(SensorXxtrinsic);
    uint8_t buffer[size] = {0};  /*PRQA S 0154 EOF*/
// offline/eol/after-sale calibration data
    if(0 != readfromFile(m_calib_backupFile, &buffer[0], size))
    {
        m_logger.LogInfo() << "maiden installation, nothing to be recover for calibration data";
        return;
    }

    {
    const std::lock_guard<std::mutex> guard(mymutex);
    m_sensor_xxtrinsic.assign(&buffer[0], &buffer[0]+size);
    if(0 == set_uint8_v("sensor_xxtrinsic", m_sensor_xxtrinsic))
    {
        std::ignore = m_kvsHandle->SyncToStorage();
        m_logger.LogInfo() << "recover Xxtrinsic success!";
    }
    }
//online calibration parameter
    if(0 != readfromFile(m_online_calib_backupFile, &buffer[0], size))
    {
        m_logger.LogInfo() << "maiden installation, nothing to be recover for online calibration data";
        return;
    }

    {
    const std::lock_guard<std::mutex> guard(mymutex);
    m_online_sensor_xxtrinsic.assign(&buffer[0], &buffer[0]+size);
    if(0 == set_uint8_v("online_sensor_xxtrinsic", m_online_sensor_xxtrinsic))
    {
        std::ignore = m_kvsHandle->SyncToStorage();
        m_logger.LogInfo() << "recover Online Xxtrinsic success!";
    }
    }
}

ara::core::Future<OutputIMU_Calibrate_ParameterSet> CalibrationServer::IMU_Calibrate_ParameterSet(const IMU_Calibrate_Parameter input0)
{
    m_logger.LogInfo() << "CalibrationServer::IMU_Calibrate_ParameterSet";

    const auto res1 = m_kvsHandle->SetValue<uint8_t>("imu_code", static_cast<uint8_t>(input0.code));
    const auto res2 = m_kvsHandle->SetValue<double>("imu_roll", input0.roll);
    const auto res3 = m_kvsHandle->SetValue<double>("imu_pitch", input0.pitch);
    const auto res4 = m_kvsHandle->SetValue<double>("imu_yaw", input0.yaw);
    std::vector<uint8_t> imu_calib_errors;
    if(input0.calib_errors.empty())
    {
        m_logger.LogInfo() << "calib_errors empty";
        imu_calib_errors.push_back(0);
    }
    else
    {
        for(const auto i : input0.calib_errors)
        {
            imu_calib_errors.push_back(static_cast<uint8_t>(i));
        }
    }

    const auto res5 = m_kvsHandle->SetValue<std::vector<uint8_t> >("imu_calib_errors", imu_calib_errors);

    ara::core::Promise<OutputIMU_Calibrate_ParameterSet> promise;
    OutputIMU_Calibrate_ParameterSet output;
    if(res1.HasValue() && res2.HasValue() && res3.HasValue() && res4.HasValue() && res5.HasValue())
    {
        m_kvsHandle->SyncToStorage();
        m_logger.LogInfo() << "set IMU_Calibrate_Parameter success";
        output.ret = result::kSuccess;
    }else
    {
        m_logger.LogError() << "set IMU_Calibrate_Parameter fail";
        output.ret = result::kError;
    }

    promise.set_value(output);
    return promise.get_future();
}

ara::core::Future<OutputIMU_Calibrate_ParameterGet> CalibrationServer::IMU_Calibrate_ParameterGet(void)
{
    IMU_Calibrate_Parameter imuData{};
    const auto res1 = m_kvsHandle->GetValue<uint8_t>("imu_code");
    if(res1)
    {
        imuData.code = static_cast<TYPE_IMU_CALI_RES_CODE>(res1.Value());
    }

    const auto res2 = m_kvsHandle->GetValue<double>("imu_roll");
    if(res2)
    {
        imuData.roll = res2.Value();
    }

    const auto res3 = m_kvsHandle->GetValue<double>("imu_pitch");
    if(res3)
    {
        imuData.pitch = res3.Value();
    }

    const auto res4 = m_kvsHandle->GetValue<double>("imu_yaw");
    if(res4)
    {
        imuData.yaw = res4.Value();
    }

    const auto res5 = m_kvsHandle->GetValue<std::vector<uint8_t> >("imu_calib_errors");
    if(res5)
    {
        for(const auto i: res5.Value())
        {
            imuData.calib_errors.push_back(static_cast<imu_CalibError>(i));
        }
    }
    m_logger.LogInfo() << "CalibrationServer::IMU_Calibrate_ParameterGet";
    ara::core::Promise<OutputIMU_Calibrate_ParameterGet> promise;
    OutputIMU_Calibrate_ParameterGet output;
    output.ret.data = imuData;
    output.ret.res = result::kSuccess;
    promise.set_value(output);
    return promise.get_future();
}

}   // namespace vrte
}   // namespace rb
