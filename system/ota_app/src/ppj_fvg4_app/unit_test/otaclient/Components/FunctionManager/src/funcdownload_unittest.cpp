#include <string>
#include <memory>
#include <fstream>
#include <vector>
#include <sstream>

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
