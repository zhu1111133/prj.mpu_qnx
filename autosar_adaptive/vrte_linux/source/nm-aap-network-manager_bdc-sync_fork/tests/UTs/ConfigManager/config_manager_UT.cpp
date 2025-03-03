#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <config_reader.h>
#define private public
#include <config_manager.h>
#undef private

using namespace ::testing;
using ::testing::_;
using namespace nm;

class CConfigManager_UT : public CConfigManager
{
public:
    CConfigManager_UT() : CConfigManager(){}
    ~CConfigManager_UT(){}
};

class ConfigManagerTest : public testing::Test
{
public:
    explicit ConfigManagerTest() : m_configManager()
    {
    }
    virtual void SetUp()
    {
        std::cout << "Starting test..." << std::endl;
    }
    virtual void TearDown()
    {
        std::cout << "\nEnding test..." << std::endl;
    }

    CConfigManager_UT m_configManager;
};

TEST_F(ConfigManagerTest, loadConfigFile_ok)
{
    EXPECT_CALL(configReader, loadConfig(static_cast<const ara::core::String&>("ok"),_,_,_,_,_)).WillOnce(Return(EErrorCode::ok));
    EXPECT_TRUE(m_configManager.loadConfigFile(ara::core::String("ok")));
}
TEST_F(ConfigManagerTest, loadConfigFile_notok)
{
    EXPECT_CALL(configReader, loadConfig(static_cast<const ara::core::String&>("notok"),_,_,_,_,_)).WillOnce(Return(EErrorCode::invalidFormat));
    EXPECT_FALSE(m_configManager.loadConfigFile(ara::core::String("notok")));
}
TEST_F(ConfigManagerTest, getMachineDesiginConfig)
{
    m_configManager.m_machineDesignObject.dummy = 1;
    CMachineDesignConfig dst = m_configManager.getMachineDesiginConfig();
    EXPECT_EQ(dst.dummy, 1);
}
TEST_F(ConfigManagerTest, getNmInstantiation)
{
    CNmInstantiationConfig obj2 = {2};
    m_configManager.m_nmInstantiationObject.emplace_back(obj2);
    ara::core::Vector<CNmInstantiationConfig> dst = m_configManager.getNmInstantiation();
    EXPECT_EQ(dst.size(), 1);
    EXPECT_EQ(dst.at(0).dummy, 2);
}
TEST_F(ConfigManagerTest, getUdpNmCluster)
{
    CUdpNmClusterConfig obj3 = {3};
    m_configManager.m_udpNmClusterObject.emplace_back(obj3);
    ara::core::Vector<CUdpNmClusterConfig> dst = m_configManager.getUdpNmCluster();
    EXPECT_EQ(dst.size(), 1);
    EXPECT_EQ(dst.at(0).dummy, 3);
}
TEST_F(ConfigManagerTest, getSystemConfig)
{
    m_configManager.m_systemObject.dummy = 4;
    CSystemConfig dst = m_configManager.getSystemConfig();
    EXPECT_EQ(dst.dummy, 4);
}
TEST_F(ConfigManagerTest, getPncMapping)
{
    CPncMappingConfig obj5 = {5};
    m_configManager.m_pncMappingObject.emplace_back(obj5);
    ara::core::Vector<CPncMappingConfig> dst = m_configManager.getPncMapping();
    EXPECT_EQ(dst.size(), 1);
    EXPECT_EQ(dst.at(0).dummy, 5);
}

void cleanup()
{
    configReader.~CConfigReader();
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    cleanup();
    return ret;
}
