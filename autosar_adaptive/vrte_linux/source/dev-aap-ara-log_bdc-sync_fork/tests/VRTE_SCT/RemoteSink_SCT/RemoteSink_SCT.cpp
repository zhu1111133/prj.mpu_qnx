//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <memory>

#include "LogStreamStub.h"
#include "core/config.h"
#include "core/internal_log.h"
#include "dlt/dlt_msg_hdr.h"
#include "mocks/i_log_channel_mock.h"
#include "ipc/fifo_transport.h"

#define private public
#include "ipc/remote_sink.h"
#undef private

using namespace bosch::vrte::log;
using namespace bosch::vrte::log::dlt;
using namespace bosch::vrte::log::ipc;

using ::testing::_;
using ::testing::Return;
using namespace std::chrono;
char prefix[2] = ".";
char logMsgfifoPath[9] = "";
volatile bool runningStatus{true};

const static size_t msg_len = 50;
int fd;

/// @brief Component Test of RemoteSink
///
/// @defgroup RemoteSink_CTs RemoteSink Component Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: CT_RemoteSinkExtFixture
///      :id: TS_COMPONENT_REMOTESINK
///      :status: accepted
///      :tests: SC_LOG_ADAPTER_R21-11, SC_LOG_CORE, SC_LOG_ADAPTER_DLT
///      :satisfied_by: CT_TESTFILE_REMOTESINK
///
///      **Test Scope**
///
///      | It is verified that the log-messages are sent to dlt daemon via RemoteSink
///      | and must be reflected at dlt receive side.
///      | Tests the Safe IPC interaction of rb-dltd and ara-log
///
///      **Test Design**
///
///      | Googletest Framework is used.
///
///      **Expected Test Result**
///
///      | All test-cases must pass successfully, without reporting any errors.
///
/// @endverbatim

class CT_RemoteSinkExtFixture : public ::testing::Test {
   public:
    virtual void SetUp() {
        std::stringstream ss;
        ss << "FIFO is clear";
        INFO_LOG(ss.str());
        std::fstream fs;
        fs.open(logMsgfifoPath, std::fstream::out | std::fstream::trunc);

        if (fs.is_open()) {
            puts("File successfully opened");
            fs.close();
        } else {
            puts("--Error opening file");
        }

        ss << "FIFO " << logMsgfifoPath << ": is clear";
        INFO_LOG(ss.str());

        // set up
        sink0 = std::shared_ptr<RemoteSink>(new RemoteSink{ara::core::String(prefix)});
        ss_fifo_ << "./dlt";
        transport_.reset(new FifoTransport(ss_fifo_.str(), false));
        sink0->SetLogMsgTransport(transport_);
        bool keepRunning_status = true;
        volatile bool *keepRunning_ = &keepRunning_status;
        sink0->transport_->ConnectIPC(keepRunning_, fifo_wait_millisec_);
    }

    std::shared_ptr<RemoteSink> sink0;
    std::stringstream ss_fifo_;
    std::shared_ptr<ILogTransportLogMsg> transport_;
};

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Ctor_DefaultState_Successul
///
/// **Expected Result:**
///
///      | ctor is called without error
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, Ctor_DefaultState_Successul) {
    ILogSink *sink0_local = new RemoteSink{ara::core::String(prefix)};
    delete sink0_local;
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Ctor_DefaultState_Successul
///
/// **Expected Result:**
///
///      | ctor is called without error
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, SetApid_DefaultState_Successul) {
    RemoteSink *sink0_local = new RemoteSink{ara::core::String(prefix)};
    sink0_local->SetApid("dummy", "desc");
    EXPECT_TRUE(memcmp(sink0_local->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);

    delete sink0_local;
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Ctor_DefaultState_Successul
///
/// **Expected Result:**
///
///      | ctor is called without error
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, Send_DefaultState_Successul) {
    sink0->SetApid("dummy", "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);
    const char msg[msg_len] = "fly-me-to-the-moon";
    sink0->SetRunningStatus(&runningStatus);

    sink0->Send(msg, msg_len, "dummy msg");

    char buff[msg_len];
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, msg_len);
    if(size_read <= 0){
        ss << "Read from Send Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    EXPECT_EQ(strcmp(msg, buff), 0);
    close(fdr_);
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send_WrongSize_Successul
///
/// **Expected Result:**
///
///      | message is still forwarded to ipc
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, Send_WrongSize_Successul) {
    RemoteSink *sink0_local = new RemoteSink{ara::core::String(prefix)};
    sink0_local->SetApid("dummy", "desc");
    EXPECT_TRUE(memcmp(sink0_local->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);
    const char msg[msg_len] = "fly-me-to-the-moon";
    sink0_local->Send(msg, -1, "dummy msg");
    delete sink0_local;
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: RegisterApp_DefaultState_Successul
///
/// **Expected Result:**
///
///      | registerApp is called without error and expected values are met
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, RegisterApp_DefaultState_Successul) {
    sink0->SetApid("dummy", "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);
    const char desr[msg_len] = "fly-me-to-the-moon";
    pid_t pid = 1234;
    sink0->SetRunningStatus(&runningStatus);
    sink0->RegisterApp(pid, ara::core::StringView{desr});

    char buff[20];  // 20 is RegisterAppPkt size
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, 20);
    if(size_read <= 0){
        ss << "Read from RegisterApp Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    RegisterAppMsg *pkt = reinterpret_cast<RegisterAppMsg *>(buff);
    EXPECT_TRUE(memcmp((*pkt).header.pattern, dltHeaderPattern, DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).header.message, DLT_USER_MESSAGE_REGISTER_APPLICATION);
    EXPECT_TRUE(memcmp((*pkt).regAppMsg.apid, "dumm", DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).regAppMsg.pid, pid);
    EXPECT_EQ((*pkt).regAppMsg.description_length, 18);

    char buff_desr[msg_len];
    memset(buff_desr, 0, msg_len);
    size_read = read(fdr_, buff_desr, msg_len);
    if(size_read <= 0){
        ss << "Read from RegisterAppMsg Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    EXPECT_TRUE(strcmp(reinterpret_cast<char *>(buff_desr), desr) == 0);
    close(fdr_);
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UnregisterApp_DefaultState_Successul
///
/// **Expected Result:**
///
///      | unregisterApp is called without error and expected values are met
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, UnregisterApp_DefaultState_Successul) {
    sink0->SetApid("dummy", "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);
    pid_t pid = 1234;
    sink0->SetRunningStatus(&runningStatus);
    sink0->UnregisterApp(pid);

    char buff[20];  // 20 is bigger than UnregisterAppMsg size
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, 20);
    if(size_read <= 0){
        ss << "Read from UnregisterApp Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    UnregisterAppMsg *pkt = reinterpret_cast<UnregisterAppMsg *>(buff);
    EXPECT_TRUE(memcmp((*pkt).header.pattern, dltHeaderPattern, DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).header.message, DLT_USER_MESSAGE_UNREGISTER_APPLICATION);
    EXPECT_TRUE(memcmp((*pkt).unregAppMsg.apid, "dumm", DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).unregAppMsg.pid, pid);
    close(fdr_);
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: RegisterCtx_DefaultState_Successul
///
/// **Expected Result:**
///
///      | registerCtx is called without error and expected values are met
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, RegisterCtx_DefaultState_Successul) {
    sink0->SetApid("dummy", "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);
    const char ctid[msg_len] = "XXXAX";
    const char desr[msg_len] = "fly-me-to-the-moon";
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    sink0->SetRunningStatus(&runningStatus);
    // sink0->isConnected = false;
    EXPECT_EQ(sink0->GetUniqueOffset(), 0);  // Needed to prevent app registration on first context reg
    sink0->is_registered_ = true;
    sink0->RegisterContext(ctid, lvl, ara::core::StringView{desr});

    char buff[30];  // 30 is RegisterCtxMsg size
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, 30);
    if(size_read <= 0){
        ss << "Read from RegisterCtx Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    RegisterCtxMsg *pkt = reinterpret_cast<RegisterCtxMsg *>(buff);
    EXPECT_TRUE(memcmp((*pkt).header.pattern, dltHeaderPattern, DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).header.message, DLT_USER_MESSAGE_REGISTER_CONTEXT);
    EXPECT_TRUE(memcmp((*pkt).regCtxMsg.ctid, "XXXA", DLT_ID_SIZE) == 0);
    EXPECT_TRUE(memcmp((*pkt).regCtxMsg.apid, "dumm", DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).regCtxMsg.log_level, static_cast<std::uint8_t>(lvl));
    EXPECT_EQ((*pkt).regCtxMsg.description_length, 18);

    char buff_desr[msg_len];
    memset(buff_desr, 0, msg_len);
    size_read = read(fdr_, buff_desr, msg_len);
    if(size_read <= 0){
        ss << "Read from RegisterCtxMsg Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    EXPECT_TRUE(strcmp(reinterpret_cast<char *>(buff_desr), desr) == 0);
    close(fdr_);
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UnregisterCtx_DefaultState_Successul
///
/// **Expected Result:**
///
///      | unregister is sent successfully and expected values are met
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, UnregisterCtx_DefaultState_Successul) {
    ara::core::String apid = "dumm";
    sink0->SetApid(apid, "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);
    const char ctid[msg_len] = "XXXA";

    pid_t pid = 1234;
    sink0->SetRunningStatus(&runningStatus);
    sink0->UnregisterContext(ctid, pid);
    char buff[30];  // 30 is bigger than UnregisterAppPkt size
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, 30);
    if(size_read <= 0){
        ss << "Read from UnregisterCtx Not successful" << size_read;
        INFO_LOG(ss.str());
    }
    UnregisterCtxMsg *pkt = reinterpret_cast<UnregisterCtxMsg *>(buff);
    EXPECT_TRUE(memcmp((*pkt).header.pattern, dltHeaderPattern, DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).header.message, DLT_USER_MESSAGE_UNREGISTER_CONTEXT);
    EXPECT_TRUE(memcmp((*pkt).unregCtxMsg.ctid, "XXXA", DLT_ID_SIZE) == 0);
    EXPECT_TRUE(memcmp((*pkt).unregCtxMsg.apid, apid.c_str(), DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).unregCtxMsg.pid, pid);

    close(fdr_);
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SendLLTS_DefaultState_Successul
///
/// **Expected Result:**
///
///      | llts is sent successfully and expected values are met
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, SendLLTS_DefaultState_Successul) {
    sink0->SetApid("dumm", "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);

    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint8_t ts = 12;
    sink0->SetRunningStatus(&runningStatus);
    sink0->SendLLTS(lvl, ts);

    char buff[30];  // 30 is bigger than LltsMsg size
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, 30);
    if(size_read <= 0){
        ss << "Read from SendLLTS Not successful" << size_read;
        INFO_LOG(ss.str());
    }
    LltsMsg *pkt = reinterpret_cast<LltsMsg *>(buff);
    EXPECT_TRUE(memcmp((*pkt).header.pattern, dltHeaderPattern, DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).header.message, DLT_USER_MESSAGE_APP_LL_TS);

    EXPECT_TRUE(memcmp((*pkt).lltsMsg.apid, "dumm", DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).lltsMsg.log_level, static_cast<std::uint8_t>(lvl));
    EXPECT_EQ((*pkt).lltsMsg.trace_status, ts);
    close(fdr_);
    // delete sink0;
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SendLog_DefaultState_Successul
///
/// **Expected Result:**
///
///      | log message is sent successfully and expected values are met
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, SendLog_DefaultState_Successul) {
    sink0->SetApid("dumm", "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);

    const std::uint8_t mcnt = 8;
    const std::uint32_t tmsp = 15;
    const ara::log::LogLevel lvl{ara::log::LogLevel::kVerbose};
    const std::uint32_t seid = 4567;
    const std::uint8_t noar = 7;
    const char ctid[msg_len] = "XXXAK";
    const char *payload = "E-ni-mi-ni-ma-ni-mo";
    const size_t payload_len = 20;

    sink0->SetRunningStatus(&runningStatus);
    sink0->SendLog(mcnt, tmsp, static_cast<std::uint8_t>(lvl), seid, noar, ctid, payload, payload_len);

    char buff[34];  // 34 is LogsMsg size
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, 34) ;
    if(size_read <= 0){
        ss << "Read from SendLog Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    LogsMsg *pkt = reinterpret_cast<LogsMsg *>(buff);
    EXPECT_TRUE(memcmp((*pkt).usrHeader.pattern, dltHeaderPattern, DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).usrHeader.message, DLT_USER_MESSAGE_LOG);
    EXPECT_EQ((*pkt).stdHeader.htyp, 0x3d);
    EXPECT_EQ((*pkt).stdHeader.mcnt, mcnt);
    EXPECT_EQ((*pkt).stdHeader.len, htons(static_cast<std::uint16_t>(sizeof(*pkt) - 8 + payload_len)));
    EXPECT_TRUE(memcmp((*pkt).exStdHeader.ecu, "ECU1", DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).exStdHeader.seid, seid);
    EXPECT_EQ((*pkt).exStdHeader.tmsp, htonl(tmsp));
    std::uint8_t verb = 1;
    std::uint8_t mtin = static_cast<std::uint8_t>(lvl);
    std::uint8_t mstp = 0;
    EXPECT_EQ((*pkt).exHeader.msin, static_cast<std::uint8_t>(mtin << DLT_ID_SIZE) | static_cast<std::uint8_t>(mstp << 1) | verb);
    EXPECT_EQ((*pkt).exHeader.noar, noar);
    EXPECT_TRUE(memcmp((*pkt).exHeader.apid, "dumm", DLT_ID_SIZE) == 0);
    EXPECT_TRUE(memcmp((*pkt).exHeader.ctid, "XXXA", DLT_ID_SIZE) == 0);

    char payload_read[payload_len];
    memset(payload_read, 0, payload_len);
    size_read = read(fdr_, payload_read, payload_len);
    if(size_read <= 0){
        ss << "Read from payload_read Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    EXPECT_TRUE(memcmp(reinterpret_cast<char *>(payload_read), payload, payload_len) == 0);
    close(fdr_);
    // delete sink0;
}

/// @addtogroup RemoteSink_CTs
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SendMessage_DefaultState_Successul
///
/// **Expected Result:**
///
///      | message is sent successfully and expected values are met
/// @endverbatim
TEST_F(CT_RemoteSinkExtFixture, SendMessage_DefaultState_Successul) {
    sink0->SetApid("dumm", "desc");
    EXPECT_TRUE(memcmp(sink0->apid_.c_str(), "dumm", DLT_ID_SIZE) == 0);

    LogMessageData msg{};
    LogChannelMock lc{};
    EXPECT_CALL(lc, GetId()).WillOnce(Return("XXXA"));
    EXPECT_CALL(lc, IsRegistered()).Times(1).WillOnce(Return(true));

    DltLogLevelType lvl = DLT_LOG_WARN;
    const size_t bufSize = 300;
    char buffer[bufSize] = "Test message";
    std::int32_t noar = 1;
    std::chrono::steady_clock::time_point steadyTime = std::chrono::steady_clock::now();
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
    msg.SetLogMessageData(&lc, lvl, buffer, bufSize, noar, steadyTime, systemTime);
    sink0->SetRunningStatus(&runningStatus);

    EXPECT_CALL(lc, GetRemoteLogLevel()).Times(1).WillOnce(Return(ara::log::LogLevel::kWarn));

    sink0->SendMessage(msg);

    char buff[34];  // 34 is LogsMsg size
    auto fdr_ = open(logMsgfifoPath, O_RDONLY);
    std::stringstream ss;
    ssize_t size_read = 0;
    size_read = read(fdr_, buff, 34);
    if(size_read <= 0){
        ss << "Read from SendMessage Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    LogsMsg *pkt = reinterpret_cast<LogsMsg *>(buff);
    EXPECT_TRUE(memcmp((*pkt).usrHeader.pattern, dltHeaderPattern, DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).usrHeader.message, DLT_USER_MESSAGE_LOG);
    EXPECT_EQ((*pkt).stdHeader.htyp, 0x3d);
    EXPECT_EQ((*pkt).stdHeader.mcnt, 0);
    EXPECT_EQ((*pkt).stdHeader.len, htons(static_cast<std::uint16_t>(sizeof(*pkt) - 8 + bufSize)));
    EXPECT_TRUE(memcmp((*pkt).exStdHeader.ecu, "ECU1", DLT_ID_SIZE) == 0);
    EXPECT_EQ((*pkt).exStdHeader.seid, getpid());
    EXPECT_EQ((*pkt).exStdHeader.tmsp,
              htonl(static_cast<std::uint32_t>(time_point_cast<microseconds>(steadyTime).time_since_epoch().count() / 100)));
    std::uint8_t verb = 1;
    std::uint8_t mtin = static_cast<std::uint8_t>(lvl);
    std::uint8_t mstp = 0;
    EXPECT_EQ((*pkt).exHeader.msin, static_cast<std::uint8_t>(mtin << DLT_ID_SIZE) | static_cast<std::uint8_t>(mstp << 1) | verb);
    EXPECT_EQ((*pkt).exHeader.noar, noar);
    EXPECT_TRUE(memcmp((*pkt).exHeader.apid, "dumm", DLT_ID_SIZE) == 0);
    EXPECT_TRUE(memcmp((*pkt).exHeader.ctid, "XXXA", DLT_ID_SIZE) == 0);

    char payload_read[bufSize];
    memset(payload_read, 0, bufSize);
    size_read = read(fdr_, payload_read, bufSize);
    if(size_read <= 0){
        ss << "Read from payload_read Not successful" << size_read;
        INFO_LOG(ss.str());
    }

    EXPECT_TRUE(memcmp(reinterpret_cast<char *>(payload_read), buffer, bufSize) == 0);
    close(fdr_);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);

    ara::core::String addr_ = prefix;
    addr_.append(ara::core::String("/dlt"));
    strcpy(logMsgfifoPath, addr_.c_str());
    // mkdir("./dltpipes",
    //       S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);  // NOTE: with read/write/search permissions for owner and group, and
                                                   // with read/search permissions for others
    std::fstream fs;
    fs.open(logMsgfifoPath, std::fstream::out | std::fstream::trunc);

    if (fs.is_open()) {
        puts("File successfully opened");
        fs.close();
    } else {
        puts("Error opening file");
    }

    int ret = RUN_ALL_TESTS();

    // remove log message FIFO, since we doesn't involve dlt daemon here
    if (remove(logMsgfifoPath) != 0)
        perror("Error deleting file");
    else
        puts("File successfully deleted");
    return ret;
}
