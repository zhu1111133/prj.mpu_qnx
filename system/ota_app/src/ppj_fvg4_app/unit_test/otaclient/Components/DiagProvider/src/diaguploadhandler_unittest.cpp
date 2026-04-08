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
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/tmp/cam_image.raw"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterMatchTmpMaster) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/tmp/master_file.bin"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterMatchOtaLog) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/ota/bsw/log/ota_debug.log"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterMatchLogPrefix) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/log/MASTER_trace.log"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_MasterNoMatch) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/var/data/output.dat"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_SlaveMatch) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/tmp/slave_file.bin"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_SlaveMatchLogPrefix) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/log/SLAVE_trace.log"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_SlaveNoMatch) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/home/user/file.txt"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_ExactPrefixRejected) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/tmp/slave_"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_ShorterThanPrefix) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/tmp/slav"));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_EmptyPath) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, ""));
}

TEST_F(DiagUploadHandlerTest, IsInWhiteList_EmptyList) {
    Vector<String> empty{};
    EXPECT_FALSE(m_handler->isInWhilteList(empty, "/tmp/slave_file.bin"));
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
    const std::string path = "/tmp/master_nonexistent_upload.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::ReadFile);
    auto f = m_handler->transferFile(req);
    auto ack = f.get();
    EXPECT_TRUE(ack.hasError());
}

TEST_F(DiagUploadHandlerTest, TransferFile_MasterWhitelist_ResetsBlockCounter) {
    m_handler->m_blockCounter = 42;
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/master_reset_ctr.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::ReadFile);
    m_handler->transferFile(req);
    EXPECT_EQ(m_handler->m_blockCounter, 0u);
}

TEST_F(DiagUploadHandlerTest, TransferFile_MasterWhitelist_SetsDiagSlaveRequesterFalse) {
    m_handler->m_diagSlaveRequester = true;
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/master_flag_check.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::ReadFile);
    m_handler->transferFile(req);
    EXPECT_FALSE(m_handler->m_diagSlaveRequester);
}

TEST_F(DiagUploadHandlerTest, TransferFile_SlaveWhitelist_SetsDiagSlaveRequesterTrue) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/slave_upload_test.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::ReadFile);
    m_handler->transferFile(req);
    EXPECT_TRUE(m_handler->m_diagSlaveRequester);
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
    m_handler->m_diagSlaveRequester = false;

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
    m_handler->m_diagSlaveRequester = false;

    UDS_36_TransmittingData data;
    data.blockSequenceCounter = 1;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
    m_handler->m_fs.close();
}

TEST_F(DiagUploadHandlerTest, TransferData_SlavePath_SendsEvent) {
    m_handler->m_blockCounter = 0;
    m_handler->m_diagSlaveRequester = true;

    UDS_36_TransmittingData data;
    data.blockSequenceCounter = 1;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

// ── transferExit ──

TEST_F(DiagUploadHandlerTest, TransferExit_MasterPath_FstreamNotOpen) {
    m_handler->m_diagSlaveRequester = false;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagUploadHandlerTest, TransferExit_MasterPath_ClosesFstream) {
    const std::string path = createTempFile("cam_exit_close.bin", "data");
    m_handler->m_fs.open(path.c_str(), std::fstream::in | std::fstream::binary);
    ASSERT_TRUE(m_handler->m_fs.is_open());

    m_handler->m_diagSlaveRequester = false;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
    EXPECT_FALSE(m_handler->m_fs.is_open());
}

TEST_F(DiagUploadHandlerTest, TransferExit_SlavePath_SendsEvent) {
    m_handler->m_diagSlaveRequester = true;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
}

// ── slaveFileTransferUploadRes ──

TEST_F(DiagUploadHandlerTest, SlaveUploadRes_ErrorMessage) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(42, std::move(p));

    DiagFileTransferUploadRes res;
    res.seqId_ = 42;
    res.error_ = true;
    m_handler->slaveFileTransferUploadRes(res);
}

TEST_F(DiagUploadHandlerTest, SlaveUploadRes_SuccessFileSizeZero) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(50, std::move(p));

    DiagFileTransferUploadRes res;
    res.seqId_ = 50;
    res.error_ = false;
    m_handler->slaveFileTransferUploadRes(res);
}

TEST_F(DiagUploadHandlerTest, SlaveUploadRes_DynamicCastFail) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(51, std::move(p));

    swupdate::com::Message baseMsg;
    baseMsg.seqId_ = 51;
    baseMsg.error_ = false;
    m_handler->slaveFileTransferUploadRes(baseMsg);
}

// ── slaveFileTransferDataRes ──

TEST_F(DiagUploadHandlerTest, SlaveDataRes_ErrorMessage) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(60, std::move(p));

    DiagFileTransferDataRes res;
    res.seqId_ = 60;
    res.error_ = true;
    m_handler->slaveFileTransferDataRes(res);
}

TEST_F(DiagUploadHandlerTest, SlaveDataRes_SuccessEmptyData) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(61, std::move(p));

    DiagFileTransferDataRes res;
    res.seqId_ = 61;
    res.error_ = false;
    m_handler->slaveFileTransferDataRes(res);
}

TEST_F(DiagUploadHandlerTest, SlaveDataRes_DynamicCastFail) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(62, std::move(p));

    swupdate::com::Message baseMsg;
    baseMsg.seqId_ = 62;
    baseMsg.error_ = false;
    m_handler->slaveFileTransferDataRes(baseMsg);
}

// ── slaveFileTransferExitRes ──

TEST_F(DiagUploadHandlerTest, SlaveExitRes_ErrorMessage) {
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(70, std::move(p));

    DiagFileTransferExitRes res;
    res.seqId_ = 70;
    res.error_ = true;
    m_handler->slaveFileTransferExitRes(res);
}

TEST_F(DiagUploadHandlerTest, SlaveExitRes_SuccessExitResultTrue) {
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(71, std::move(p));

    DiagFileTransferExitRes res;
    res.seqId_ = 71;
    res.error_ = false;
    m_handler->slaveFileTransferExitRes(res);
}

TEST_F(DiagUploadHandlerTest, SlaveExitRes_DynamicCastFail) {
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(72, std::move(p));

    swupdate::com::Message baseMsg;
    baseMsg.seqId_ = 72;
    baseMsg.error_ = false;
    m_handler->slaveFileTransferExitRes(baseMsg);
}

// ── Constructor with nullptr ──

TEST_F(DiagUploadHandlerTest, Constructor_NullProvider) {
    EXPECT_NO_THROW(
        auto handler = std::make_shared<DiagUploadHandler>(*m_paraRef, nullptr)
    );
}
