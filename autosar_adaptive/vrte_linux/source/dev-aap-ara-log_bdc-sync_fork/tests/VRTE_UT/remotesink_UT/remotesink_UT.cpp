//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sys/uio.h>

#include <fstream>
#include <thread>

// #include "core/config.h"
#include "LogStreamStub.h"
#include "core/internal_log.h"
#include "dlt/dlt_msg_hdr.h"
#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_log_channel_mock.h"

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
volatile bool runningStatus{true};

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

class RemoteSink_UT : public ::testing::Test {
   public:
    virtual void SetUp() {
        runningStatus = true;
        std::stringstream ss;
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
    }

    std::shared_ptr<RemoteSink> sink0_;
    std::shared_ptr<ILogTransportLogMsg> transport_;
    LogTransportMock *lt_;
};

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

TEST_F(RemoteSink_UT, Send_WithValidData_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    const char msg[msg_len] = "fly-me-to-the-moon";
    sink0_->SetRunningStatus(&runningStatus);

    EXPECT_CALL(*lt_, Write(_, _)).WillOnce(Return(true));
    EXPECT_TRUE(sink0_->Send(msg, msg_len, "dummy msg"));
}

TEST_F(RemoteSink_UT, Send_WithInValidData_Fails) {
    sink0_->SetApid("dummy", "desc");
    sink0_->SetRunningStatus(&runningStatus);

    EXPECT_FALSE(sink0_->Send(nullptr, 10, "dummy msg"));
}

TEST_F(RemoteSink_UT, Send_WriteErrorMsgLength_Fails) {
    RemoteSink *sink0 = new RemoteSink{ara::core::String(prefix)};
    sink0->SetApid("dummy", "desc");
    const char msg[msg_len] = "fly-me-to-the-moon";
    sink0->SetRunningStatus(&runningStatus);
    EXPECT_FALSE(sink0->Send(msg, -1, "dummy msg"));
    delete sink0;
}

TEST_F(RemoteSink_UT, SendAll_WithCommonCase_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    char msg1[msg_len] = "fly-me-to-the-moon";
    char msg2[msg_len] = "blabla";
    sink0_->SetRunningStatus(&runningStatus);
    EXPECT_CALL(*lt_, Write(_, _)).WillOnce(Return(true));
    EXPECT_TRUE(sink0_->SendAll(msg1, msg_len, msg2, msg_len, "dummy msg"));
}

TEST_F(RemoteSink_UT, SendAll_WritevEAGAIN_Fails) {
    errno = EAGAIN;
    RemoteSink *sink0 = new RemoteSink{ara::core::String(prefix)};
    sink0->SetApid("dummy", "desc");
    char msg1[msg_len] = "fly-me-to-the-moon";
    char msg2[msg_len] = "blabla";
    sink0->SetRunningStatus(&runningStatus);
    EXPECT_FALSE(sink0->SendAll(msg1, msg_len, msg2, msg_len, "dummy msg"));
}

TEST_F(RemoteSink_UT, SendAll_WritevOther_Fails) {
    errno = ENOMEM;
    RemoteSink *sink0 = new RemoteSink{ara::core::String(prefix)};
    sink0->SetApid("dummy", "desc");
    char msg1[msg_len] = "fly-me-to-the-moon";
    char msg2[msg_len] = "blabla";
    sink0->SetRunningStatus(&runningStatus);
    EXPECT_FALSE(sink0->SendAll(msg1, msg_len, msg2, msg_len, "dummy msg"));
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

TEST_F(RemoteSink_UT, RegisterApp_WithCommonCase_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    const char desr[msg_len] = "fly-me-to-the-moon";
    pid_t pid = 1234;

    sink0_->SetRunningStatus(&runningStatus);

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_TRUE(sink0_->RegisterApp(pid, ara::core::StringView{desr}));  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterApp_ConnectFailed_Fails) {
    sink0_->SetApid("dummy", "desc");
    const char desr[msg_len] = "fly-me-to-the-moon";
    pid_t pid = 1234;

    sink0_->SetRunningStatus(&runningStatus);
    runningStatus = false;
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
    sink0_->SetRunningStatus(&runningStatus);
    runningStatus = false;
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
    sink0_->SetRunningStatus(&runningStatus);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(3).WillOnce(Return(true)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*lt_, Write(_, _)).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(0, sink0_->RegisterContext(ctid, lvl, ara::core::StringView{desr}).Value());  // default runningStatus is true
}

TEST_F(RemoteSink_UT, RegisterCtx_ConnectFailed_Fails) {
    sink0_->SetApid("dummy", "desc");
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    runningStatus = false;
    sink0_->SetRunningStatus(&runningStatus);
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

TEST_F(RemoteSink_UT, UnregisterCtx_WithCommonTestCase_Succeeds) {
    ara::core::String apid = "dumm";
    sink0_->SetApid(apid, "desc");
    const char ctid[msg_len] = "XXXA";

    pid_t pid = 1234;
    sink0_->SetRunningStatus(&runningStatus);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(false));
    sink0_->UnregisterContext(ctid, pid);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, Register_WithInvalidLogger_LogsError) {
    testing::internal::CaptureStderr();
    sink0_->Register(nullptr);
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("logger is nullptr!") != std::string::npos);
}

TEST_F(RemoteSink_UT, UnregisterCtx_FailConnect_Fails) {
    ara::core::String apid = "dumm";
    sink0_->SetApid(apid, "desc");
    const char ctid[msg_len] = "XXXA";

    pid_t pid = 1234;
    sink0_->SetRunningStatus(&runningStatus);

    runningStatus = false;
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(false));
    sink0_->UnregisterContext(ctid, pid);  // This send will fail the send since we rise terminating signal
}

TEST_F(RemoteSink_UT, SendLLTS_WithCommonCase_Succeeds) {
    sink0_->SetApid("dumm", "desc");

    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint8_t ts = 12;
    sink0_->SetRunningStatus(&runningStatus);

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(false));
    sink0_->SendLLTS(lvl, ts);  // default runningStatus is true
}

TEST_F(RemoteSink_UT, SendLLTS_FailConnect_Fails) {
    sink0_->SetApid("dumm", "desc");

    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint8_t ts = 12;
    sink0_->SetRunningStatus(&runningStatus);

    runningStatus = false;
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

    sink0_->SetRunningStatus(&runningStatus);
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

    sink0_->SetRunningStatus(&runningStatus);

    runningStatus = false;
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
    std::int32_t noar = 1;
    std::chrono::steady_clock::time_point steadyTime = std::chrono::steady_clock::now();
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(1).WillOnce(Return(true));
    sink0_->SetRunningStatus(&runningStatus);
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
    std::int32_t noar = 1;
    std::chrono::steady_clock::time_point steadyTime = std::chrono::steady_clock::now();
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    sink0_->SetRunningStatus(&runningStatus);

    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(6).WillRepeatedly(Return(true));
    EXPECT_CALL(*lt_, Write(_, _)).Times(6).WillOnce(Return(true)).WillRepeatedly(Return(false));
    sink0_->SendMessage(msg);  // default runningStatus is true
    sink0_->SendMessage(msg);  // This send will fail the send since we rise terminating signal
}

TEST_F(RemoteSink_UT, SendMessage_MsgLevelIsNotActive_Fails) {
    // Arrange
    LogMessageData msg{};
    LogChannelMock lc{};
    msg.logLevel = DLT_LOG_WARN;
    msg.logger = &lc;
    EXPECT_CALL(lc, GetRemoteLogLevel()).WillRepeatedly(Return(LogLevel::kOff));
    EXPECT_CALL(lc, GetFileLogLevel()).WillRepeatedly(Return(LogLevel::kOff));

    // Act & Assert
    sink0_->SendMessage(msg);
}

void WaitAndSendTerminate() {
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    runningStatus = false;
}

TEST_F(RemoteSink_UT, SetRunningStatus_ConnectIPCTerminatRunning_Succeeds) {
    char fifoPath_invalid[9] = "";
    strcpy(fifoPath_invalid, "/opt/dlm");
    RemoteSink *sink_local_0 = new RemoteSink{ara::core::String(fifoPath_invalid)};
    sink_local_0->wait_time_ = 500;
    sink_local_0->SetRunningStatus(&runningStatus);
    std::thread thread1(WaitAndSendTerminate);

    thread1.join();
    delete sink_local_0;
    SUCCEED();
}

TEST_F(RemoteSink_UT, SetRunningStatus_ConnectIPCExistFIFO_Succeeds) {
    sink0_->SetRunningStatus(&runningStatus);
    SUCCEED();
}

TEST_F(RemoteSink_UT, UnregisterContext_WithDefaultCase_Succeeds) {
    auto sink1 = std::shared_ptr<ILogSink>();
    auto sink2 = std::shared_ptr<ILogSink>();
    auto sink0 = new OrderedSinkSet(sink1, sink2);
    volatile bool bool_val = true;
    int pid = 1234;
    const ara::core::StringView desr = "desription";
    const ara::core::String ctid = "ctid";
    sink0->SetRunningStatus(&bool_val);
    sink0->SetApid("APID", "desc");
    EXPECT_TRUE(sink0->RegisterApp(pid, desr));
    sink0->UnregisterApp(pid);
    EXPECT_FALSE(sink0->RegisterContext(ctid.data(), ara::log::LogLevel::kWarn, desr));
    sink0->UnregisterContext(ctid, pid);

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
    SUCCEED();
}

TEST_F(RemoteSink_UT, Register_WithSuccessRegisterContext_Succeeds) {
    sink0_->SetApid("dummy", "desc");
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    sink0_->SetRunningStatus(&runningStatus);
    EXPECT_CALL(*lt_, ConnectIPC(_, _)).Times(3).WillOnce(Return(true)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*lt_, Write(_, _)).Times(2).WillRepeatedly(Return(true));
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillRepeatedly(Return(ctid));
    EXPECT_CALL(lc, GetRemoteLogLevel()).WillRepeatedly(Return(lvl));
    EXPECT_CALL(lc, GetDesc()).WillRepeatedly(Return(desr));
    sink0_->Register(&lc);
}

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
