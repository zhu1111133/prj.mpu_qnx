//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
#include "common/ExcludeCoverageAdapter.h"

#include "i_log_sink.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sys/uio.h>
#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_log_channel_mock.h"
#include <fstream>
#include <thread>
#include "LogStreamStub.h"
#include "core/internal_log.h"
#include "dlt/dlt_msg_hdr.h"
EXCLUDE_COVERAGE_END

#define private public
#include "ipc/remote_sink.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;
using namespace bosch::vrte::log::dlt;
using namespace bosch::vrte::log::ipc;

using ::testing::_;
using ::testing::Return;
using namespace std::chrono;
char prefix[2] = ".";
char fifoPath[9] = "";
const static size_t msg_len = 50;
int fd;
std::shared_ptr<std::atomic_bool> runningStatus = std::make_shared<std::atomic_bool>(true);

template <typename T>
struct SetReturn {
    SetReturn(T *addr, T val) : addr_{addr} {
        old_ = std::exchange(*addr, val);
    }
    ~SetReturn() {
        *addr_ = old_;
    }
    T old_;
    T *addr_;
};

/// @brief RemoteSink class Unit-Tests
///
/// @page RemoteSinkUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RemoteSink_UT
///    :id: TS_UT_RemoteSink
///    :status: accepted
///    :tests: SC_LOG_MSG_HANDLER, SWS_AUTOSAR_LOGANDTRACE_EXT_10015, SWS_AUTOSAR_LOGANDTRACE_EXT_10016, DD_LOG_TIMESTAMP_OVERFLOW
///    :satisfied_by: UT_TESTFILE_REMOTESINK
///    :tags: test_interface, no_test_boundary, test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::ipc::RemoteSink` class and its members are validated for the logical correctness of their implementation.
///    - Create instance of RemoteSink and check for the validity of various APIs - SetApid, SetRunningStatus, SendAll etc.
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

class RemoteSink_UT : public ::testing::Test {
   public:
    virtual void SetUp() {
        runningStatus->store(true, std::memory_order_relaxed);
        std::stringstream ss{};
        ss << "FIFO is clear";
        INFO_LOG(ss.str());
        std::fstream fs;
        fs.open(fifoPath, std::fstream::out | std::fstream::trunc);
        fs.close();
        ss << "FIFO " << fifoPath << ": is clear";
        INFO_LOG(ss.str());

        // set up
        sink0_ = std::shared_ptr<RemoteSink>(new RemoteSink{ara::core::String(prefix)});
        lt_ = new LogTransportMock{};
        transport_.reset(lt_);
        sink0_->SetLogMsgTransport(transport_);

        sink1_ = std::shared_ptr<RemoteSink>(new RemoteSink{ara::core::String(prefix)});
        lt1_ = new LogTransportMock{};
        transport1_.reset(lt1_);
        sink1_->SetLogMsgTransport(transport1_);
    }

    std::shared_ptr<RemoteSink> sink0_;
    std::shared_ptr<ILogTransportLogMsg> transport_;
    LogTransportMock *lt_;

    std::shared_ptr<RemoteSink> sink1_;
    std::shared_ptr<ILogTransportLogMsg> transport1_;
    LogTransportMock *lt1_;
};

namespace remotesink_ut {

TEST_F(RemoteSink_UT, Ctor_WithCommonCase_Succeeds) {
    ILogSink *sink0_local = new RemoteSink{ara::core::String(prefix)};
    delete sink0_local;
    SUCCEED();
}

TEST_F(RemoteSink_UT, SetApid_WithCommonCase_Succeeds) {
    RemoteSink *sink0_local = new RemoteSink{ara::core::String(prefix)};
    sink0_local->SetApid("dummy", "desc");
    delete sink0_local;
    SUCCEED();
}

TEST_F(RemoteSink_UT, SetApid_ApidIsNotEmpty_Success) {
    RemoteSink *sink0_local = new RemoteSink{ara::core::String(prefix)};
    sink0_local->apid_.clear();
    sink0_local->SetApid("dummy2", "desc2");
    delete sink0_local;
    SUCCEED();
}

TEST_F(RemoteSink_UT, Send_WithValidData_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    char msg[msg_len] = "fly-me-to-the-moon";
    sink0_->SetRunningStatus(runningStatus.get());

    EXPECT_CALL(*lt_, Write(_, _)).WillOnce(Return(true));
    EXPECT_TRUE(sink0_->Send(msg, msg_len, "dummy msg"));
}

TEST_F(RemoteSink_UT, Send_WithInValidData_Fails) {
    sink0_->SetApid("dummy", "desc");
    sink0_->SetRunningStatus(runningStatus.get());

    EXPECT_FALSE(sink0_->Send(nullptr, 10, "dummy msg"));
}

TEST_F(RemoteSink_UT, Send_WriteErrorMsgLength_Fails) {
    RemoteSink *sink0 = new RemoteSink{ara::core::String(prefix)};
    sink0->SetApid("dummy", "desc");
    char msg[msg_len] = "fly-me-to-the-moon";
    sink0->SetRunningStatus(runningStatus.get());
    EXPECT_FALSE(sink0->Send(msg, -1, "dummy msg"));
    delete sink0;
}

TEST_F(RemoteSink_UT, SendAll_WithCommonCase_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    char msg1[msg_len] = "fly-me-to-the-moon";
    char msg2[msg_len] = "blabla";
    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, Write(_, _)).WillOnce(Return(true));
    EXPECT_TRUE(sink0_->SendAll(msg1, msg_len, msg2, msg_len, "dummy msg"));
}

TEST_F(RemoteSink_UT, SendAll_WritevEAGAIN_Fails) {
    errno = EAGAIN;
    RemoteSink *sink0 = new RemoteSink{ara::core::String(prefix)};
    sink0->SetApid("dummy", "desc");
    char msg1[msg_len] = "fly-me-to-the-moon";
    char msg2[msg_len] = "blabla";
    sink0->SetRunningStatus(runningStatus.get());
    EXPECT_FALSE(sink0->SendAll(msg1, msg_len, msg2, msg_len, "dummy msg"));
    delete sink0;
}

TEST_F(RemoteSink_UT, SendAll_WritevOther_Fails) {
    errno = ENOMEM;
    RemoteSink *sink0 = new RemoteSink{ara::core::String(prefix)};
    sink0->SetApid("dummy", "desc");
    char msg1[msg_len] = "fly-me-to-the-moon";
    char msg2[msg_len] = "blabla";
    sink0->SetRunningStatus(runningStatus.get());
    EXPECT_FALSE(sink0->SendAll(msg1, msg_len, msg2, msg_len, "dummy msg"));
    delete sink0;
}

TEST_F(RemoteSink_UT, ConnectIPC_IPCConnectionFails_ReturnsFalse) {
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillRepeatedly(Return(false));

    auto status = sink0_->ConnectIPC();
    EXPECT_FALSE(status);
}

TEST_F(RemoteSink_UT, ConnectIPC_IPCConnectionSucceeds_ReturnsTrue) {
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillRepeatedly(Return(true));

    auto status = sink0_->ConnectIPC();
    EXPECT_TRUE(status);
}

TEST_F(RemoteSink_UT, RegisterApp_DescriptionMax_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    std::ostringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65535) << "Desc";
    pid_t pid = 1234;

    sink0_->SetRunningStatus(runningStatus.get());

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillRepeatedly(Return(true));
    EXPECT_TRUE(sink0_->RegisterApp(pid, ara::core::StringView{ss.str()}));  // default runningStatus is true

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*lt_, Write(_, _)).WillOnce(Return(true));
    sink0_->UnregisterApp(pid);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterApp_WithCommonCase_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    const char desr[msg_len] = "fly-me-to-the-moon";
    pid_t pid = 1234;

    sink0_->SetRunningStatus(runningStatus.get());

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_TRUE(sink0_->RegisterApp(pid, ara::core::StringView{desr}));  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterApp_ConnectFailed_Fails) {
    sink0_->SetApid("dummy", "desc");
    const char desr[msg_len] = "fly-me-to-the-moon";
    pid_t pid = 1234;

    sink0_->SetRunningStatus(runningStatus.get());
    runningStatus->store(false, std::memory_order_relaxed);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).WillOnce(Return(false));
    sink0_->RegisterApp(pid, ara::core::StringView{desr});  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterApp_SendFailed_Fails) {
    sink0_->SetApid("dummy", "desc");
    const char desr[msg_len] = "fly-me-to-the-moon";
    pid_t pid = 1234;

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).WillRepeatedly(Return(false));
    EXPECT_FALSE(sink0_->RegisterApp(
        pid, ara::core::StringView{desr}));  // This send will fail the send since we rise terminating signal
}

TEST_F(RemoteSink_UT, UnregisterApp_WithCommonCase_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    pid_t pid = 1234;
    sink0_->SetRunningStatus(runningStatus.get());
    runningStatus->store(false, std::memory_order_relaxed);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*lt_, Write(_, _)).WillOnce(Return(true));
    sink0_->UnregisterApp(pid);  // default runningStatus is true
    sink0_->UnregisterApp(pid);  // This send will fail the send since we rise terminating signal

    SUCCEED();
}

TEST_F(RemoteSink_UT, RegisterCtx_WithCommonCase_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(3).WillOnce(Return(true)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*lt_, Write(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(0, sink0_->RegisterContext(ctid, lvl, ara::core::StringView{desr}).Value());  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterCtx_ConnectFailed_Fails) {
    sink0_->SetApid("dummy", "desc");
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    runningStatus->store(false, std::memory_order_relaxed);
    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(false));
    sink0_->RegisterContext(ctid, lvl, ara::core::StringView{desr});  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterCtx_SendFailed_Fails) {
    sink0_->SetApid("dummy", "desc");
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    // sink0->isConnected = true;
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillRepeatedly(Return(false));
    sink0_->RegisterContext(ctid, lvl, ara::core::StringView{desr});  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterCtx_DescriptionMax_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    std::ostringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65535) << "Desc";
    const char ctid[msg_len] = "XXXBX";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(3).WillOnce(Return(true)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*lt_, Write(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(1, sink0_->RegisterContext(ctid, lvl, ara::core::StringView{ss.str()}).Value());  // default runningStatus is true
}

TEST_F(RemoteSink_UT, UnregisterCtx_WithCommonTestCase_Succeeds) {
    ara::core::String apid = "dumm";
    sink0_->SetApid(apid, "desc");
    const char ctid[msg_len] = "XXXA";

    pid_t pid = 1234;
    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(false));
    sink0_->UnregisterContext(ctid, pid);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, UnregisterCtx_WriteLogTranportSuccessfully_Success) {
    ara::core::String apid = "dumm";
    sink0_->SetApid(apid, "desc");
    const char ctid[msg_len] = "XXXA";

    pid_t pid = 1234;
    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(true));
    sink0_->UnregisterContext(ctid, pid);  // default runningStatus is true
    SUCCEED();
}

TEST_F(RemoteSink_UT, Register_WithInvalidLogger_LogsError) {
    testing::internal::CaptureStderr();
    sink0_->Register(nullptr);
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("Passed logger pointer is nullptr!") != std::string::npos);
}

TEST_F(RemoteSink_UT, UnregisterCtx_FailConnect_Fails) {
    ara::core::String apid = "dumm";
    sink0_->SetApid(apid, "desc");
    const char ctid[msg_len] = "XXXA";

    pid_t pid = 1234;
    sink0_->SetRunningStatus(runningStatus.get());

    runningStatus->store(false, std::memory_order_relaxed);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(false));
    sink0_->UnregisterContext(ctid, pid);  // This send will fail the send since we rise terminating signal
}

TEST_F(RemoteSink_UT, SendLLTS_WithCommonCase_Succeeds) {
    sink0_->SetApid("dumm", "desc");

    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint8_t ts = 12;
    sink0_->SetRunningStatus(runningStatus.get());

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(false));
    sink0_->SendLLTS(lvl, ts);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, SendLLTS_WriteLogTranportSuccessfully_Success) {
    sink0_->SetApid("dumm", "desc");

    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint8_t ts = 12;
    sink0_->SetRunningStatus(runningStatus.get());

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(true));
    sink0_->SendLLTS(lvl, ts);  // default runningStatus is true
    SUCCEED();
}

TEST_F(RemoteSink_UT, SendLLTS_FailConnect_Fails) {
    sink0_->SetApid("dumm", "desc");

    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint8_t ts = 12;
    sink0_->SetRunningStatus(runningStatus.get());

    runningStatus->store(false, std::memory_order_relaxed);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(false));
    sink0_->SendLLTS(lvl, ts);  // This send will fail the send since we rise terminating signal
}

TEST_F(RemoteSink_UT, SendLog_WithCommonCase_Succeeds) {
    sink0_->SetApid("dumm", "desc");

    const std::uint8_t mcnt = 8;
    const std::uint32_t tmsp = 15;
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint32_t seid = 4567;
    const std::uint8_t noar = 7;
    const char ctid[msg_len] = "XXXAK";
    const char *payload = "E-ni-mi-ni-ma-ni-mo";
    const size_t payload_len = 20;

    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(false));
    sink0_->SendLog(mcnt, tmsp, static_cast<std::uint8_t>(lvl), seid, noar, ctid, payload,
                    payload_len);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, SendLog_PayloadLenMaxOver_Success) {
    sink0_->SetApid("dumm", "desc");

    const std::uint8_t mcnt = 8;
    const std::uint32_t tmsp = 15;
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint32_t seid = 4567;
    const std::uint8_t noar = 7;
    const char ctid[msg_len] = "XXXAK";
    char payload[65544]{0};

    std::ostringstream ss;
    ss << std::left << std::setfill('0') << std::setw(65536) << "Payload";
    strcpy(payload, ss.str().c_str());
    const size_t payload_len = strnlen(payload, 65544);

    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(false));
    sink0_->SendLog(mcnt, tmsp, static_cast<std::uint8_t>(lvl), seid, noar, ctid, payload,
                    payload_len);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, SendLog_FailConnect_Fails) {
    sink0_->SetApid("dumm", "desc");

    const std::uint8_t mcnt = 8;
    const std::uint32_t tmsp = 15;
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint32_t seid = 4567;
    const std::uint8_t noar = 7;
    const char ctid[msg_len] = "XXXAK";
    const char *payload = "E-ni-mi-ni-ma-ni-mo";
    const size_t payload_len = 20;

    sink0_->SetRunningStatus(runningStatus.get());

    runningStatus->store(false, std::memory_order_relaxed);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(false));
    sink0_->SendLog(mcnt, tmsp, static_cast<std::uint8_t>(lvl), seid, noar, ctid, payload,
                    payload_len);  // This send will fail the send since we rise terminating signal
}

TEST_F(RemoteSink_UT, SendMessage_Registered_Succeeds) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    std::chrono::steady_clock::time_point steadyTime = std::chrono::steady_clock::now();
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(true));
    sink0_->SetRunningStatus(runningStatus.get());
    sink0_->SendMessage(msg);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, SendMessage_NotRegistered_Succeeds) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(lc, GetRemoteLogLevel()).WillRepeatedly(Return(LogLevel::kWarn));
    EXPECT_CALL(lc, GetDesc()).Times(2).WillRepeatedly(Return("dummy"));
    EXPECT_CALL(lc, SetOffset(_)).Times(0);
    EXPECT_CALL(lc, SetRegistered(_)).Times(0);

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    std::chrono::steady_clock::time_point steadyTime = std::chrono::steady_clock::now();
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    sink0_->SetRunningStatus(runningStatus.get());

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(6).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(6).WillOnce(Return(true)).WillRepeatedly(Return(false));
    sink0_->SendMessage(msg);  // default runningStatus is true
    sink0_->SendMessage(msg);  // This send will fail the send since we rise terminating signal
}

// Create the mock function of FifoTransport::Write() for verifying timestamp value.
// Set to false if test case fails.
bool is_timestamp_test_passed = true;

// Test case specifies the timestamp value with TimestampValue enum.
enum class TimestampValue : uint32_t
{
    Zero,
    One,
    Max,
};

TimestampValue verified_timestamp = TimestampValue::Zero;

// Mock function of FifoTransport::Write
bool WriteVerifyTimeStamp(struct iovec (&iov)[2], ara::core::StringView msg) {
    // LogsMsg structure is put on iov[0]
    LogsMsg *pkt = static_cast<LogsMsg*>(iov[0].iov_base);
    uint32_t expected_timestamp = 0;
    (void)msg;
    // Set the test result as failure
    is_timestamp_test_passed = false;

    switch (verified_timestamp) {
        case (TimestampValue::Zero):
            expected_timestamp = 0;
            break;
        case (TimestampValue::One):
            expected_timestamp = 1;
            break;
        case (TimestampValue::Max):
            expected_timestamp = std::numeric_limits<std::uint32_t>::max();
            break;
        default:
            // No case
            expected_timestamp = 0;
            break;
    }

    if (ntohl(pkt->exStdHeader.tmsp) == expected_timestamp) {
        is_timestamp_test_passed = true;
    }
    return true;
}

TEST_F(RemoteSink_UT, SendMessage_NotOverFlowTimeStampZero_Success) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 0 μs.
    std::chrono::steady_clock::time_point steadyTime{std::chrono::microseconds{0}};
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    verified_timestamp = TimestampValue::Zero;
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(::testing::Invoke(WriteVerifyTimeStamp));
    sink0_->SetRunningStatus(runningStatus.get());
    sink0_->SendMessage(msg);  // default runningStatus is true
    ASSERT_TRUE(is_timestamp_test_passed);
}


TEST_F(RemoteSink_UT, SendMessage_NotOverFlowTimeStampOne_Success) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 1 from 100 μs.
    std::chrono::steady_clock::time_point steadyTime{std::chrono::microseconds{100}};
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    verified_timestamp = TimestampValue::One;
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(::testing::Invoke(WriteVerifyTimeStamp));
    sink0_->SetRunningStatus(runningStatus.get());
    sink0_->SendMessage(msg);  // default runningStatus is true
    ASSERT_TRUE(is_timestamp_test_passed);
}

TEST_F(RemoteSink_UT, SendMessage_NotOverFlowTimeStampMax_Success) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 4294967295(UINT32_MAX) from 429496729500 μs.
    // 429496729500[μs] / 100[μs] = 4294967295 = 0xFFFFFFFF
    std::chrono::steady_clock::time_point steadyTime{std::chrono::microseconds{429496729500}};
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    verified_timestamp = TimestampValue::Max;
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(::testing::Invoke(WriteVerifyTimeStamp));
    sink0_->SetRunningStatus(runningStatus.get());
    sink0_->SendMessage(msg);  // default runningStatus is true
    ASSERT_TRUE(is_timestamp_test_passed);
}

TEST_F(RemoteSink_UT, SendMessage_OverFlowTimeStampZero_Success) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 42949672960000 μs.
    // 42949672960000[μs] / 100[μs] = 429496729600 = 0x6400000000
    std::chrono::steady_clock::time_point steadyTime{std::chrono::microseconds{42949672960000}};
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    verified_timestamp = TimestampValue::Zero;
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(::testing::Invoke(WriteVerifyTimeStamp));
    sink0_->SetRunningStatus(runningStatus.get());
    sink0_->SendMessage(msg);  // default runningStatus is true
    ASSERT_TRUE(is_timestamp_test_passed);
}


TEST_F(RemoteSink_UT, SendMessage_OverFlowTimeStampOne_Success) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 42949672960100 μs.
    // 42949672960100[μs] / 100[μs] = 429496729601 = 0x6400000001
    std::chrono::steady_clock::time_point steadyTime{std::chrono::microseconds{42949672960100}};
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    verified_timestamp = TimestampValue::One;
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(::testing::Invoke(WriteVerifyTimeStamp));
    sink0_->SetRunningStatus(runningStatus.get());
    sink0_->SendMessage(msg);  // default runningStatus is true
    ASSERT_TRUE(is_timestamp_test_passed);
}

TEST_F(RemoteSink_UT, SendMessage_OverFlowTimeStampMax_Success) {
    sink0_->SetApid("dumm", "desc");

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillRepeatedly(Return(true));
    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillRepeatedly(Return(ara::log::LogLevel::kWarn));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::uint8_t noar = 1;
    // DLT timestamp unit is 100 μs with unit32_t range. Expected DLT timestamp value is 0 from 42949672959900 μs.
    // 42949672959900[μs] / 100[μs] = 429496729599 = 0x63FFFFFFFF
    std::chrono::steady_clock::time_point steadyTime{std::chrono::microseconds{42949672959900}};
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    verified_timestamp = TimestampValue::Max;
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(::testing::Invoke(WriteVerifyTimeStamp));
    sink0_->SetRunningStatus(runningStatus.get());
    sink0_->SendMessage(msg);  // default runningStatus is true
    ASSERT_TRUE(is_timestamp_test_passed);
}

TEST_F(RemoteSink_UT, SendMessage_MsgLevelIsNotActive_Fails) {
    // Arrange
    LogMessageData msg{};
    LogChannelMock lc{};
    msg.log_level_ = DLT_LOG_WARN;
    msg.logger_ = &lc;
    EXPECT_CALL(lc, GetRemoteLogLevel()).WillRepeatedly(Return(LogLevel::kOff));
    EXPECT_CALL(lc, GetFileLogLevel()).WillRepeatedly(Return(LogLevel::kOff));

    // Act & Assert
    sink0_->SendMessage(msg);
}

void WaitAndSendTerminate() {
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    runningStatus->store(false, std::memory_order_relaxed);
}

TEST_F(RemoteSink_UT, SetRunningStatus_ConnectIPCTerminatRunning_Succeeds) {
    char fifoPath_invalid[9] = "";
    strcpy(fifoPath_invalid, "/opt/dlm");
    RemoteSink *sink_local_0 = new RemoteSink{ara::core::String(fifoPath_invalid)};
    sink_local_0->wait_time_ = 500;
    sink_local_0->SetRunningStatus(runningStatus.get());
    std::thread thread1(WaitAndSendTerminate);

    thread1.join();
    delete sink_local_0;
    SUCCEED();
}

TEST_F(RemoteSink_UT, SetRunningStatus_ConnectIPCExistFIFO_Succeeds) {
    sink0_->SetRunningStatus(runningStatus.get());
    SUCCEED();
}

TEST_F(RemoteSink_UT, UnregisterContext_WithDefaultCase_Succeeds) {
    auto sink1 = std::shared_ptr<ILogSink>();
    auto sink2 = std::shared_ptr<ILogSink>();
    auto sink0 = new OrderedSinkSet(sink1, sink2);
    std::atomic_bool bool_val{true};
    int pid = 1234;
    const ara::core::StringView desr = "desription";
    const ara::core::String ctid = "ctid";
    sink0->SetRunningStatus(&bool_val);
    sink0->SetApid("APID", "desc");
    EXPECT_TRUE(sink0->RegisterApp(pid, desr));
    sink0->UnregisterApp(pid);
    EXPECT_FALSE(sink0->RegisterContext(ctid.data(), ara::log::LogLevel::kWarn, desr));
    sink0->UnregisterContext(ctid, pid);
    delete sink0;
    SUCCEED();
}

TEST_F(RemoteSink_UT, SendLog_WithNullptrTransport_Succeeds) {
    RemoteSink *sink0_local = new RemoteSink{ara::core::String(prefix)};
    const char desr[msg_len] = "fly-me-to-the-moon";
    pid_t pid = 1234;
    sink0_local->RegisterApp(pid, ara::core::StringView{desr});
    sink0_local->UnregisterApp(pid);
    const char ctid[msg_len] = "XXXAX";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    sink0_local->RegisterContext(ctid, lvl, ara::core::StringView{desr});
    sink0_local->UnregisterContext(ctid, pid);
    const std::uint8_t ts = 12;
    sink0_local->SendLLTS(lvl, ts);
    const std::uint8_t mcnt = 8;
    const std::uint32_t tmsp = 15;
    const std::uint32_t seid = 4567;
    const std::uint8_t noar = 7;
    const char *payload = "E-ni-mi-ni-ma-ni-mo";
    const size_t payload_len = 20;
    sink0_local->SendLog(mcnt, tmsp, static_cast<std::uint8_t>(lvl), seid, noar, ctid, payload, payload_len);
    delete sink0_local;
    SUCCEED();
}

TEST_F(RemoteSink_UT, Register_WithSuccessRegisterContext_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    sink0_->SetRunningStatus(runningStatus.get());
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(3).WillOnce(Return(true)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*lt_, Write(_, _)).Times(2).WillRepeatedly(Return(true));
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return(ctid));
    EXPECT_CALL(lc, GetRemoteLogLevel()).WillRepeatedly(Return(lvl));
    EXPECT_CALL(lc, GetDesc()).WillRepeatedly(Return(desr));
    sink0_->Register(&lc);
}

TEST_F(RemoteSink_UT, RegisterCtx_RegiApp_Fails) {
    // Arrange
    testing::internal::CaptureStderr();
    sink0_->SetApid("dummy", "desc");
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    // sink0->isConnected = true;

    // Act
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillRepeatedly(Return(false));
    sink0_->is_registered_ = false;
    sink0_->RegisterContext(ctid, lvl, ara::core::StringView{desr});  // default runningStatus is true

    // Assert
    std::string capture = testing::internal::GetCapturedStderr();
    std::stringstream expect_str{};
    expect_str << "Failed to register User Process with PID = " << getpid() << " with DLT!";
    ASSERT_TRUE(capture.find(expect_str.str().c_str()) != std::string::npos);
}

} //namespace remotesink_ut

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);

    // create log message FIFO, we don't have dlt daemon here
    std::fstream fs;
    fs.open(fifoPath, std::fstream::out | std::fstream::trunc);
    fs.close();

    // remove log message FIFO, we don't have dlt daemon here
    int ret = RUN_ALL_TESTS();
    if (remove(fifoPath) != 0)
        perror("Error deleting file");
    else
        puts("File successfully deleted");
    return ret;
}
