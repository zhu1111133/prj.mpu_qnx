#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diaguploadhandler.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagUploadHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_handler = std::make_shared<DiagUploadHandler>(*m_paraRef, m_provider);
    }

    void TearDown() override {
        for (const auto& p : m_tempFiles) {
            std::filesystem::remove(p);
        }
    }

    std::string createTempFile(const std::string& name, const std::string& content) {
        const std::string path = "/tmp/" + name;
        std::ofstream ofs(path, std::ios::binary);
        ofs << content;
        ofs.close();
        m_tempFiles.push_back(path);
        return path;
    }

    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
    DiagUploadHandler::Ptr m_handler;
    std::vector<std::string> m_tempFiles;
};

// ── isInWhilteList ──

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterMatch) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/ota/bsw/log/error.log"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterMatchTmpMaster) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/ota/bsw/log/otaclient.log"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterMatchOtaLog) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/ota/bsw/log/pkg_manager.log"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterMatchLogPrefix) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/ota/bsw/log/vpkg_manager.log"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterNoMatch) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/var/data/output.dat"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_EmptyPath) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, ""));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_EmptyList) {
    Vector<String> empty{};
    EXPECT_FALSE(m_handler->isInWhilteList(empty, "/ota/bsw/log/error.log"));
}

// ── setBlockCounter ──

TEST_F(DiagUploadHandlerTest, SetBlockCounter_NextBlock) {
    m_handler->m_blockCounter = 0;
    EXPECT_TRUE(m_handler->setBlockCounter(1));
    EXPECT_EQ(m_handler->m_blockCounter, 1u);
}

TEST_F(DiagUploadHandlerTest, SetBlockCounter_SameBlock) {
    m_handler->m_blockCounter = 5;
    EXPECT_TRUE(m_handler->setBlockCounter(5 % m_handler->BLOCK_COUNTER_MAX));
}

TEST_F(DiagUploadHandlerTest, SetBlockCounter_WrongBlock) {
    m_handler->m_blockCounter = 3;
    EXPECT_FALSE(m_handler->setBlockCounter(10));
}

TEST_F(DiagUploadHandlerTest, SetBlockCounter_WrapAround) {
    m_handler->m_blockCounter = 0xFFu;
    EXPECT_TRUE(m_handler->setBlockCounter(0));
    EXPECT_EQ(m_handler->m_blockCounter, 0x100u);
}

// ── transferReq (stub return) ──

TEST_F(DiagUploadHandlerTest, TransferReq_ReturnsValidFuture) {
    UDS_34_RequestingtoDownload req;
    auto f = m_handler->transferReq(req);
    EXPECT_NO_THROW(f.get());
}

// ── getFileLength ──

TEST_F(DiagUploadHandlerTest, GetFileLength_FileNotExist) {
    UInt64 size = 999;
    EXPECT_FALSE(m_handler->getFileLength("/tmp/nonexistent_upload_test.bin", size));
}

// ── diagTransferData ──

TEST_F(DiagUploadHandlerTest, DiagTransferData_RequestCountZero) {
    Vector<UInt8> data;
    EXPECT_FALSE(m_handler->diagTransferData(data, 0));
    EXPECT_TRUE(data.empty());
}

TEST_F(DiagUploadHandlerTest, DiagTransferData_FstreamNotOpen) {
    Vector<UInt8> data;
    EXPECT_FALSE(m_handler->diagTransferData(data, 1));
}

TEST_F(DiagUploadHandlerTest, DiagTransferData_ReadFromOpenFile) {
    const std::string content = "Hello, DiagUploadHandler test data for block read!";
    const std::string path = createTempFile("cam_upload_data_test.bin", content);

    m_handler->m_fs.open(path.c_str(), std::fstream::in | std::fstream::binary);
    ASSERT_TRUE(m_handler->m_fs.is_open());

    Vector<UInt8> data;
    EXPECT_TRUE(m_handler->diagTransferData(data, 1));
    EXPECT_FALSE(data.empty());
    m_handler->m_fs.close();
}

// ── diagTransferExit ──

TEST_F(DiagUploadHandlerTest, DiagTransferExit_FstreamNotOpen) {
    EXPECT_TRUE(m_handler->diagTransferExit());
}

TEST_F(DiagUploadHandlerTest, DiagTransferExit_CloseOpenFile) {
    const std::string path = createTempFile("cam_upload_exit_test.bin", "data");
    m_handler->m_fs.open(path.c_str(), std::fstream::in | std::fstream::binary);
    ASSERT_TRUE(m_handler->m_fs.is_open());

    EXPECT_TRUE(m_handler->diagTransferExit());
    EXPECT_FALSE(m_handler->m_fs.is_open());
}

// ── transferFile ──

TEST_F(DiagUploadHandlerTest, TransferFile_NotInWhitelist_SetsError) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/home/user/forbidden.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::ReadFile);
    auto f = m_handler->transferFile(req);
    auto ack = f.get();
    EXPECT_TRUE(ack.hasError());
}

TEST_F(DiagUploadHandlerTest, TransferFile_MasterWhitelist_FileNotExist) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/ota/bsw/log/error.log";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::ReadFile);
    auto f = m_handler->transferFile(req);
    auto ack = f.get();
    EXPECT_TRUE(ack.hasError());
}

TEST_F(DiagUploadHandlerTest, TransferFile_MasterWhitelist_ResetsBlockCounter) {
    m_handler->m_blockCounter = 42;
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/ota/bsw/log/otaclient.log";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::ReadFile);
    m_handler->transferFile(req);
    EXPECT_EQ(m_handler->m_blockCounter, 0u);
}

// ── transferData ──

TEST_F(DiagUploadHandlerTest, TransferData_WrongBlockCounter_SetsError) {
    m_handler->m_blockCounter = 5;
    UDS_36_TransmittingData data;
    data.blockSequenceCounter = 99;
    auto f = m_handler->transferData(data);
    auto ack = f.get();
    EXPECT_TRUE(ack.hasError());
}

TEST_F(DiagUploadHandlerTest, TransferData_MasterPath_DiagTransferDataFails) {
    m_handler->m_blockCounter = 0;

    UDS_36_TransmittingData data;
    data.blockSequenceCounter = 1;
    auto f = m_handler->transferData(data);
    auto ack = f.get();
    EXPECT_TRUE(ack.hasError());
}

TEST_F(DiagUploadHandlerTest, TransferData_MasterPath_DiagTransferDataSucceeds) {
    const std::string content(128, 'A');
    const std::string path = createTempFile("cam_transfer_data_test.bin", content);
    m_handler->m_fs.open(path.c_str(), std::fstream::in | std::fstream::binary);
    ASSERT_TRUE(m_handler->m_fs.is_open());

    m_handler->m_blockCounter = 0;

    UDS_36_TransmittingData data;
    data.blockSequenceCounter = 1;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
    m_handler->m_fs.close();
}

// ── transferExit ──

TEST_F(DiagUploadHandlerTest, TransferExit_MasterPath_FstreamNotOpen) {
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagUploadHandlerTest, TransferExit_MasterPath_ClosesFstream) {
    const std::string path = createTempFile("cam_exit_close.bin", "data");
    m_handler->m_fs.open(path.c_str(), std::fstream::in | std::fstream::binary);
    ASSERT_TRUE(m_handler->m_fs.is_open());

    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
    EXPECT_FALSE(m_handler->m_fs.is_open());
}
// slave-related tests removed: upload handler is master-only now.

// ── Constructor with nullptr ──

TEST_F(DiagUploadHandlerTest, Constructor_NullProvider) {
    EXPECT_NO_THROW(
        auto handler = std::make_shared<DiagUploadHandler>(*m_paraRef, nullptr)
    );
}
