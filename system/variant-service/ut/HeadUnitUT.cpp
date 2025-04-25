#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include "HeadUnit.h"
#include "ara/per/file_storage.h"
#include "stub.h"
#include <fstream>
#include <cstdio>
#include <common_if.h>


int nvdt_mock = 1;
extern int mock_mcu_flag;

using namespace rb::bosch::variant::hu;

class HeadUnit_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
     
    }
    void TearDown()
    {
        
    }

};

bool parseHwVersion_stub(){
    std::cout << "stb test" <<std::endl;
    return false;
    }
bool parseBuildInfo_stub_false(){
    std::cout << "stb test" <<std::endl;
    return false;}

bool parseBuildInfo_stub_true(){
    std::cout << "stb test" <<std::endl;
    return true;}

TEST_F(HeadUnit_UT, Init_wqe){
    HeadUnit m_HeadUnit;
    Stub stub;
    stub.set(ADDR(HeadUnit,parseBuildInfo),parseBuildInfo_stub_true);
    m_HeadUnit.Init();
    stub.set(ADDR(HeadUnit,parseHwVersion),parseHwVersion_stub);
    m_HeadUnit.Init();
    stub.set(ADDR(HeadUnit,parseBuildInfo),parseBuildInfo_stub_false);
    m_HeadUnit.Init();
}


TEST_F(HeadUnit_UT, getSocVersionFound){
    HeadUnit m_HeadUnit;
    m_HeadUnit.mBuildInfo["VARIANT_BUILD_ID"] = "1.0.1";
    std::string socVersion = m_HeadUnit.getSocVersion();
    EXPECT_EQ("1.0.1", socVersion);
}

TEST_F(HeadUnit_UT, getSocVersionNotFound){
    HeadUnit m_HeadUnit;
    m_HeadUnit.mBuildInfo.erase("VARIANT_BUILD_ID");
    std::string socVersion = m_HeadUnit.getSocVersion();
    EXPECT_EQ("0.0", socVersion);
}

TEST_F(HeadUnit_UT, parseHDMapVersion){
    std::string path = "GS_HDMAP_INFO.json";
    std::ofstream ofs(path);
    if (ofs)
    {
        ofs << "\"DataVersion\":\"0.0\"" << std::endl;
        ofs.flush();
        ofs.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseHDMapVersion(path);
        m_HeadUnit.getHDMapVersion();
        std::remove(path.c_str());
    }
    std::ofstream ofs2(path);
    if (ofs2)
    {
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseHDMapVersion(path);
        std::remove(path.c_str());
    }

    std::ofstream ofs3(path);
    if (ofs3)
    {
        ofs3 << "\"DataV\":\"0.0\"" << std::endl;
        ofs3.flush();
        ofs3.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseHDMapVersion(path);
        m_HeadUnit.getHDMapVersion();
        std::remove(path.c_str());
    }
}

TEST_F(HeadUnit_UT, parseCacheFirmwareBuildVersion){
    std::string path = "buildinfo.txt";
    std::ofstream ofs(path);
    if (ofs)
    {
        ofs << "SOC_P_VARIANT=123" << std::endl;
        ofs.flush();
        ofs.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseCacheFirmwareBuildVersion(path);
        std::remove(path.c_str());
    }
    std::ofstream ofs2(path);
    if (ofs2)
    {
        ofs2 << "VARIANT123=123" << std::endl;
        ofs2.flush();
        ofs2.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseCacheFirmwareBuildVersion(path);
        std::remove(path.c_str());
    }

    std::ofstream ofs3(path);
    if (ofs3)
    {
        ofs3 << "VARIANT123\":\"123\"" << std::endl;
        ofs3.flush();
        ofs3.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseCacheFirmwareBuildVersion(path);
        std::remove(path.c_str());
    }
    std::ofstream ofs4(path);
    if (ofs4)
    {
        ofs4 << "INTERNAL_BUILD_ID=123" << std::endl;
        ofs4.flush();
        ofs4.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseCacheFirmwareBuildVersion(path);
        std::remove(path.c_str());
    }

    std::ofstream ofs5(path);
    if (ofs5)
    {
        ofs5 << "VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER=00.00.00" << std::endl;
        ofs5.flush();
        ofs5.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseCacheFirmwareBuildVersion(path);
        std::remove(path.c_str());
    }

}

TEST_F(HeadUnit_UT, parseBuildInfo){
    HeadUnit m_HeadUnit;
    

    std::ofstream ofs("/tmp/buildinfo.txt");
    ofs << "INTERNAL_BUILD_ID=123" << std::endl;
    ofs << "INTERNA" << std::endl;
    m_HeadUnit.parseBuildInfo();
    std::remove("/tmp/buildinfo.txt");
    


    m_HeadUnit.mBuildInfo["MAIN_VERSION"] = "hello";
    m_HeadUnit.getSocVersion();

    m_HeadUnit.mBuildInfo["DATE_TIME_LONG"] = "hello";
    // m_HeadUnit.getBuildDate();

    m_HeadUnit.mBuildInfo["VARIANT_BUILD_ID"] = "hello";
    m_HeadUnit.getSocVersion();

    m_HeadUnit.getFromBuildInfo("VARIANT_BUILD_ID");

    m_HeadUnit.getFromBuildInfo("VARIANT_BUILD_ID_DUMMY");


    mock_mcu_flag = 1;
    m_HeadUnit.getBootChainType();
    mock_mcu_flag = 2;
    m_HeadUnit.getBootChainType();

    nvdt_mock = 10;
    m_HeadUnit.getSocBoardId();
    nvdt_mock = 1;


    std::cout << "*****************getSocBoardId**************" << std::endl;
    std::ofstream ofs1("/tmp/adc_boardid");
    ofs1 << "16" << std::endl;
    m_HeadUnit.getSocBoardId();
    std::remove("/tmp/adc_boardid");

    std::ofstream ofs2("/tmp/adc_boardid");
    ofs2 << "()" << std::endl;
    m_HeadUnit.getSocBoardId();
    std::remove("/tmp/adc_boardid");

}


TEST_F(HeadUnit_UT, getBootChainType){
    HeadUnit m_HeadUnit;
    m_HeadUnit.getBootChainType();
}

TEST_F(HeadUnit_UT, getSystemSupplierIdentifier){
    HeadUnit m_HeadUnit;
    m_HeadUnit.mBuildInfo["SYSTEM_SUPPLIER_IDENTIFIER"] = "hello";
    std::string  systemSupplierIdentifier = m_HeadUnit.getSystemSupplierIdentifier();
    EXPECT_EQ("hello", systemSupplierIdentifier);
}

TEST_F(HeadUnit_UT, getManufactureEcuSoftwareVer){
    HeadUnit m_HeadUnit;
    // m_HeadUnit.mBuildInfo["VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER"] = "hello";
    m_HeadUnit.mVehicleManufactureEcuSoftwareVer = "hello";
    std::string  manufactureEcuSoftwareVer = m_HeadUnit.getManufactureEcuSoftwareVer();
    EXPECT_EQ("hello", manufactureEcuSoftwareVer);
}


TEST_F(HeadUnit_UT, getLogisticSoftwarePartNum){
    HeadUnit m_HeadUnit;
    m_HeadUnit.mBuildInfo["VEHICLE_LOGISTIC_SOFTWARE_PART_NUM"] = "hello";
    std::string  logisticSoftwarePartNum = m_HeadUnit.getLogisticSoftwarePartNum();
    EXPECT_EQ("hello", logisticSoftwarePartNum);
}


TEST_F(HeadUnit_UT, parseBuildInfoFileExist){
    // File exist
    std::string path = "buildinfo.txt";
    std::ofstream ofs(path);
    if(ofs)
    {
        ofs << "PROJECT=WAVE3" << std::endl;
        ofs.flush();
        ofs.close();
        HeadUnit m_HeadUnit;
        m_HeadUnit.parseBuildInfo();
        std::remove(path.c_str());
    }
}



#include "common_if.h"
TEST_F(HeadUnit_UT, MCU_CommonIf_GetActive_BootChain_TEST){
    // File exist
    U8 res;

    mock_mcu_flag = 1;
    MCU_CommonIf_GetActive_BootChain(CommonIf_Tegra_Device_ID::TEGRA_X1, &res);
    MCU_CommonIf_GetActive_BootChain(TEGRA_X2, (uint8_t *)&res);

    mock_mcu_flag = 2;
    MCU_CommonIf_GetActive_BootChain(TEGRA_X1, (uint8_t *)&res);
    MCU_CommonIf_GetActive_BootChain(TEGRA_X2, (uint8_t *)&res);

    mock_mcu_flag = 0;

}
