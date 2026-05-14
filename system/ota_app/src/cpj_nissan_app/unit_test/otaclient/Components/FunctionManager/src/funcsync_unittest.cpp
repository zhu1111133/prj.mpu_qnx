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
    void TearDown() override {
        g_ota_reset_overrides();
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

TEST_F(FuncSyncTest, Proc_KnownMsgId_CallsHandler) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmReset));
    FuncId result = sync->proc(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncSyncTest, Proc_UnknownMsgId_CallsErrorHandler) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferData));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = sync->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

TEST_F(FuncSyncTest, DaGetInfo_ValidReq_SetsSeqIdDidKey_CallsGetActiveBootChain) {
    DaGetInfoReq req(0x1234);
    req.setSeqId(42);
    Message& msg = req;
    FuncId result = sync->daGetInfo(msg);
    EXPECT_EQ(result, FuncId::kSync);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents[0].eventId, EventId::EventBootChainProvider);
}

TEST_F(FuncSyncTest, DaGetInfo_InvalidMsg_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    FuncId result = sync->daGetInfo(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_NullCast_LogsError_ReturnsFuncId) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetActiveBootChain));
    FuncId result = sync->getActiveBootChainRes(msg);
    EXPECT_EQ(result, FuncId::kSync);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_ChainA_UsesHashA) {
    g_ota_str_overrides()["packageHashA"] = "AAAA1111";
    FuncGetActiveBootChainRes res("A");
    res.setSeqId(42);
    sync->setSeqIdDidKey(42, 0xF189);
    Message& msg = res;
    FuncId result = sync->getActiveBootChainRes(msg);
    EXPECT_EQ(sync->m_hash, "AAAA1111");
    EXPECT_EQ(result, FuncId::kSync);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents[0].eventId, EventId::EventVariantRequester);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_ChainB_UsesHashB) {
    g_ota_str_overrides()["packageHashB"] = "BBBB2222";
    FuncGetActiveBootChainRes res("B");
    res.setSeqId(50);
    sync->setSeqIdDidKey(50, 0xF187);
    Message& msg = res;
    FuncId result = sync->getActiveBootChainRes(msg);
    EXPECT_EQ(sync->m_hash, "BBBB2222");
    EXPECT_EQ(result, FuncId::kSync);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_EmptyHash_SetsDefault) {
    FuncGetActiveBootChainRes res("A");
    res.setSeqId(10);
    sync->setSeqIdDidKey(10, 0xF189);
    Message& msg = res;
    FuncId result = sync->getActiveBootChainRes(msg);
    EXPECT_EQ(sync->m_hash, "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
    EXPECT_EQ(result, FuncId::kSync);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_ValidDidKey_CallsGetVariantInfo) {
    g_ota_str_overrides()["packageHashA"] = "HASH";
    FuncGetActiveBootChainRes res("A");
    res.setSeqId(42);
    sync->setSeqIdDidKey(42, 0xF189);
    Message& msg = res;
    sync->getActiveBootChainRes(msg);
    bool found = false;
    for (const auto& e : event->sentEvents) {
        if (e.eventId == EventId::EventVariantRequester) found = true;
    }
    EXPECT_TRUE(found);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_InvalidDidKey_SendsError_ReturnsIdle) {
    g_ota_str_overrides()["packageHashA"] = "HASH";
    FuncGetActiveBootChainRes res("A");
    res.setSeqId(99);
    Message& msg = res;
    FuncId result = sync->getActiveBootChainRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    bool foundDa = false;
    for (const auto& e : event->sentEvents) {
        if (e.eventId == EventId::EventDaProvider) foundDa = true;
    }
    EXPECT_TRUE(foundDa);
}

TEST_F(FuncSyncTest, GetVariantInfoRes_Success_ValidCast_SendsDaGetInfoRes) {
    FuncGetVariantInfoRes res;
    res.setSeqId(10);
    Message& msg = res;
    FuncId result = sync->getVariantInfoRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    bool foundDa = false;
    for (const auto& e : event->sentEvents) {
        if (e.eventId == EventId::EventDaProvider) foundDa = true;
    }
    EXPECT_TRUE(foundDa);
}

TEST_F(FuncSyncTest, GetVariantInfoRes_Success_NullCast_LogsWarning) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo));
    FuncId result = sync->getVariantInfoRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(FuncSyncTest, GetVariantInfoRes_Error_SendsError_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo), ErrorCode::RequestToVariantFailed);
    msg.setSeqId(10);
    FuncId result = sync->getVariantInfoRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents[0].eventId, EventId::EventDaProvider);
}

TEST_F(FuncSyncTest, UcmmReset_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmReset));
    FuncId result = sync->ucmmReset(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncSyncTest, SetSeqIdDidKey_GetSeqIdDidKey_Found) {
    sync->setSeqIdDidKey(1, 0xABCD);
    UInt16 key = sync->getSeqIdDidKey(1);
    EXPECT_EQ(key, 0xABCD);
}

TEST_F(FuncSyncTest, GetSeqIdDidKey_NotFound_ReturnsInvalidDid) {
    UInt16 missing = sync->getSeqIdDidKey(999);
    EXPECT_EQ(missing, DID_INVALID_DID);
}

TEST_F(FuncSyncTest, SetSeqIdDidKey_ErasesAfterGet) {
    sync->setSeqIdDidKey(5, 0x1234);
    UInt16 key = sync->getSeqIdDidKey(5);
    EXPECT_EQ(key, 0x1234);
    UInt16 again = sync->getSeqIdDidKey(5);
    EXPECT_EQ(again, DID_INVALID_DID);
}

TEST_F(FuncSyncTest, Proc_DaGetInfo_RoutesThroughFuncMap) {
    DaGetInfoReq req(0xF189);
    req.setSeqId(7);
    req.setSrcId(EventId::EventDaProvider);
    Message& msg = req;
    FuncId result = sync->proc(msg);
    EXPECT_EQ(result, FuncId::kSync);
}

TEST_F(FuncSyncTest, GetActiveBootChainRes_ChainB_EmptyHash_SetsDefault) {
    FuncGetActiveBootChainRes res("B");
    res.setSeqId(20);
    sync->setSeqIdDidKey(20, 0xF189);
    Message& msg = res;
    sync->getActiveBootChainRes(msg);
    EXPECT_EQ(sync->m_hash, "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
}
