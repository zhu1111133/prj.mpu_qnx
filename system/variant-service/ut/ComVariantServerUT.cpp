
#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include "ara/core/result.h"
#include "ComVariantServer.hpp"
#include "stub.h"
using namespace rb::vrte;


extern int mock_psis_open_key_flag;
extern int mock_psis_open_key_2_flag;
extern int mock_psis_recovery_key_flag;
extern int mock_psis_reset_key_flag;

 int mock_psis_key_exist_flag = 0;

 int mock_getValueResult_flag = 0;

 int mock_psis_SetValue_flag = 0;


class ComVariantServer_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};

TEST_F(ComVariantServer_UT, init){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);
    variantServer.Init();
    variantServer.Run();
    sleep(2);
    variantServer.Run();//run again
    variantServer.Shutdown();
    variantServer.Shutdown();//shutdown again
}



TEST_F(ComVariantServer_UT, GETDID){
    
    {
        ara::com::InstanceIdentifier instanceId_variant("17");
        rb::vrte::ComVariantServer variantServer(instanceId_variant);
        auto result2 = variantServer.SetByDID("F188", "q2adw");
        auto result = variantServer.GetByDID("F188");
    }

    {
        ara::com::InstanceIdentifier instanceId_variant("17");
        rb::vrte::ComVariantServer variantServer(instanceId_variant);
        auto result2 = variantServer.SetByDID("UT_1", "123548");
        auto result3 = variantServer.GetByDID("UT_1");
    }

    {
        ara::com::InstanceIdentifier instanceId_variant("17");
        rb::vrte::ComVariantServer variantServer(instanceId_variant);
        uint8_vec input{12,4,5,1};
        auto result3 = variantServer.SetByDID("UT_2", input);
        auto result4 = variantServer.GetByDID("UT_2");
    }

    {
        ara::com::InstanceIdentifier instanceId_variant("17");
        rb::vrte::ComVariantServer variantServer(instanceId_variant);
        auto result2 = variantServer.SetByDID("UT_3", "123548");
        auto result3 = variantServer.GetByDID("UT_3");
    }

    {
        ara::com::InstanceIdentifier instanceId_variant("17");
        rb::vrte::ComVariantServer variantServer(instanceId_variant);
        auto result2 = variantServer.SetByDID("UT_4", "123548");
        auto result3 = variantServer.GetByDID("UT_4");
    }
}


TEST_F(ComVariantServer_UT, GetSysInfo){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);
    auto result = variantServer.GetSysInfo();

    {
        auto result = variantServer.GetSparePartNumber();
        variantServer.SetSparePartNumber("hello");
        auto result2 = variantServer.GetEcuSerialNumber();
        variantServer.SetEcuSerialNumber("hello");
        auto result3 = variantServer.GetVinDataIdentifier();
        variantServer.SetVinDataIdentifier("hello");
        auto result4 = variantServer.GetProductPartNumber();
        variantServer.SetProductPartNumber("hello");
        auto result5 = variantServer.GetProductSerialNumber();
        variantServer.SetProductSerialNumber("hello");
    }
    {
        variantServer.m_bootchainType = rb::bosch::variant::hu::bootchainType::BOOTCHAIN_TYPEA;
        auto result = variantServer.GetUpdateInfo();
        variantServer.SetSparePartNumber("hello");
        variantServer.SetEcuSerialNumber("hello");

        variantServer.m_bootchainType = rb::bosch::variant::hu::bootchainType::BOOTCHAIN_TYPEB;
        auto result1 = variantServer.GetUpdateInfo();
        variantServer.SetSparePartNumber("hello");
        variantServer.SetEcuSerialNumber("hello");

        variantServer.m_bootchainType = rb::bosch::variant::hu::bootchainType::BOOTCHAIN_UNKNOWN;
        auto result2 = variantServer.GetUpdateInfo();
    }
    
}




TEST_F(ComVariantServer_UT, eincDataHandler){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);
    IncData data;
    data.msg_data.push_back(0x02);
    data.msg_id = BOARD_ID;
    variantServer.eincDataHandler(data);

    data.msg_data[0] = 0x01;
    variantServer.eincDataHandler(data);

    data.msg_id = BOOTLOADER_ID;
    variantServer.eincDataHandler(data);

    data.msg_id = MCU_SW_VER;
    variantServer.eincDataHandler(data);

    data.msg_id = PCBA_DMC;
    variantServer.eincDataHandler(data);

    data.msg_id = PROV_DATA;
    variantServer.eincDataHandler(data);

    std::cout << "************************ inc data2 Board ID *****************************" << std::endl;
    IncData data2;
    data2.msg_data.push_back(0x01);
    data2.msg_data.push_back(0x02);
    data2.msg_data.push_back(0x03);
    data2.msg_data.push_back(0x04);

    data2.msg_id = BOARD_ID;
    data2.origin = MASTER_MCU;
    variantServer.eincDataHandler(data2);
    data2.origin = SLAVE_MCU;
    variantServer.eincDataHandler(data2);
    data2.origin = SLAVE_FSI;
    variantServer.eincDataHandler(data2);

    std::cout << "************************ inc data2 BOOTLOADER_ID *****************************" << std::endl;
    IncData data3;
    data3.msg_data.push_back(0x01);
    for(int i=1;i<=30;i++)
    {
        data3.msg_data.push_back(0x02);
    }
    data3.msg_id = BOOTLOADER_ID;
    data3.origin = MASTER_MCU;
    variantServer.eincDataHandler(data3);
    data3.origin = SLAVE_MCU;
    variantServer.eincDataHandler(data3);
    data3.origin = SLAVE_FSI;
    variantServer.eincDataHandler(data3);

    std::cout << "************************ inc data2 MCU_SW_VER *****************************" << std::endl;
    IncData data4;
    data4.msg_data.push_back(0x01);
    for(int i=1;i<=36;i++)
    {
        data4.msg_data.push_back(0x02);
    }
    data4.msg_id = MCU_SW_VER;
    data4.origin = MASTER_MCU;
    variantServer.eincDataHandler(data4);
    data4.origin = SLAVE_MCU;
    variantServer.eincDataHandler(data4);
    data4.origin = SLAVE_FSI;
    variantServer.eincDataHandler(data4);
    for(int i=1;i<=20;i++)
    {
        data4.msg_data.push_back(0x02);
    }
    variantServer.eincDataHandler(data4);

    std::cout << "************************ inc data2 PCBA_DMC  *****************************" << std::endl;
    IncData data5;
    data5.msg_data.push_back(0x01);
    for(int i=1;i<=32;i++)
    {
        data5.msg_data.push_back(0x02);
    }
    data5.msg_id = PCBA_DMC;
    data5.origin = MASTER_MCU;
    variantServer.eincDataHandler(data5);
    data5.origin = SLAVE_MCU;
    variantServer.eincDataHandler(data5);
    data5.origin = SLAVE_FSI;
    variantServer.eincDataHandler(data5);
}

TEST_F(ComVariantServer_UT, init_1){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);

    {
        std::cout << "****************test body init_1  1****************" << std::endl;
        variantServer.Init();
        mock_psis_reset_key_flag = 0;
        mock_psis_recovery_key_flag = 0;
        mock_psis_open_key_flag = 0;
        mock_psis_open_key_2_flag = 0;

    }    

    {
        std::cout << "****************test body init_1  2****************" << std::endl;
        mock_psis_open_key_flag = 1;
        variantServer.Init();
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
        variantServer.Init();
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
        variantServer.Init();
        mock_psis_reset_key_flag = 0;
        mock_psis_recovery_key_flag = 0;
        mock_psis_open_key_flag = 0;
        mock_psis_open_key_2_flag = 0;
    }
}



TEST_F(ComVariantServer_UT, initUpdateInfo){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);

    
    variantServer.m_bootchainType = rb::bosch::variant::hu::bootchainType::BOOTCHAIN_TYPEA;
    variantServer.initUpdateInfo();

    variantServer.m_bootchainType = rb::bosch::variant::hu::bootchainType::BOOTCHAIN_TYPEB;
    variantServer.initUpdateInfo();

    std::cout << "****************test body initUpdateInfo  1****************" << std::endl;
    mock_psis_open_key_flag = 1;
    variantServer.initUpdateInfo();
    mock_psis_reset_key_flag = 0;
    mock_psis_recovery_key_flag = 0;
    mock_psis_open_key_flag = 0;
    mock_psis_open_key_2_flag = 0;

    std::cout << "****************test body initUpdateInfo  2****************" << std::endl;
    mock_psis_open_key_flag = 1;
    mock_psis_recovery_key_flag = 1;
    variantServer.initUpdateInfo();
    mock_psis_reset_key_flag = 0;
    mock_psis_recovery_key_flag = 0;
    mock_psis_open_key_flag = 0;
    mock_psis_open_key_2_flag = 0;

    std::cout << "****************test body initUpdateInfo  3****************" << std::endl;
    mock_psis_open_key_flag = 1;
    mock_psis_recovery_key_flag = 1;
    mock_psis_reset_key_flag = 1;
    variantServer.initUpdateInfo();
    mock_psis_reset_key_flag = 0;
    mock_psis_recovery_key_flag = 0;
    mock_psis_open_key_flag = 0;
    mock_psis_open_key_2_flag = 0;




}

TEST_F(ComVariantServer_UT, setStringToKV){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);
    variantServer.setStringToKV("test","test","test");


}

TEST_F(ComVariantServer_UT, getStringFromKV){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);
    std::string value;
    variantServer.getStringFromKV("", "", value);

    variantServer.m_kvsHandle = ara::per::SharedHandle<ara::per::KeyValueStorage>(new ara::per::KeyValueStorage());
    variantServer.getStringFromKV("vehicleInfo", "", value);
    variantServer.SetSparePartNumber("hello");
    variantServer.SetEcuSerialNumber("hello");
    variantServer.SetVinDataIdentifier("hello");
    variantServer.SetProductPartNumber("hello");
    variantServer.SetProductSerialNumber("hello");

    variantServer.getStringFromKV("vehicleInfo", "", value);
    variantServer.setStringToKV("vehicleInfo", "", value);
    variantServer.SetSparePartNumber("hello");
    variantServer.SetEcuSerialNumber("hello");
    variantServer.SetVinDataIdentifier("hello");
    variantServer.SetProductPartNumber("hello");
    variantServer.SetProductSerialNumber("hello");


    std::cout << "********************getStringFromKV test 1********************" <<std::endl;
    mock_psis_key_exist_flag = 1;
    variantServer.getStringFromKV("vehicleInfo", "", value);
    mock_psis_key_exist_flag = 0;


    std::cout << "********************getStringFromKV test 2********************" <<std::endl;
    mock_getValueResult_flag = 1;
    variantServer.getStringFromKV("vehicleInfo", "", value);
    mock_getValueResult_flag = 0;

    std::cout << "********************getStringFromKV test 3********************" <<std::endl;
    mock_psis_SetValue_flag = 1;
    variantServer.setStringToKV("vehicleInfo","",value);
    mock_psis_SetValue_flag = 0;

    std::cout << "**************mock test SoftwarePartNumber 1 **************";
    variantServer.SetSoftwarePartNumber("123345");

}

TEST_F(ComVariantServer_UT, publishBuildInfo){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);
    // variantServer.publishBuildInfo();

    // getMappedHwVersion
    variantServer.m_socBoardid = 0x22480;
    variantServer.m_mcuBoardid_slave = 0x22480;
    variantServer.getMappedHwVersion();

    variantServer.m_socBoardid = 0x22500;
    variantServer.m_mcuBoardid_slave = 0x22500;
    variantServer.getMappedHwVersion();
}

TEST_F(ComVariantServer_UT, init_2){
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);

    // mock_psis_open_key_flag = 2;
    printf(":%s:%d\n", __func__, __LINE__);
    variantServer.Init();
    // mock_psis_open_key_flag = 0;

    // mock_psis_open_key_flag = 2;
    printf(":%s:%d\n", __func__, __LINE__);
    // mock_psis_recovery_key_flag = 0;
    variantServer.Init();
    // mock_psis_open_key_flag = 0;

    // mock_psis_open_key_flag = 2;
    printf(":%s:%d\n", __func__, __LINE__);
    variantServer.initUpdateInfo();
    // mock_psis_open_key_flag = 0;

    // mock_psis_open_key_flag = 1;
    // mock_psis_recovery_key_flag = 1;
    printf(":%s:%d\n", __func__, __LINE__);
    // mock_psis_reset_key_flag = 1;
    variantServer.initUpdateInfo();
    // mock_psis_reset_key_flag = 0;
    // mock_psis_recovery_key_flag = 0;
    // mock_psis_open_key_flag = 0;

    // mock_psis_open_key_flag = 1;
    // mock_psis_recovery_key_flag = 1;
    printf(":%s:%d\n", __func__, __LINE__);
    // mock_psis_reset_key_flag = 0;
    variantServer.initUpdateInfo();
    // mock_psis_reset_key_flag = 0;
    // mock_psis_recovery_key_flag = 0;
    // mock_psis_open_key_flag = 0;

    variantServer.RecoverData();

    if (system("echo \"helloworld\" >> /tmp/gtest_mock_ComVariantServer_UT.txt") < 0)
    {
    }
    variantServer.m_sn_backupFile = "/tmp/gtest_mock_ComVariantServer_UT.txt";
    variantServer.SetEcuSerialNumber("");

    variantServer.m_vin_backupFile = "/tmp/gtest_mock_ComVariantServer_UT.txt";
    variantServer.SetVinDataIdentifier("");
    variantServer.RecoverData();
    if (system("rm -rf /tmp/gtest_mock_ComVariantServer_UT.txt") < 0)
    {
    }

    if (system("echo \"helloworld\" >> /tmp/gtest_mock_ComVariantServer_UT.txt") < 0)
    {
    }
    variantServer.RecoverData();
    if (system("rm -rf /tmp/gtest_mock_ComVariantServer_UT.txt") < 0)
    {
    }

    variantServer.GetHardwareNumber();
    // mock_psis_flag = 0;
    variantServer.SetHardwareNumber("");
    variantServer.m_bootchainType = rb::bosch::variant::hu::bootchainType::BOOTCHAIN_TYPEA;
    variantServer.SetHardwareNumber("");
    variantServer.m_bootchainType = rb::bosch::variant::hu::bootchainType::BOOTCHAIN_TYPEB;
    variantServer.SetHardwareNumber("");
    mock_psis_SetValue_flag = 1;
    variantServer.SetHardwareNumber("");
    mock_psis_SetValue_flag = 0;
    
}


TEST_F(ComVariantServer_UT, SoftwarePartNumber)
{
    ara::com::InstanceIdentifier instanceId_variant("17");
    rb::vrte::ComVariantServer variantServer(instanceId_variant);

    variantServer.GetSoftwarePartNumber();
    variantServer.SetSoftwarePartNumber("123345");




}

