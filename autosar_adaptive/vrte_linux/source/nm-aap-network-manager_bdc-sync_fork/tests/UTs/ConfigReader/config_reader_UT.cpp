#include <gtest/gtest.h>

#include <fstream>

#include <config_reader.h>
#include "json/json_input_interface.h"
#include "json/json_parser_interface.h"
#include "json/json_input_istream.h"
#include <NmConfigDefaultValueProvider.h>
#include <NmConfigValidator.h>
#include <NmJsonStorerImp.h>

using namespace ::testing;
using namespace nm;

bosch::vrte::json::JsonParserImp bosch::vrte::json::s_jsonparserImp;

class CConfigReader_UT : public CConfigReader
{
public:
    CConfigReader_UT() : CConfigReader()
    {
    }
};

class CConfigReaderTest : public testing::Test
{
public:
    explicit CConfigReaderTest() : m_configReader()
    {
        m_filePath = "";
        m_machineDesign.dummy = 1;
        CNmInstantiationConfig dummy2 = {1};
        m_nmInstantiation.emplace_back(dummy2);
        CUdpNmClusterConfig dummy3 = {1};
        m_udpNmCluster.emplace_back(dummy3);
        m_system.dummy = 1;
        CPncMappingConfig dummy4 = {1};
        m_pncMapping.emplace_back(dummy4);
    }
    virtual void SetUp()
    {
        std::cout << "Starting test..." << std::endl;
    }
    virtual void TearDown()
    {
        std::cout << "\nEnding test..." << std::endl;
    }

    CConfigReader_UT m_configReader;
    ara::core::String m_filePath;
    CMachineDesignConfig m_machineDesign;
    ara::core::Vector<CNmInstantiationConfig> m_nmInstantiation;
    ara::core::Vector<CUdpNmClusterConfig> m_udpNmCluster;
    CSystemConfig m_system;
    ara::core::Vector<CPncMappingConfig> m_pncMapping;
};

TEST_F(CConfigReaderTest, loadConfig_create_parser_ok)
{
    m_filePath = "ok." CFG_JSON_EXTENSION;

    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::ok);
}

TEST_F(CConfigReaderTest, loadConfig_wrong_file_extension)
{
    m_filePath = "nnn.nnn";

    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotOpen);
}

TEST_F(CConfigReaderTest, loadConfig_no_file_extension)
{
    m_filePath = "jsonfile";

    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotOpen);
}

TEST_F(CConfigReaderTest, loadConfig_file_no_exist)
{
    m_filePath = "nnn." CFG_JSON_EXTENSION;

    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotOpen);
}

TEST_F(CConfigReaderTest, loadConfig_create_parser_null)
{
    m_filePath = "ok." CFG_JSON_EXTENSION;

    m_system.dummy = 2;
    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotStartParsing);
}

TEST_F(CConfigReaderTest, loadConfig_parse_error)
{
    m_filePath = "parse_error." CFG_JSON_EXTENSION;

    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::invalidFormat);
}

TEST_F(CConfigReaderTest, loadConfig_complementUnspecifiedConfigs_error)
{
    m_filePath = "ok." CFG_JSON_EXTENSION;

    m_system.dummy = 3;
    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::invalidFormat);
}

TEST_F(CConfigReaderTest, loadConfig_checkValidation_error)
{
    m_filePath = "ok." CFG_JSON_EXTENSION;

    m_system.dummy = 4;
    EErrorCode result = m_configReader.loadConfig((const ara::core::String)m_filePath,
                                        m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::invalidFormat);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
