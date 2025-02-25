#include <thread>
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "ShutdownHandler.hpp"
#include "function_replacement/Mutex.hpp"

namespace prd
{
namespace testing
{
class ShutdownHandlerTest : public ::testing::Test
{
public:
    ShutdownHandlerTest()
    : shutdown_handler_{}
    {
    }
    ~ShutdownHandlerTest() noexcept override
    {
    }
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

protected:
    sh::ShutdownHandler shutdown_handler_;
};

TEST_F(ShutdownHandlerTest, signalAndWait)
{
    shutdown_handler_.wakeup_shutdown_wait();
    shutdown_handler_.wakeup_launch_completion();
    shutdown_handler_.wait_completion_notify();
}

TEST_F(ShutdownHandlerTest, wakeup_shutdown_waitFailed)
{
    FailLockingIn(1);
    shutdown_handler_.wakeup_shutdown_wait();

    FailLockingIn(1);
    shutdown_handler_.wakeup_launch_completion();
}

}
}
