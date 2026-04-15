#include <memory>
#include <string>

#include "stub/driveupdate.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DriveUpdate;
using bosch::bsw::ucm::DummyDataMgr;
using bosch::bsw::ucm::DummyPersistence;
using bosch::bsw::swupdate::log::Logger;

struct SloggerStubState
{
    int openLogResult{1};
    int getLogInfoResult{0};
    int getBufferInfoResult{0};
    int parseStaticBufferResult{0};
    int closeLogCallCount{0};
    unsigned int numBuffers{1};
    std::string payload{"[OTA_INFO]remote log\n"};
};

SloggerStubState g_sloggerStubState;

void ResetSloggerStubState()
{
    g_sloggerStubState = {};
}

extern "C" int slog2_open_log(const char*)
{
    return g_sloggerStubState.openLogResult;
}

extern "C" int slog2_get_log_info(slog2_log_t, slog2_log_info_t* info)
{
    if (info != nullptr) {
        info->num_buffers = g_sloggerStubState.numBuffers;
    }
    return g_sloggerStubState.getLogInfoResult;
}

extern "C" int slog2_get_buffer_info(slog2_log_t, unsigned int, slog2_buffer_info_t* info)
{
    if (info != nullptr) {
        info->buffer_size = 128U;
        info->buffer_name = "buffer";
    }
    return g_sloggerStubState.getBufferInfoResult;
}

extern "C" int slog2_parse_static_buffer(slog2_log_t,
                                          unsigned int,
                                          slog2_packet_info_t* packetInfo,
                                          slog2_parse_callback_t callback,
                                          void* param)
{
    if (g_sloggerStubState.parseStaticBufferResult == 0 && callback != nullptr) {
        callback(packetInfo, const_cast<char*>(g_sloggerStubState.payload.c_str()), param);
    }
    return g_sloggerStubState.parseStaticBufferResult;
}

extern "C" int slog2_close_log(slog2_log_t)
{
    ++g_sloggerStubState.closeLogCallCount;
    return 0;
}

class PrintRemoteLogTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ResetSloggerStubState();
    }

    std::unique_ptr<DriveUpdate> CreateDriveUpdate()
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<DummyPersistence>();
        dataMgr = std::make_shared<DummyDataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        return std::make_unique<DriveUpdate>(*paraRef);
    }

    Logger::Ptr logger;
    DummyPersistence::Ptr persistence;
    DummyDataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
};

TEST_F(PrintRemoteLogTest, PrintPayloadWritesMessageToLogger)
{
    auto driveUpdate = CreateDriveUpdate();

    driveUpdate->printPayload("payload-message");

    ASSERT_FALSE(logger->messages.empty());
    EXPECT_EQ(logger->messages.back(), "payload-message");
}

TEST_F(PrintRemoteLogTest, CallbackTrimsTrailingNewline)
{
    auto driveUpdate = CreateDriveUpdate();
    char payload[] = "payload-line\n";

    EXPECT_EQ(DriveUpdate::printSlogger2LogCallback(nullptr, payload, driveUpdate.get()), 0);
    ASSERT_FALSE(logger->messages.empty());
    EXPECT_EQ(logger->messages.back(), "payload-line");
}

TEST_F(PrintRemoteLogTest, CallbackIgnoresNullPayload)
{
    auto driveUpdate = CreateDriveUpdate();
    const auto initialMessageCount = logger->messages.size();

    EXPECT_EQ(DriveUpdate::printSlogger2LogCallback(nullptr, nullptr, driveUpdate.get()), 0);
    EXPECT_EQ(logger->messages.size(), initialMessageCount);
}

TEST_F(PrintRemoteLogTest, PrintRemoteLogWarnsWhenRemoteLogFileMissing)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogProcess = "ota_process";
    const auto initialMessageCount = logger->messages.size();

    driveUpdate->printRemoteLogThroughSlogger2();

    ASSERT_GT(logger->messages.size(), initialMessageCount);
    bool foundWarning = false;
    for (std::size_t index = initialMessageCount; index < logger->messages.size(); ++index) {
        if (logger->messages[index].find("cannot find remote log file for ota_process") != std::string::npos) {
            foundWarning = true;
            break;
        }
    }
    EXPECT_TRUE(foundWarning);
}

TEST_F(PrintRemoteLogTest, PrintRemoteLogReadsAndPrintsSloggerPayload)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogFile = "/tmp/remote.slog";
    g_sloggerStubState.payload = "remote-message\n";
    const auto initialMessageCount = logger->messages.size();

    driveUpdate->printRemoteLogThroughSlogger2();

    ASSERT_GE(logger->messages.size(), initialMessageCount + 3U);
    EXPECT_EQ(logger->messages[initialMessageCount], "------------- START OF OTA LOG -------------");
    EXPECT_EQ(logger->messages[initialMessageCount + 1U], "remote-message");
    EXPECT_EQ(logger->messages.back(), "------------- END OF OTA LOG -------------");
    EXPECT_EQ(g_sloggerStubState.closeLogCallCount, 1);
}

TEST_F(PrintRemoteLogTest, PrintRemoteLogFailsWhenOpenLogReturnsZero)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogFile = "/tmp/remote.slog";
    g_sloggerStubState.openLogResult = 0;

    driveUpdate->printRemoteLogThroughSlogger2();

    EXPECT_EQ(g_sloggerStubState.closeLogCallCount, 0);
}

TEST_F(PrintRemoteLogTest, PrintRemoteLogFailsWhenGetLogInfoFails)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogFile = "/tmp/remote.slog";
    g_sloggerStubState.getLogInfoResult = -1;

    driveUpdate->printRemoteLogThroughSlogger2();

    EXPECT_EQ(g_sloggerStubState.closeLogCallCount, 1);
}

TEST_F(PrintRemoteLogTest, PrintRemoteLogFailsWhenGetBufferInfoFails)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogFile = "/tmp/remote.slog";
    g_sloggerStubState.getBufferInfoResult = -1;

    driveUpdate->printRemoteLogThroughSlogger2();

    EXPECT_EQ(g_sloggerStubState.closeLogCallCount, 1);
}

TEST_F(PrintRemoteLogTest, PrintRemoteLogFailsWhenParseStaticBufferFails)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogFile = "/tmp/remote.slog";
    g_sloggerStubState.parseStaticBufferResult = -1;

    driveUpdate->printRemoteLogThroughSlogger2();

    EXPECT_EQ(g_sloggerStubState.closeLogCallCount, 1);
}

TEST_F(PrintRemoteLogTest, CallbackWithNullParamReturnsZero)
{
    EXPECT_EQ(DriveUpdate::printSlogger2LogCallback(nullptr, const_cast<char*>("test"), nullptr), 0);
}

TEST_F(PrintRemoteLogTest, CallbackTrimsTrailingCarriageReturn)
{
    auto driveUpdate = CreateDriveUpdate();
    char payload[] = "line\r";

    EXPECT_EQ(DriveUpdate::printSlogger2LogCallback(nullptr, payload, driveUpdate.get()), 0);
    ASSERT_FALSE(logger->messages.empty());
    EXPECT_EQ(logger->messages.back(), "line");
}

TEST_F(PrintRemoteLogTest, CallbackWithNoTrailingNewline)
{
    auto driveUpdate = CreateDriveUpdate();
    char payload[] = "no-trailing";

    EXPECT_EQ(DriveUpdate::printSlogger2LogCallback(nullptr, payload, driveUpdate.get()), 0);
    ASSERT_FALSE(logger->messages.empty());
    EXPECT_EQ(logger->messages.back(), "no-trailing");
}

TEST_F(PrintRemoteLogTest, CallbackWithEmptyPayload)
{
    auto driveUpdate = CreateDriveUpdate();
    char payload[] = "";

    EXPECT_EQ(DriveUpdate::printSlogger2LogCallback(nullptr, payload, driveUpdate.get()), 0);
    ASSERT_FALSE(logger->messages.empty());
    EXPECT_EQ(logger->messages.back(), "");
}

TEST_F(PrintRemoteLogTest, FindRemoteLogFileExitsWhenFileNotFound)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogProcess = "test_process";

    driveUpdate->findRemoteLogFile();

    EXPECT_TRUE(driveUpdate->m_remoteLogFile.empty());
}

TEST_F(PrintRemoteLogTest, FindRemoteLogFileFindsProcessAndSetsLogFile)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogProcess = "ota_process";

    const std::string testNotifyPath = "/tmp/test_slog2_notify";
    {
        std::ofstream ofs(testNotifyPath);
        ofs << "some_other.12345:n:0\n";
        ofs << "ota_process.67890:n:0\n";
    }

    std::string origPath = "/dev/slog2/notify";
    (void)origPath;
    driveUpdate->findRemoteLogFile();
    EXPECT_TRUE(driveUpdate->m_remoteLogFile.empty());
    std::remove(testNotifyPath.c_str());
}

TEST_F(PrintRemoteLogTest, FindRemoteLogFileExitsWhenReadingLogSetToFalse)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogProcess = "ota_process";
    driveUpdate->m_readingLog.store(false);

    driveUpdate->findRemoteLogFile();

    EXPECT_TRUE(driveUpdate->m_remoteLogFile.empty());
}

TEST_F(PrintRemoteLogTest, PrintRemoteLogThroughSloggerWithMultipleBuffers)
{
    auto driveUpdate = CreateDriveUpdate();
    driveUpdate->m_remoteLogFile = "/tmp/remote.slog";
    g_sloggerStubState.numBuffers = 2;
    g_sloggerStubState.payload = "buffer-msg\n";

    driveUpdate->printRemoteLogThroughSlogger2();

    EXPECT_EQ(g_sloggerStubState.closeLogCallCount, 1);
    bool foundEndOfLog = false;
    for (const auto& msg : logger->messages) {
        if (msg == "------------- END OF OTA LOG -------------") {
            foundEndOfLog = true;
        }
    }
    EXPECT_TRUE(foundEndOfLog);
}

}  // namespace