#include <string>
#include <memory>
#include <vector>
#include <sstream>

#define private public
#define protected public

#include "funcidle.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class FuncIdleTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        idle = std::make_unique<FuncIdle>(*paraRef, *event, pkgMgr);
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncIdle> idle;
};

TEST_F(FuncIdleTest, Constructor_DefaultState) {
    EXPECT_EQ(idle->getFuncId(), FuncId::kIdle);
}

TEST_F(FuncIdleTest, Proc_Error_ReturnsError) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = idle->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncIdleTest, Proc_UnknownMsg_ReturnsError) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartUpdating));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = idle->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncIdleTest, DiagVerifyCheck_ReturnsCampaign) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagVerifyCheck));
    FuncId result = idle->diagVerifyCheck(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, DaGetInfo_ReturnsSync) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    FuncId result = idle->daGetInfo(msg);
    EXPECT_EQ(result, FuncId::kSync);
}

TEST_F(FuncIdleTest, UcmmReset_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmReset));
    FuncId result = idle->ucmmReset(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DiagRequestFile_ReturnsDownload) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFile));
    FuncId result = idle->diagRequestFile(msg);
    EXPECT_EQ(result, FuncId::kDownload);
}

TEST_F(FuncIdleTest, DiagRequestFileResume_ReturnsDownload) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFileResume));
    FuncId result = idle->diagRequestFileResume(msg);
    EXPECT_EQ(result, FuncId::kDownload);
}

TEST_F(FuncIdleTest, DiagRequestDownload_ReturnsDownload) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestDownload));
    FuncId result = idle->diagRequestDownload(msg);
    EXPECT_EQ(result, FuncId::kDownload);
}

TEST_F(FuncIdleTest, ClearDtcRes_AutoResetEnabled) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncClearDTC));
    FuncId result = idle->clearDtcRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}
