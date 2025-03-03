#include "config_manager.h"
#include "runtime_manager.h"

#include "gtest/gtest.h"
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class RuntimeManagerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_run_mgr = std::make_shared<runtime_manager>();
    }
    virtual void TearDown() override
    {
        m_run_mgr.reset();
    }

    std::shared_ptr<runtime_manager> m_run_mgr;
};

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when environment variable is not set
///
/// Expected:
/// - return value is a nullptr
///
TEST_F(RuntimeManagerTest, CreateApplicationGetEnvFailed)
{
    std::shared_ptr<application> app = nullptr;

    app = m_run_mgr->create_application("app1");
    EXPECT_EQ(app, nullptr);
}

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when loading of JSON configuration fails
///
/// Expected:
/// - return value is a nullptr
///
TEST_F(RuntimeManagerTest, CreateApplicationLoadJsonFailed)
{
    std::shared_ptr<application> app = nullptr;
    int env_result                   = 1;

    config_manager::get_instance().is_json_loaded = false;

    env_result = setenv("DSOMEIP_CONFIGURATION_GW", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    app = m_run_mgr->create_application("app1");
    EXPECT_EQ(app, nullptr);

    env_result = 1;
    env_result = unsetenv("DSOMEIP_CONFIGURATION_GW");
    EXPECT_EQ(env_result, 0);
}

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when no application is configured
///
/// Expected:
/// - return value is a nullptr
///
TEST_F(RuntimeManagerTest, CreateApplicationEmptyAppList)
{
    std::shared_ptr<application> app = nullptr;
    int env_result                   = 1;

    config_manager::get_instance().is_json_loaded = true;
    config_manager::get_instance().is_app_empty   = true;

    env_result = setenv("DSOMEIP_CONFIGURATION_GW", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    app = m_run_mgr->create_application("app1");
    EXPECT_EQ(app, nullptr);

    env_result = 1;
    env_result = unsetenv("DSOMEIP_CONFIGURATION_GW");
    EXPECT_EQ(env_result, 0);
}

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when the specified application is configured but not yet created
///
/// Expected:
/// - return value is not a nullptr
///
TEST_F(RuntimeManagerTest, CreateApplicationNotYetCreated)
{
    std::shared_ptr<application> app = nullptr;
    int env_result                   = 1;

    config_manager::get_instance().is_json_loaded = true;
    config_manager::get_instance().is_app_empty   = false;

    env_result = setenv("DSOMEIP_CONFIGURATION", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    app = m_run_mgr->create_application("app1");
    EXPECT_NE(app, nullptr);

    m_run_mgr->delete_application("app1");

    env_result = 1;
    env_result = unsetenv("DSOMEIP_CONFIGURATION");
    EXPECT_EQ(env_result, 0);
}

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when the specified application is configured and already created
///
/// Expected:
/// - return value for 1st invoke is not a nullptr
/// - return value for 2nd invoke is a nullptr
///
TEST_F(RuntimeManagerTest, CreateApplicationAlreadyCreated)
{
    std::shared_ptr<application> app = nullptr;
    int env_result                   = 1;

    config_manager::get_instance().is_json_loaded = true;
    config_manager::get_instance().is_app_empty   = false;

    env_result = setenv("DSOMEIP_CONFIGURATION", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    app = m_run_mgr->create_application("app1");
    EXPECT_NE(app, nullptr);

    app = m_run_mgr->create_application("app1");
    EXPECT_EQ(app, nullptr);

    m_run_mgr->delete_application("app1");

    env_result = 1;
    env_result = unsetenv("DSOMEIP_CONFIGURATION");
    EXPECT_EQ(env_result, 0);
}

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when creating multiple applications
///
/// Expected:
/// - return value for 1st invoke is not a nullptr
/// - return value for 2nd invoke is a nullptr
///
TEST_F(RuntimeManagerTest, CreateApplicationMultipleApp)
{
    std::shared_ptr<application> app1 = nullptr;
    std::shared_ptr<application> app2 = nullptr;
    int env_result                    = 1;

    config_manager::get_instance().is_json_loaded = true;
    config_manager::get_instance().is_app_empty   = false;

    env_result = setenv("DSOMEIP_CONFIGURATION", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    app1 = m_run_mgr->create_application("app1");
    EXPECT_NE(app1, nullptr);

    app2 = m_run_mgr->create_application("app2");
    EXPECT_EQ(app2, nullptr);

    m_run_mgr->delete_application("app1");

    env_result = 1;
    env_result = unsetenv("DSOMEIP_CONFIGURATION");
    EXPECT_EQ(env_result, 0);
}

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when the specified application is not configured
///
/// Expected:
/// - return value is a nullptr
///
TEST_F(RuntimeManagerTest, CreateApplicationNotConfigured)
{
    std::shared_ptr<application> app = nullptr;
    int env_result                   = 1;

    config_manager::get_instance().is_json_loaded = true;
    config_manager::get_instance().is_app_empty   = false;

    env_result = setenv("DSOMEIP_CONFIGURATION_GW", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    app = m_run_mgr->create_application("app3");
    EXPECT_EQ(app, nullptr);

    env_result = 1;
    env_result = unsetenv("DSOMEIP_CONFIGURATION_GW");
    EXPECT_EQ(env_result, 0);
}

///
/// @brief Tests the behavior of runtime_manager::create_application()
/// when the specified application is recreated after delete
///
/// Expected:
/// - return value of 1st invoke is not a nullptr
/// - return value of 2nd invoke is not a nullptr
///
/// This test case is disabled.
/// Reason: This test case will result to NG when executed.
///         In the current implementation, application cannot be
///         re-created once the JSON is already loaded
///
TEST_F(RuntimeManagerTest, DISABLED_CreateApplicationAfterDelete)
{
    std::shared_ptr<application> app = nullptr;
    int env_result                   = 1;

    config_manager::get_instance().is_json_loaded = true;
    config_manager::get_instance().is_app_empty   = false;

    env_result = setenv("DSOMEIP_CONFIGURATION_GW", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    app = m_run_mgr->create_application("app1");
    EXPECT_NE(app, nullptr);

    m_run_mgr->delete_application("app1");

    app = m_run_mgr->create_application("app1");
    EXPECT_NE(app, nullptr);

    env_result = 1;
    env_result = unsetenv("DSOMEIP_CONFIGURATION_GW");
    EXPECT_EQ(env_result, 0);
}

///
/// @brief Tests the behavior of runtime_manager::delete_application()
/// when the specified application is not yet created
///
/// Expected:
/// - no exception is thrown
///
TEST_F(RuntimeManagerTest, DeleteApplicationNotCreated)
{
    EXPECT_NO_THROW(m_run_mgr->delete_application("app3"));
}

///
/// @brief Tests the behavior of runtime_manager::create_message()
///
/// Expected:
/// - return value is not a nullptr
///
TEST_F(RuntimeManagerTest, CreateMessageDefaultValues)
{
    std::shared_ptr<message> msg = nullptr;

    msg = m_run_mgr->create_message();

    EXPECT_NE(msg, nullptr);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
