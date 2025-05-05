
#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include "CalibrationServer.hpp"
#include "stub.h"

extern int mock_psis_open_key_flag;
extern int mock_psis_open_key_2_flag;
extern int mock_psis_recovery_key_flag;
extern int mock_psis_reset_key_flag;


using namespace rb::vrte;
int flag_get_uint8_v = 1;

class CalibrationServer_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};

int readfromFile_stub(const std::string& path, uint8_t* buffer){

    buffer = new uint8_t[900];
    for(int i=0;i<900;i++)
    {
        buffer[i] = 'a';
    }

    return 0;
}
int set_uint8_v_stub(const string& key, const std::vector<uint8_t> v) {return 1;}
int get_uint8_v_stub(const string& key, std::vector<uint8_t>& v) {
    if(flag_get_uint8_v == 1) 
        return 1;
    else 
        return -1;
}

TEST_F(CalibrationServer_UT, init){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);
    calibServer.Init();
    mock_psis_open_key_flag = 1;
    calibServer.Init();
    mock_psis_open_key_flag = 0;

    calibServer.Run();
    sleep(2);
    calibServer.Run();    // Run again
    calibServer.Shutdown();
    calibServer.Shutdown();//shutdown again
}

TEST_F(CalibrationServer_UT, EolCalibResultSet){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);
    com::bosch::wave3::calibration::EolCalibResult data;
    for(int i=0; i < 16; ++i)
    {
        data.sensor_ids.push_back(static_cast<com::bosch::wave3::calibration::SensorId>(1));
    }
    for(int i = 0; i < 16; ++i)
    {
        data.eol_calib_statuses.push_back(static_cast<com::bosch::wave3::calibration::ResultStatus>(2));
    }
    com::bosch::wave3::calibration::DeltaSensorExtrinsic ss{1.1, 2.2, 3.3, 4.4, 5.5, 6.6};
    for(int i = 0; i < 16; ++i)
    {
        data.delta_sensor_extrinsics.push_back(ss);
    }
    for(int i = 0; i < 24; ++i)
    {
        data.eol_calib_errors.push_back(static_cast<com::bosch::wave3::calibration::CalibError>(3));
    }
    calibServer.m_kvsHandle = ara::per::SharedHandle<ara::per::KeyValueStorage>();
    auto r = calibServer.EolCalibResultSet(data);
    std::cout << "*************** test ************" << std::endl;
    std::cout << "data : " << data.sensor_ids.size() << std::endl;
    auto rr = calibServer.EolCalibResultGet();
    std::cout << "*************** test ************" << std::endl;
    
    com::bosch::wave3::calibration::SensorXxtrinsic xxtrinsic;
    xxtrinsic.calib_info.date = 1314520;
    xxtrinsic.sensor_intrinsics[13].fx = 3.14;
    xxtrinsic.sensor_extrinsics[9].transform_vehicle[15] = 1.23456;
    xxtrinsic.sensor_extrinsics[15].transform_vehicle[15] = 9.9999;
    auto result_xx = calibServer.SensorXxtrinsicSet(xxtrinsic);
    auto result_getxx = calibServer.SensorXxtrinsicGet();
    calibServer.calibrationFileSet("hello");
    auto result = calibServer.calibrationFileGet();
    calibServer.provisionDataGet();

    calibServer.OnlineSensorXxtrinsicSet(xxtrinsic);
    calibServer.OnlineSensorXxtrinsicGet();

    Stub stub;
    stub.set(ADDR(rb::vrte::CalibrationServer,set_uint8_v),set_uint8_v_stub);
    stub.set(ADDR(rb::vrte::CalibrationServer,get_uint8_v),get_uint8_v_stub);
    calibServer.SensorXxtrinsicSet(xxtrinsic);
    calibServer.SensorXxtrinsicGet();

    calibServer.OnlineSensorXxtrinsicSet(xxtrinsic);
    calibServer.OnlineSensorXxtrinsicGet();
    flag_get_uint8_v = -1;
    calibServer.OnlineSensorXxtrinsicGet();
    flag_get_uint8_v = 1;

    stub.reset(ADDR(rb::vrte::CalibrationServer,set_uint8_v));
    stub.reset(ADDR(rb::vrte::CalibrationServer,set_uint8_v));
}

TEST_F(CalibrationServer_UT, print_SensorXxtrinsic){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);
    com::bosch::wave3::calibration::SensorXxtrinsic data;
    calibServer.print_SensorXxtrinsic(data);

    // mock_psis_flag = 1;
    std::string key;
    std::vector<uint8_t> v;
    calibServer.set_uint8_v(key, v);

    mock_psis_SetValue_flag = 1;
    calibServer.set_uint8_v(key, v);
    mock_psis_SetValue_flag = 0;

    calibServer.get_uint8_v(key, v);

    mock_getValueResult_flag = 1;
    calibServer.get_uint8_v(key, v);
    mock_getValueResult_flag = 0;

    mock_getValueResult_flag = 2;
    calibServer.get_uint8_v(key, v);
    mock_getValueResult_flag = 0;

    ara::core::Vector<double> v1;
    calibServer.set_double_v(key, v1);
    calibServer.get_double_v(key, v1);

    mock_psis_SetValue_flag = 1;
    calibServer.set_double_v(key, v1);
    mock_psis_SetValue_flag = 0;

    mock_getValueResult_flag = 1;
    calibServer.get_double_v(key, v1);
    mock_getValueResult_flag = 0;



    // mock_psis_flag = 0;
}

TEST_F(CalibrationServer_UT, readfromFile){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);

    uint8_t buffer[900];
    if (system("touch ./1.txt") < 0){}
    std::string path = "./1.txt";
    calibServer.readfromFile(path,buffer,900);
    if (system("rm -rf ./1.txt") < 0) {}
}

TEST_F(CalibrationServer_UT, eincDataHandler){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);
    IncData data;
    data.msg_data.push_back(0x02);
    data.msg_id = BOARD_ID;
    calibServer.eincDataHandler(data);

    data.msg_data[0] = 0x01;
    data.msg_id = PROV_DATA;
    calibServer.eincDataHandler(data);

    data.msg_id = BOARD_ID;
    calibServer.eincDataHandler(data);

    IncData data2;
    data2.msg_id = PROV_DATA;
    data2.msg_data.push_back(0x01);
    for(int i=1;i<=900;i++)
    {
        data2.msg_data.push_back(0x02);
    }
    calibServer.eincDataHandler(data2);
    calibServer.provisionDataGet();

    Stub stub;
    stub.set(ADDR(rb::vrte::CalibrationServer,readfromFile),readfromFile_stub);
    calibServer.provisionDataGet();
    stub.reset(ADDR(rb::vrte::CalibrationServer,readfromFile));
}


TEST_F(CalibrationServer_UT, EolCalibResultGet){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);
    auto rr = calibServer.EolCalibResultGet();
}

TEST_F(CalibrationServer_UT, init_1){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);

    {
        std::cout << "****************test body init_1  1****************" << std::endl;
        calibServer.Init();
        mock_psis_reset_key_flag = 0;
        mock_psis_recovery_key_flag = 0;
        mock_psis_open_key_flag = 0;
        mock_psis_open_key_2_flag = 0;

    }    

    {
        std::cout << "****************test body init_1  2****************" << std::endl;
        mock_psis_open_key_flag = 1;
        calibServer.Init();
        mock_psis_reset_key_flag = 0;
        mock_psis_recovery_key_flag = 0;
        mock_psis_open_key_flag = 0;
        mock_psis_open_key_2_flag = 0;

    }

    {
        std::cout << "****************test body init_1  3****************" << std::endl;
        mock_psis_open_key_flag = 1;
        mock_psis_recovery_key_flag = 1;
        mock_psis_reset_key_flag = 1;
        calibServer.Init();
        mock_psis_reset_key_flag = 0;
        mock_psis_recovery_key_flag = 0;
        mock_psis_open_key_flag = 0;
        mock_psis_open_key_2_flag = 0;
    }

    {
        std::cout << "****************test body init_1  3****************" << std::endl;
        mock_psis_open_key_flag = 1;
        mock_psis_recovery_key_flag = 1;
        mock_psis_reset_key_flag = 0;
        calibServer.Init();
        mock_psis_reset_key_flag = 0;
        mock_psis_recovery_key_flag = 0;
        mock_psis_open_key_flag = 0;
        mock_psis_open_key_2_flag = 0;
    }




    if (system("touch /tmp/gtest_mock_calibration.txt") < 0)
    {
    }
    const uint8_t buffer[1024] = {0};
    calibServer.writetoFile("/tmp/gtest_mock_calibration.txt", buffer, sizeof(buffer));
    if (system("rm -rf /tmp/gtest_mock_calibration.txt") < 0)
    {
    }

    calibServer.RecoverData();
    if (system("echo \"helloworld\" >> /tmp/gtest_mock_calibration_backup.txt") < 0)
    {
    }
    calibServer.m_calib_backupFile = "/tmp/gtest_mock_calibration_backup.txt";   //
    calibServer.RecoverData();

    // mock_psis_flag = 1;
    printf(":%s:%d\n", __func__, __LINE__);
    calibServer.RecoverData();
    // mock_psis_flag = 0;

    calibServer.m_calib_backupFile = "/tmp/gtest_mock_calibration_backup.txt";
    calibServer.m_online_calib_backupFile = "/tmp/gtest_mock_calibration_backup.txt";
    calibServer.RecoverData();

    Stub stub;
    stub.set(ADDR(rb::vrte::CalibrationServer,set_uint8_v),set_uint8_v_stub);
    calibServer.m_calib_backupFile = "/tmp/gtest_mock_calibration_backup.txt";
    calibServer.m_online_calib_backupFile = "/tmp/gtest_mock_calibration_backup.txt";
    calibServer.RecoverData();

    if (system("rm -rf /tmp/gtest_mock_calibration_backup.txt") < 0)
    {
    }
}

TEST_F(CalibrationServer_UT, get_uint8_v){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);
    // mock_psis_flag = 2;
    std::string key;
    std::vector<uint8_t> v;
    calibServer.get_uint8_v(key, v);
    // mock_psis_flag = 0;
}



TEST_F(CalibrationServer_UT, IMU_Calibrate_ParameterSet){
    ara::com::InstanceIdentifier instanceId_calib("18");
    rb::vrte::CalibrationServer calibServer(instanceId_calib);

    com::bosch::wave3::calibration::IMU_Calibrate_Parameter para; 

    calibServer.IMU_Calibrate_ParameterSet(para);


    mock_psis_SetValue_flag = 1;
    calibServer.IMU_Calibrate_ParameterSet(para);
    mock_psis_SetValue_flag = 0;

    para.calib_errors.push_back(static_cast<com::bosch::wave3::calibration::imu_CalibError>(0));
    calibServer.IMU_Calibrate_ParameterSet(para);


    calibServer.IMU_Calibrate_ParameterGet();

    mock_getValueResult_flag = 1;
    calibServer.IMU_Calibrate_ParameterGet();
    mock_getValueResult_flag = 0;


}
