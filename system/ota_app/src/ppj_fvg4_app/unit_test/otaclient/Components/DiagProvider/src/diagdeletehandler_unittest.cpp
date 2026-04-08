#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diagdeletehandler.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagDeleteHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_handler = std::make_shared<DiagDeleteHandler>(*m_paraRef, m_provider);
    }

    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
    DiagDeleteHandler::Ptr m_handler;
};

// ── isInWhilteList (actual class method via #define private public) ──

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_SlavePathMatch) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/tmp/slave_file.bin"));
}

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_SlavePathNoMatch) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/home/user/file.txt"));
}

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_MasterPathMatch) {
    EXPECT_TRUE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/tmp/cam_image.raw"));
}

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_MasterPathNoMatch) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathMasterWhileList, "/var/data/output.dat"));
}

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_ExactPrefixRejected) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/tmp/slave_"));
}

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_ShorterThanPrefixRejected) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, "/tmp/slav"));
}

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_EmptyPath) {
    EXPECT_FALSE(m_handler->isInWhilteList(m_handler->m_pathSlaveWhileList, ""));
}

TEST_F(DiagDeleteHandlerTest, IsInWhiteList_EmptyList) {
    Vector<String> empty{};
    EXPECT_FALSE(m_handler->isInWhilteList(empty, "/tmp/slave_file.bin"));
}

// ── transferReq / transferData / transferExit (stub returns) ──

TEST_F(DiagDeleteHandlerTest, TransferReq_ReturnsValidFuture) {
    UDS_34_RequestingtoDownload req;
    auto f = m_handler->transferReq(req);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDeleteHandlerTest, TransferData_ReturnsValidFuture) {
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDeleteHandlerTest, TransferExit_ReturnsValidFuture) {
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
}

// ── transferFile ──

TEST_F(DiagDeleteHandlerTest, TransferFile_SlaveWhitelistPath) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/slave_test.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::DeleteFile);
    auto f = m_handler->transferFile(req);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDeleteHandlerTest, TransferFile_MasterWhitelistPath_FileNotExist) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/master_nonexistent.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::DeleteFile);
    auto f = m_handler->transferFile(req);
    auto ack = f.get();
    EXPECT_TRUE(ack.hasError());
}

TEST_F(DiagDeleteHandlerTest, TransferFile_MasterWhitelistPath_FileExists) {
    const std::string path = "/tmp/master_test_delete.tmp";
    std::ofstream ofs(path);
    ofs << "test";
    ofs.close();
    ASSERT_TRUE(std::filesystem::exists(path));

    UDS_38_RequestingtoTransferFile req;
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::DeleteFile);
    auto f = m_handler->transferFile(req);
    EXPECT_NO_THROW(f.get());
    std::filesystem::remove(path);
}

TEST_F(DiagDeleteHandlerTest, TransferFile_NotInWhitelist_SetsError) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/home/user/forbidden.bin";
    req.filePath.assign(path.begin(), path.end());
    req.workmode = static_cast<UInt16>(WorkMode::DeleteFile);
    auto f = m_handler->transferFile(req);
    auto ack = f.get();
    EXPECT_TRUE(ack.hasError());
}

// ── slaveFileTransferDeleteRes ──

TEST_F(DiagDeleteHandlerTest, SlaveFileTransferDeleteRes_SuccessfulDelete) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(42, std::move(p));

    DiagFileTransferDeleteRes res;
    res.seqId_ = 42;
    res.error_ = false;
    m_handler->slaveFileTransferDeleteRes(res);
}

TEST_F(DiagDeleteHandlerTest, SlaveFileTransferDeleteRes_ErrorMessage) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(43, std::move(p));

    DiagFileTransferDeleteRes res;
    res.seqId_ = 43;
    res.error_ = true;
    m_handler->slaveFileTransferDeleteRes(res);
}

TEST_F(DiagDeleteHandlerTest, SlaveFileTransferDeleteRes_DynamicCastFail) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(44, std::move(p));

    swupdate::com::Message baseMsg;
    baseMsg.seqId_ = 44;
    baseMsg.error_ = false;
    m_handler->slaveFileTransferDeleteRes(baseMsg);
}
