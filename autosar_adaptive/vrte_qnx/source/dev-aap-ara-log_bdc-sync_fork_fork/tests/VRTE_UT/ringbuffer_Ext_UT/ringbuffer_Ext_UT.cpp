//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
#include "common/ExcludeCoverageAdapter.h"
EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <future>
#include <thread>

#include "LogSemaphoreMock.h"
#include "LogStreamStub.h"
#include "core/pool_allocator.h"
#include "i_log_sink.h"
#include "mocks/i_log_channel_mock.h"
#include "system_calls_mock/system_calls_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/ring_buffer.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;

// Needs to be defined for Resize test case
namespace bosch {
namespace vrte {
namespace log {
struct Node {
    LogMessageData data;
    std::atomic_bool isDequeued;
    std::atomic_bool isLocked;
};
}  // namespace log
}  // namespace vrte
}  // namespace bosch

std::unique_ptr<SysCallsMock> bosch::vrte::log::system_call_mock;

/// @brief RingBufferExt class Unit-Tests
///
/// @page RingBufferExtUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RingBuffer_Ext_UT
///    :id: TS_UT_RingBuffer_Ext
///    :status: accepted
///    :tests: SC_LOG_MSG_HANDLER
///    :satisfied_by: UT_TESTFILE_RINGBUFFER_EXT
///    :tags: test_interface, no_test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::RingBuffer` class and its members are validated for the logical correctness of their implementation.
///    - Create instance of RingBuffer and check for the validity of EnqueueLogMessage & Dequeue log messages.
///    - The generated console logs are then captured and validated for correctness according to the expected log message string
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
///    3. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class RingBuffer_Ext_UT : public ::testing::Test {
   public:
    DltLogLevelType logLevel = static_cast<DltLogLevelType>(LogLevel::kWarn);
    char buf[kLogBufMaxMsgSize] = "Test message";
    std::chrono::steady_clock::time_point steadyTime;
    std::chrono::system_clock::time_point systemTime;
    LogSemaphoreMockWrapper sem;

   protected:
    void SetUp() override {
        system_call_mock = std::make_unique<SysCallsMock>();
    }

    void TearDown() override {
        system_call_mock.reset();
    }
};

namespace ringbuffer_ext_ut {

TEST_F(RingBuffer_Ext_UT, EnqueueData_FailCompareExchangeStrong_Success) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    EXPECT_CALL(*system_call_mock, OsCompare_exchange_strong(_, _, _, _)).WillOnce(Return(false)).WillRepeatedly(Return(true));

    LogChannelMock lgr;
    rb.EnqueueData(&lgr, logLevel, buf, 20, 1);
    SUCCEED();
}

TEST_F(RingBuffer_Ext_UT, DequeueLogMessage_FailCompareExchangeStrong_Success) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_CALL(*system_call_mock, OsCompare_exchange_strong(_, _, _, _)).WillOnce(Return(true)).WillOnce(Return(false)).WillRepeatedly(Return(true));

    LogChannelMock lgr;
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    rb.is_wrap_ = true;
    (void)rb.Dequeue();
    SUCCEED();
}

} //namespace ringbuffer_ext_ut

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
