//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/sd/ListenerThread.hpp"
#include "mockins/pipc/utils/extern/ErrorHandler.hpp"

// Unit under Test
#define private public
#define protected public
#include "SdThreadPool.hpp"
#undef protected
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace sd;
using namespace ::testing;

namespace test
{
namespace sd_ut
{
// clang-format off
/// @defgroup SdThreadPool_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SdThreadPool_UT
///     :id: TS_UT_SdThreadPool
///     :status: accepted
///     :tests: SC_PIPC_SD
///     :tags: test_interface, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check SdThreadPool's public class functions.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is applicable, please see extended rationale below.
///         - **requirement based testing** is not applicable, requirements are not present.
///         - **interface testing** applicable, the public functions of SdThreadPool class are tested.
///
///     **Extended test techniques rationale**
///
///         - void pipc::sd::SdThreadPool::startThreads()
///             - equivalence classes testing: applicable, tested in different scenarios
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///         - void pipc::sd::SdThreadPool::stopThreads()
///             - equivalence classes testing: not applicable, it contains one iteration with no error cases
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///         - bool pipc::sd::SdThreadPool::assignThreadToExecute(sd::ListenerThread::Command command)
///             - equivalence classes testing: applicable, tested in different scenarios
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
/// 
///         - void pipc::sd::SdThreadPool::setPoolSize()
///             - boundary testing: is applicable, values near the maximum capacity of the threadpool are tested
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///     .. doxygengroup:: SdThreadPool_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class SdThreadPool_UT : public ::testing::Test
{
public:
    SdThreadPool_UT()
    {
        utils::mock::CallExitInCriticalError = true;
        utils::mock::ErrorHandler            = &errorHandler;
        // Threads are stopped during SdThreadPool destructor
        for (size_t i = 0; i < 5; i++)
        {
            EXPECT_CALL(sdThreadPool.threads_[i], stop()).Times(1);
        }
    }

    ~SdThreadPool_UT()
    {
        utils::mock::ErrorHandler = nullptr;
    }

    /** @brief Unit under test. */
    SdThreadPool<5> sdThreadPool;
    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
};

/** @test Test class containing a command provided to the listener thread. */
struct TestListener
{
    static void MemberFncWrapperWithoutArgs(TestListener&)
    {
    }
};

// clang-format off
/// @addtogroup SdThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic operations of the SdThreadPool.**
///
/// **Test Steps**
///     #. State that all the threads from the pool will be started.
///     #. Call sdThreadPool.startThreads().
///     #. Call sdThreadPool.startThread() when the pool contains already started threads.
///
/// **Expected Result**
///     #. Function to start the threads works as intended.
///     #. When a thread is already started in the pool, a critical error is produced.
///
/// @endverbatim
// clang-format on
TEST_F(SdThreadPool_UT, BasicTests)
{
    // Start threads
    for (size_t i = 0; i < 5; i++)
    {
        EXPECT_CALL(sdThreadPool.threads_[i], isStarted()).WillOnce(Return(false));
        EXPECT_CALL(sdThreadPool.threads_[i], start()).Times(1);
    }
    sdThreadPool.startThreads();

    // Start threads, one thread is already started
    EXPECT_CALL(sdThreadPool.threads_[0U], isStarted()).Times(AnyNumber()).WillRepeatedly(Return(true));
    EXPECT_DEATH(sdThreadPool.startThreads(), "");
}

// clang-format off
/// @addtogroup SdThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check assignThreadToExecute function.**
///
/// **Test Steps**
///     #. Call sdThreadPool.assignThreadToExecute(command) when there is no thread available.
///     #. Expect that the function will return false.
///     #. Call sdThreadPool.assignThreadToExecute(command) when there are threads available.
///     #. Expect that the function will return true.
///
/// **Expected Result**
///     #. assignThreadToExecute function works as intended and returns the correct values.
///
/// @endverbatim
// clang-format on
TEST_F(SdThreadPool_UT, assignThreadToExecute)
{
    TestListener testObject;

    // No thread available
    for (size_t i = 0; i < 5; i++)
    {
        EXPECT_CALL(sdThreadPool.threads_[i], startListening).Times(1).WillOnce(Return(false));
    }
    auto command = mock::Mock_ListenerThread::Command::create<decltype(&TestListener::MemberFncWrapperWithoutArgs), &TestListener::MemberFncWrapperWithoutArgs>(testObject);
    bool result = sdThreadPool.assignThreadToExecute(command);
    EXPECT_FALSE(result);

    // Thread available
    EXPECT_CALL(sdThreadPool.threads_[0], startListening).Times(1).WillOnce(Return(true));
    result = sdThreadPool.assignThreadToExecute(command);
    EXPECT_TRUE(result);
}

// clang-format off
/// @addtogroup SdThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check setPoolSize function.**
///
/// **Test Steps**
///     #. Call setPoolSize function with a value bigger than the maximum capacity of the threadpool.
///     #. Call setPoolSize function with a value smaller than the maximum capacity of the threadpool.
///     #. Call setPoolSize function with a value equal the maximum capacity of the threadpool.
///
/// **Expected Result**
///     #. setPoolSize function works as intended.
///
/// @endverbatim
// clang-format on
TEST_F(SdThreadPool_UT, setPoolSize)
{
    sdThreadPool.setPoolSize(6U);
    EXPECT_EQ(sdThreadPool.size_, 5U);

    sdThreadPool.setPoolSize(4U);
    EXPECT_EQ(sdThreadPool.size_, 4U);

    sdThreadPool.setPoolSize(5U);
    EXPECT_EQ(sdThreadPool.size_, 5U);
}

} // namespace sd_ut
} // namespace test
