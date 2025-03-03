#include <gtest/gtest.h>

#include <fstream>

#include <config_reader.h>
#include <NmFlatConfigReader.h>

using namespace ::testing;
using namespace nm;

flatcfg::testing::Stub_Flatcfg* flatcfg::FlatCfg::m_Flatcfg = nullptr;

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
    CMachineDesignConfig m_machineDesign;
    ara::core::Vector<CNmInstantiationConfig> m_nmInstantiation;
    ara::core::Vector<CUdpNmClusterConfig> m_udpNmCluster;
    CSystemConfig m_system;
    ara::core::Vector<CPncMappingConfig> m_pncMapping;
};

TEST_F(CConfigReaderTest, loadConfig_listMachine_null)
{
    flatcfg::testing::Stub_Flatcfg stubFlatCfg;
    ::flatcfg::FlatCfg::m_Flatcfg = &stubFlatCfg;

    EXPECT_CALL(stubFlatCfg, getSwClusterList).WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(flatcfg::FlatCfgErrorCode::kUnknown)));

    EErrorCode result = m_configReader.loadConfig(m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotOpen);
}

TEST_F(CConfigReaderTest, loadConfig_listMachine_empty)
{
    flatcfg::testing::Stub_Flatcfg stubFlatCfg;
    ::flatcfg::FlatCfg::m_Flatcfg = &stubFlatCfg;

    EXPECT_CALL(stubFlatCfg, getSwClusterList).WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue({})));

    EErrorCode result = m_configReader.loadConfig(m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotStartParsing);
}

TEST_F(CConfigReaderTest, loadConfig_loadResult_null)
{
    flatcfg::testing::Stub_Flatcfg stubFlatCfg;
    ::flatcfg::FlatCfg::m_Flatcfg = &stubFlatCfg;

    ara::core::Vector<ara::core::String> machineList{"Machine1"};
    EXPECT_CALL(stubFlatCfg, getSwClusterList).WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(machineList)));
    EXPECT_CALL(stubFlatCfg, load).WillOnce(Return(ara::core::Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kUnknown)));

    EErrorCode result = m_configReader.loadConfig(m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotStartParsing);
}

TEST_F(CConfigReaderTest, load_return_null)
{
    flatcfg::testing::Stub_Flatcfg stubFlatCfg;
    ::flatcfg::FlatCfg::m_Flatcfg = &stubFlatCfg;

    ara::core::Vector<ara::core::String> machineList{"Machine1"};
    EXPECT_CALL(stubFlatCfg, getSwClusterList).WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(machineList)));
    EXPECT_CALL(stubFlatCfg, load).WillOnce(Return(ara::core::Result<std::shared_ptr<void>>::FromValue(nullptr)));

    EErrorCode result = m_configReader.loadConfig(m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::cannotStartParsing);
}

TEST_F(CConfigReaderTest, load_loaded_data_invalid)
{
    flatcfg::testing::Stub_Flatcfg stubFlatCfg;
    ::flatcfg::FlatCfg::m_Flatcfg = &stubFlatCfg;

    ara::core::Vector<ara::core::String> machineList{"Machine1"};
    EXPECT_CALL(stubFlatCfg, getSwClusterList).WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(machineList)));

    std::shared_ptr<NMFlatBuffer::NMEcuCfg> NM = std::make_shared<NMFlatBuffer::NMEcuCfg>();
    std::shared_ptr<void> voidp_NM(NM);
    EXPECT_CALL(stubFlatCfg, load).WillOnce(Return(ara::core::Result<std::shared_ptr<void>>::FromValue(voidp_NM)));

    // for CNmFlatConfigReader::collectNmConfig() return false
    m_system.dummy = 0;

    EErrorCode result = m_configReader.loadConfig(m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::invalidFormat);
}

TEST_F(CConfigReaderTest, loadConfig_ok)
{
    flatcfg::testing::Stub_Flatcfg stubFlatCfg;
    ::flatcfg::FlatCfg::m_Flatcfg = &stubFlatCfg;

    ara::core::Vector<ara::core::String> machineList{"Machine1"};
    EXPECT_CALL(stubFlatCfg, getSwClusterList).WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(machineList)));

    std::shared_ptr<NMFlatBuffer::NMEcuCfg> NM = std::make_shared<NMFlatBuffer::NMEcuCfg>();
    std::shared_ptr<void> voidp_NM(NM);
    EXPECT_CALL(stubFlatCfg, load).WillOnce(Return(ara::core::Result<std::shared_ptr<void>>::FromValue(voidp_NM)));

    // for CNmFlatConfigReader::collectNmConfig() return true
    m_system.dummy = 1;

    EErrorCode result = m_configReader.loadConfig(m_machineDesign, m_nmInstantiation, m_udpNmCluster, m_system, m_pncMapping);
    EXPECT_EQ(result, EErrorCode::ok);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
