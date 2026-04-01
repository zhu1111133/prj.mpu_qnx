#include <string>
#include <memory>
#include <vector>
#include <sstream>

#define private public
#define protected public

#include "funcsync.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class FuncSyncTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        sync = std::make_unique<FuncSync>(*paraRef, *event);
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    std::unique_ptr<FuncSync> sync;
};

TEST_F(FuncSyncTest, Constructor_SetsFuncId) {
    EXPECT_EQ(sync->getFuncId(), FuncId::kSync);
}

TEST_F(FuncSyncTest, Proc_UnknownMsg_CallsError) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferData));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = sync->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncSyncTest, Proc_UcmmReset_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmReset));
    FuncId result = sync->proc(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncSyncTest, DaGetInfo_ValidMsg_ReturnsSync) {
    DaGetInfoReq req(0x1234);
    req.setSeqId(42);
    Message& msg = req;
    FuncId result = sync->daGetInfo(msg);
    EXPECT_EQ(result, FuncId::kSync);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(FuncSyncTest, DaGetInfo_InvalidMsg_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    FuncId result = sync->daGetInfo(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_ValidChainA) {
    FuncGetActiveBootChainRes res("A");
    res.setSeqId(42);
    sync->setSeqIdDidKey(42, 0x1234);
    Message& msg = res;
    FuncId result = sync->getActiveBootChainRes(msg);
    EXPECT_EQ(result, FuncId::kSync);
}

TEST_F(FuncSyncTest, GetVariantInfoRes_ValidMsg_ReturnsIdle) {
    FuncGetVariantInfoRes res;
    res.setSeqId(10);
    Message& msg = res;
    FuncId result = sync->getVariantInfoRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncSyncTest, GetVariantInfoRes_Error_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo), ErrorCode::RequestToVariantFailed);
    msg.setSeqId(10);
    FuncId result = sync->getVariantInfoRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncSyncTest, SetGetSeqIdDidKey) {
    sync->setSeqIdDidKey(1, 0xABCD);
    UInt16 key = sync->getSeqIdDidKey(1);
    EXPECT_EQ(key, 0xABCD);
    UInt16 missing = sync->getSeqIdDidKey(999);
    EXPECT_EQ(missing, DID_INVALID_DID);
}
