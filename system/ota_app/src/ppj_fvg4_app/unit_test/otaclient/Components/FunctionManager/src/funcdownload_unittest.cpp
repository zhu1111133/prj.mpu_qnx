#include <string>
#include <memory>
#include <fstream>
#include <vector>
#include <sstream>
#include <cstdio>

#define private public
#define protected public

#include "funcdownload.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class FuncDownloadTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        download = std::make_unique<FuncDownload>(*paraRef, *event, pkgMgr);
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncDownload> download;
};

TEST_F(FuncDownloadTest, Constructor_DefaultIdle) {
    EXPECT_EQ(download->m_stsId, FuncDownload::StsId::kIdle);
    EXPECT_EQ(download->getFuncId(), FuncId::kDownload);
}

TEST_F(FuncDownloadTest, Proc_Error_InIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncDownloadTest, Proc_UnknownMsg_InIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyFininsh));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncDownloadTest, Proc_Error_InDataTransfer) {
    download->m_stsId = FuncDownload::StsId::kDataTransfer;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncDownloadTest, Proc_UnknownMsg_InDataTransfer) {
    download->m_stsId = FuncDownload::StsId::kDataTransfer;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyFininsh));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncDownloadTest, Proc_Error_InTransferExit) {
    download->m_stsId = FuncDownload::StsId::kTransferExit;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncDownloadTest, Proc_UnknownMsg_InTransferExit) {
    download->m_stsId = FuncDownload::StsId::kTransferExit;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyFininsh));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncDownloadTest, JudgeDiagTransmittingDataSequence_Expected) {
    auto result = download->judgeDiagTransmittingDataSequence(1);
    EXPECT_EQ(result, FuncDownload::BlockSeqCheckedResult::kExpected);
}

TEST_F(FuncDownloadTest, JudgeDiagTransmittingDataSequence_Duplicate) {
    download->m_expectedTransferDataSeq = 2;
    auto result = download->judgeDiagTransmittingDataSequence(1);
    EXPECT_EQ(result, FuncDownload::BlockSeqCheckedResult::kDuplicated);
}

TEST_F(FuncDownloadTest, JudgeDiagTransmittingDataSequence_NotContinuous) {
    download->m_expectedTransferDataSeq = 5;
    auto result = download->judgeDiagTransmittingDataSequence(10);
    EXPECT_EQ(result, FuncDownload::BlockSeqCheckedResult::kNotContinuous);
}

TEST_F(FuncDownloadTest, JudgeDiagTransmittingDataSequence_DuplicateWrapAround) {
    download->m_expectedTransferDataSeq = 0;
    auto result = download->judgeDiagTransmittingDataSequence(0xFF);
    EXPECT_EQ(result, FuncDownload::BlockSeqCheckedResult::kDuplicated);
}

// --- changeSts ---

TEST_F(FuncDownloadTest, ChangeSts_Idle_ReturnsIdleFuncId) {
    FuncId result = download->changeSts(FuncDownload::StsId::kIdle);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(download->m_stsId, FuncDownload::StsId::kIdle);
}

TEST_F(FuncDownloadTest, ChangeSts_DataTransfer_ReturnsFuncIdDownload) {
    FuncId result = download->changeSts(FuncDownload::StsId::kDataTransfer);
    EXPECT_EQ(result, FuncId::kDownload);
    EXPECT_EQ(download->m_stsId, FuncDownload::StsId::kDataTransfer);
}

// --- incExpectedTransferDataSeq ---

TEST_F(FuncDownloadTest, IncExpectedTransferDataSeq_NormalIncrement) {
    download->m_expectedTransferDataSeq = 1;
    download->incExpectedTransferDataSeq();
    EXPECT_EQ(download->m_expectedTransferDataSeq, 2);
}

TEST_F(FuncDownloadTest, IncExpectedTransferDataSeq_WrapAround) {
    download->m_expectedTransferDataSeq = 0xFF;
    download->incExpectedTransferDataSeq();
    EXPECT_EQ(download->m_expectedTransferDataSeq, 0);
}

// --- diagCreateFile ---

TEST_F(FuncDownloadTest, DISABLED_DiagCreateFile_BaseMessage_CastFails_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFile));
    FuncId result = download->diagCreateFile(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DISABLED_DiagCreateFile_BaseMessage_CastFails_SendsWrongMessageType) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFile));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->diagCreateFile(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::WrongMessageType);
}

TEST_F(FuncDownloadTest, DiagCreateFile_EmptyFilepath_ReturnsIdle) {
    DiagRequestFileReq req;
    req.setFilepath("");
    req.setFileSize(100);
    req.setWorkMode(1);
    req.setdataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagCreateFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DiagCreateFile_EmptyFilepath_SendsFilePathInvalid) {
    DiagRequestFileReq req;
    req.setFilepath("");
    req.setFileSize(100);
    req.setWorkMode(1);
    req.setdataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagCreateFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::FilePathInvalid);
}

TEST_F(FuncDownloadTest, DiagCreateFile_ValidReq_StubCantCreateDir_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::utl;
    using namespace bosch::bsw::swupdate::com;

    g_stub_disk_space_ref() = 0;
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = false;

    DiagRequestFileReq req;
    req.setFilepath("/tmp/test_create_file.bin");
    req.setFileSize(100);
    req.setWorkMode(1);
    req.setdataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagCreateFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    g_stub_disk_space_ref() = 1000000000ULL;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_create_dir_ref() = true;
}

TEST_F(FuncDownloadTest, DiagCreateFile_DiskSpaceInsufficient_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::com;

    g_stub_disk_space_ref() = 0;
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = true;

    DiagRequestFileReq req;
    req.setFilepath("/tmp/test_create_nospace.bin");
    req.setFileSize(100);
    req.setWorkMode(1);
    req.setdataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagCreateFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    g_stub_disk_space_ref() = 1000000000ULL;
    g_stub_file_exists_ref() = true;
}

TEST_F(FuncDownloadTest, DiagCreateFile_Success_ReturnsDataTransfer) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_create_file_ok.bin";
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);
    req.setWorkMode(1);
    req.setdataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagCreateFile(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
}

TEST_F(FuncDownloadTest, DiagCreateFile_MfsAlreadyOpen_ResetsAndCreates) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_create_file_mfs.bin";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }
    download->m_fs = std::make_unique<std::fstream>(tmpPath.c_str(), std::fstream::out | std::fstream::binary);

    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);
    req.setWorkMode(1);
    req.setdataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagCreateFile(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
}

TEST_F(FuncDownloadTest, DiagCreateFile_DirNotExist_CreateDirSuccess) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_create_file_mkdir.bin";
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);
    req.setWorkMode(1);
    req.setdataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagCreateFile(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
}

// --- diagRequestDownloadFile ---

TEST_F(FuncDownloadTest, DISABLED_DiagRequestDownloadFile_BaseMessage_CastFails_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestDownload));
    FuncId result = download->diagRequestDownloadFile(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DISABLED_DiagRequestDownloadFile_BaseMessage_CastFails_SendsWrongMessageType) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestDownload));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->diagRequestDownloadFile(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::WrongMessageType);
}

TEST_F(FuncDownloadTest, DiagRequestDownloadFile_EmptyFilepath_ReturnsIdle) {
    DiagRequestDownloadReq req;
    req.setFilepath("");
    req.setFileSize(100);

    Message& msgRef = req;
    FuncId result = download->diagRequestDownloadFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DiagRequestDownloadFile_EmptyFilepath_SendsFilePathInvalid) {
    DiagRequestDownloadReq req;
    req.setFilepath("");
    req.setFileSize(100);

    Message& msgRef = req;
    FuncId result = download->diagRequestDownloadFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::FilePathInvalid);
}

TEST_F(FuncDownloadTest, DiagRequestDownloadFile_ValidReq_StubCantCreateDir_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::utl;
    using namespace bosch::bsw::swupdate::com;

    g_stub_disk_space_ref() = 0;
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = false;

    DiagRequestDownloadReq req;
    req.setFilepath("/tmp/test_download.bin");
    req.setFileSize(100);

    Message& msgRef = req;
    FuncId result = download->diagRequestDownloadFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    g_stub_disk_space_ref() = 1000000000ULL;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_create_dir_ref() = true;
}

TEST_F(FuncDownloadTest, DiagRequestDownloadFile_DiskSpaceInsufficient_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::com;

    g_stub_disk_space_ref() = 0;
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = true;

    DiagRequestDownloadReq req;
    req.setFilepath("/tmp/test_download_nospace.bin");
    req.setFileSize(100);

    Message& msgRef = req;
    FuncId result = download->diagRequestDownloadFile(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    g_stub_disk_space_ref() = 1000000000ULL;
    g_stub_file_exists_ref() = true;
}

TEST_F(FuncDownloadTest, DiagRequestDownloadFile_Success_ReturnsDataTransfer) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_download_ok.bin";
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestDownloadReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);

    Message& msgRef = req;
    FuncId result = download->diagRequestDownloadFile(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
}

TEST_F(FuncDownloadTest, DiagRequestDownloadFile_MfsAlreadyOpen_ResetsAndCreates) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_download_mfs.bin";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }
    download->m_fs = std::make_unique<std::fstream>(tmpPath.c_str(), std::fstream::out | std::fstream::binary);

    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestDownloadReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);

    Message& msgRef = req;
    FuncId result = download->diagRequestDownloadFile(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
}

TEST_F(FuncDownloadTest, DiagRequestDownloadFile_DirNotExist_CreateDirSuccess) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_download_mkdir.bin";
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestDownloadReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);

    Message& msgRef = req;
    FuncId result = download->diagRequestDownloadFile(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
}

// --- diagTransferData ---

TEST_F(FuncDownloadTest, DISABLED_DiagTransferData_BaseMessage_CastFails_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferData));
    FuncId result = download->diagTransferData(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DISABLED_DiagTransferData_BaseMessage_CastFails_SendsWrongMessageType) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferData));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->diagTransferData(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::WrongMessageType);
}

TEST_F(FuncDownloadTest, DiagTransferData_WrongSequence_ReturnsIdle) {
    download->m_expectedTransferDataSeq = 5;

    DiagTransferDataReq req;
    req.setBlockCounter(10);
    req.setData({0x01, 0x02});

    Message& msgRef = req;
    FuncId result = download->diagTransferData(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DiagTransferData_WrongSequence_SendsIncorrectBlock) {
    download->m_expectedTransferDataSeq = 5;

    DiagTransferDataReq req;
    req.setBlockCounter(10);
    req.setData({0x01, 0x02});

    Message& msgRef = req;
    FuncId result = download->diagTransferData(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::IncorrectBlock);
}

TEST_F(FuncDownloadTest, DiagTransferData_DuplicateSequence_ReturnsDataTransfer) {
    download->m_expectedTransferDataSeq = 2;

    DiagTransferDataReq req;
    req.setBlockCounter(1);
    req.setData({0xAA, 0xBB});

    Message& msgRef = req;
    FuncId result = download->diagTransferData(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);
    EXPECT_EQ(download->m_expectedTransferDataSeq, 2);
}

TEST_F(FuncDownloadTest, DiagTransferData_CorrectSeq_NullFs_ReturnsIdle) {
    download->m_expectedTransferDataSeq = 1;
    download->m_fs = nullptr;

    DiagTransferDataReq req;
    req.setBlockCounter(1);
    req.setData({0xAA, 0xBB});

    Message& msgRef = req;
    FuncId result = download->diagTransferData(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DiagTransferData_CorrectSeq_NullFs_SendsFileNotOpen) {
    download->m_expectedTransferDataSeq = 1;
    download->m_fs = nullptr;

    DiagTransferDataReq req;
    req.setBlockCounter(1);
    req.setData({0xAA, 0xBB});

    Message& msgRef = req;
    FuncId result = download->diagTransferData(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::FileNotOpen);
}

TEST_F(FuncDownloadTest, DiagTransferData_CorrectSeq_FsOpen_WritesData) {
    const std::string tmpPath = "/tmp/test_funcdownload_transfer.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }

    download->m_expectedTransferDataSeq = 1;
    download->m_fs = std::make_unique<std::fstream>(tmpPath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
    ASSERT_TRUE(download->m_fs != nullptr && download->m_fs->is_open());

    DiagTransferDataReq req;
    req.setBlockCounter(1);
    req.setData({0xDE, 0xAD, 0xBE, 0xEF});

    Message& msgRef = req;
    FuncId result = download->diagTransferData(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);
    EXPECT_EQ(download->m_expectedTransferDataSeq, 2);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
}

// --- diagTransferExit ---

TEST_F(FuncDownloadTest, DISABLED_DiagTransferExit_BaseMessage_CastFails_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferExit));
    FuncId result = download->diagTransferExit(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DISABLED_DiagTransferExit_BaseMessage_CastFails_SendsWrongMessageType) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferExit));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->diagTransferExit(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::WrongMessageType);
}

TEST_F(FuncDownloadTest, DiagTransferExit_NullFs_ReturnsIdle) {
    download->m_fs = nullptr;

    DiagTransferExitReq req;
    Message& msgRef = req;
    FuncId result = download->diagTransferExit(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DiagTransferExit_NullFs_SendsFileNotOpen) {
    download->m_fs = nullptr;

    DiagTransferExitReq req;
    Message& msgRef = req;
    FuncId result = download->diagTransferExit(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::FileNotOpen);
}

TEST_F(FuncDownloadTest, DiagTransferExit_FsOpen_ClosesFile_ReturnsIdle) {
    const std::string tmpPath = "/tmp/test_funcdownload_exit.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }

    download->m_fs = std::make_unique<std::fstream>(tmpPath.c_str(), std::fstream::out | std::fstream::binary);
    ASSERT_TRUE(download->m_fs != nullptr && download->m_fs->is_open());

    DiagTransferExitReq req;
    Message& msgRef = req;
    FuncId result = download->diagTransferExit(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(download->m_fs, nullptr);

    std::remove(tmpPath.c_str());
}

// --- getFileSize ---

TEST_F(FuncDownloadTest, GetFileSize_FileNotExist_ReturnsZero) {
    using namespace bosch::bsw::swupdate::com;
    g_stub_file_exists_ref() = false;

    UInt64 size = download->getFileSize("/tmp/nonexistent_file.bin");
    EXPECT_EQ(size, 0U);

    g_stub_file_exists_ref() = true;
}

// --- diagFileResume ---

TEST_F(FuncDownloadTest, DISABLED_DiagFileResume_BaseMessage_CastFails_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFileResume));
    FuncId result = download->diagFileResume(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DISABLED_DiagFileResume_BaseMessage_CastFails_SendsWrongMessageType) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFileResume));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = download->diagFileResume(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::WrongMessageType);
}

TEST_F(FuncDownloadTest, DiagFileResume_EmptyFilepath_ReturnsIdle) {
    DiagRequestFileResumeReq req;
    req.setFilepath("");
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncDownloadTest, DiagFileResume_EmptyFilepath_SendsFilePathInvalid) {
    DiagRequestFileResumeReq req;
    req.setFilepath("");
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->lastMsg->getErrCode(), ErrorCode::FilePathInvalid);
}

TEST_F(FuncDownloadTest, DiagFileResume_ReplaceMode_Success_ReturnsDataTransfer) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_replace.tmp";
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_stub_file_exists_ref() = true;
}

TEST_F(FuncDownloadTest, DiagFileResume_ReplaceMode_FileExists_DeletesAndCreates) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_replace2.tmp";
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
}

TEST_F(FuncDownloadTest, DiagFileResume_ReplaceMode_MfsAlreadyOpen_ResetsFirst) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_replace3.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }
    download->m_fs = std::make_unique<std::fstream>(tmpPath.c_str(), std::fstream::out | std::fstream::binary);

    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
}

TEST_F(FuncDownloadTest, DiagFileResume_ReplaceMode_DirNotExist_CreateDirFails_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::com;

    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = false;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath("/tmp/subdir/test_resume.tmp");
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_create_dir_ref() = true;
}

TEST_F(FuncDownloadTest, DiagFileResume_ReplaceMode_DirNotExist_CreateDirSuccess) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_dirCreate.tmp";
    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
}

TEST_F(FuncDownloadTest, DiagFileResume_ReplaceMode_InsufficientDiskSpace_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::com;

    g_stub_file_exists_ref() = false;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 0;

    DiagRequestFileResumeReq req;
    req.setFilepath("/tmp/test_resume_nospace.tmp");
    req.setFileSize(100);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    g_stub_file_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;
}

TEST_F(FuncDownloadTest, DiagFileResume_ResumeMode_Success_ReturnsDataTransfer) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_ok.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }

    g_ota_bool_overrides()["fileDownload"] = true;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(0);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_ota_bool_overrides().clear();
}

TEST_F(FuncDownloadTest, DiagFileResume_ResumeMode_ExistingFileLargerThanExpected_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_large.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs << "some existing data in file";
        ofs.flush();
    }

    g_ota_bool_overrides()["fileDownload"] = true;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(0);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_ota_bool_overrides().clear();
}

TEST_F(FuncDownloadTest, DiagFileResume_ResumeMode_InsufficientDiskSpace_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_nospace.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }

    g_ota_bool_overrides()["fileDownload"] = true;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 0;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(0);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_ota_bool_overrides().clear();
    g_stub_disk_space_ref() = 1000000000ULL;
}

TEST_F(FuncDownloadTest, DiagFileResume_ResumeMode_DirNotExist_CreateDirFails_ReturnsIdle) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_nodir.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }

    g_ota_bool_overrides()["fileDownload"] = true;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = false;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(0);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kIdle);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_ota_bool_overrides().clear();
    g_stub_dir_exists_ref() = true;
    g_stub_create_dir_ref() = true;
}

TEST_F(FuncDownloadTest, DiagFileResume_ResumeMode_DirNotExist_CreateDirSuccess) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_mkdir.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }

    g_ota_bool_overrides()["fileDownload"] = true;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = false;
    g_stub_create_dir_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(0);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_ota_bool_overrides().clear();
    g_stub_dir_exists_ref() = true;
}

TEST_F(FuncDownloadTest, DiagFileResume_ResumeMode_MfsAlreadyOpen_FlushesAndResumes) {
    using namespace bosch::bsw::swupdate::com;

    const std::string tmpPath = "/tmp/test_funcdownload_resume_flush.tmp";
    {
        std::ofstream ofs(tmpPath, std::ios::binary);
        ofs.flush();
    }

    download->m_fs = std::make_unique<std::fstream>(tmpPath.c_str(), std::fstream::out | std::fstream::binary);

    g_ota_bool_overrides()["fileDownload"] = true;
    g_stub_file_exists_ref() = true;
    g_stub_dir_exists_ref() = true;
    g_stub_disk_space_ref() = 1000000000ULL;

    DiagRequestFileResumeReq req;
    req.setFilepath(tmpPath);
    req.setFileSize(0);
    req.setDataFormat(0);

    Message& msgRef = req;
    FuncId result = download->diagFileResume(msgRef);
    EXPECT_EQ(result, FuncId::kDownload);

    download->m_fs.reset();
    std::remove(tmpPath.c_str());
    g_ota_bool_overrides().clear();
}
