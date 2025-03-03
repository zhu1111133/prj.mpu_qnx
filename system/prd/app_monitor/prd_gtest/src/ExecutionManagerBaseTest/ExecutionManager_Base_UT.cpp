#include "gtest/gtest.h"
#include "gmock/gmock.h"
#define private public
#include "em/ExecutionManager.hpp"
#undef private
#include "Test_Config.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "node_parser/PrdCfgUtils.hpp"

extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;
namespace prd
{
namespace testing
{

class ExecutionManagerSubclass : public em::ExecutionManager
{
public:
    ExecutionManagerSubclass(Mock_ITimeoutServer &timeout_server)
        : em::ExecutionManager(g_prd_cfg_utils, &timeout_server)
        , failing_StartEMUserMode(false)
        , failing_ExtendOptString(false)
        , HasSubClassMessage(true)
    {}
    
    bool failing_StartEMUserMode;
    bool failing_ExtendOptString;
    bool HasSubClassMessage = true;
private:
    const char* dummy_helpMessage = "Some nice message \n";
};

class T_ExecutionManager: public ::testing::Test
{
public:
    // ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;
    /* Component under test */
    ExecutionManagerSubclass em_under_test;

    T_ExecutionManager()
        : em_under_test(timeout_server)
    {

    }
    ~T_ExecutionManager() noexcept override
    {
    }
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

};

TEST_F(T_ExecutionManager, failing_TimeoutServer)
{
    bool retval = em_under_test.start();
    ASSERT_NE(retval, true);
    em_under_test.cancel();
    em_under_test.join();
}

TEST_F(T_ExecutionManager, failing_ExtendOptString)
{
    /* Let ExecutionManager::ExtendOptString fail */
    em_under_test.failing_ExtendOptString = true;
    int32_t _argc = 2;
    char arg0[] = "dummy";
    char arg1[] = "-arg1";
    char* _argv[] = {arg0, arg1};
    g_prd_cfg_utils.parse_arguments(_argc, _argv);
    em_under_test.start();
}

TEST_F(T_ExecutionManager, GetSubclassHelpWithoutMessage)
{
    em_under_test.HasSubClassMessage = false;
    int32_t _argc = 3;
    char arg0[] = "dummy";
    char arg1[] = "-xyz";
    char arg2[] = "-abcd";
    char* _argv[] = {arg0, arg1, arg2};
    bool retval = g_prd_cfg_utils.parse_arguments(_argc, _argv);
    ASSERT_NE(retval,true);
    em_under_test.start();
}

TEST_F(T_ExecutionManager, GetQNXSecpol)
{
    uint32_t type_id = 0u;
    em_under_test.get_qnx_secpol("test", type_id);
}

}
}
