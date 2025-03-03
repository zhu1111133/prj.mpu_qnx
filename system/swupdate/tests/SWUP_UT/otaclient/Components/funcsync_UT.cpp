/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/otaclient/Components/funcsync_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <cstring>
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "message_security.hpp"
#include "message_ucmm.hpp"
#include "commonconst.hpp"
#include "upgradehistory.hpp"
#include "funcsync.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
//#include "ucmmrequester.hpp"
#include "jsonpersistence.hpp"
#include "message_da.hpp"
#include "otaclient_const.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;

class BootChainTester : public EventService
{
public:
    using Ptr = std::unique_ptr<BootChainTester>;

    BootChainTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetActiveBootChain,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class DaTester : public EventService
{
public:
    using Ptr = std::unique_ptr<DaTester>;

    DaTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kDaGetActiveBootChain,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
        registerEventCallback(MsgId::kDaGetInfo,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class VariantTester : public EventService
{
public:
    using Ptr = std::unique_ptr<VariantTester>;

    VariantTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetVariantInfo,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class FuncSync_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;

        bootChainTester->stop();
        bootChainTester.reset();

        daTester->stop();
        daTester.reset();

        variantTester->stop();
        variantTester.reset();

        delete parameterRef;
        parameterRef = nullptr;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ota.db"));
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};
        PkgMgr::Ptr pkgMgr = std::make_shared<PkgMgr>(*parameterRef);

        bootChainTester = std::make_unique<BootChainTester>(*parameterRef, std::make_unique<Event>(EventId::EventBootChainProvider));
        bootChainTester->start();

        daTester = std::make_unique<DaTester>(*parameterRef, std::make_unique<Event>(EventId::EventDaProvider));
        daTester->start();

        variantTester = std::make_unique<VariantTester>(*parameterRef, std::make_unique<Event>(EventId::EventVariantRequester));
        variantTester->start();

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        funcsync = std::make_unique<FuncSync>(*parameterRef, eventPtr->m_event);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
    FuncSync::Ptr funcsync{nullptr};
    BootChainTester::Ptr bootChainTester{nullptr};
    DaTester::Ptr daTester{nullptr};
    VariantTester::Ptr variantTester{nullptr};
    EventService::Ptr eventPtr{nullptr};
};

TEST_F(FuncSync_Test, proc)
{
    auto msgPtr = std::make_unique<DaGetInfoReq>(DID_BOOT_SOFTWARE_IDENTIFIER);
    FuncId funcId = funcsync->proc(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kSync);

    auto msgPtr_1 = std::make_unique<FuncStartRevertingReq>();
    funcId = funcsync->proc(*msgPtr_1);
    EXPECT_EQ(funcId, FuncId::kError);
}

TEST_F(FuncSync_Test, daGetInfo)
{
    auto msgPtr = std::make_unique<DaGetInfoReq>(DID_BOOT_SOFTWARE_IDENTIFIER);
    FuncId funcId = funcsync->daGetInfo(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kSync);
    sleep(1);
    ASSERT_TRUE(bootChainTester->m_recRes);
}

TEST_F(FuncSync_Test, daGetInfo_wrong_msg_type)
{
    auto msgPtr = std::make_unique<FuncGetActiveBootChainReq>();
    FuncId funcId = funcsync->daGetInfo(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kIdle);
    sleep(1);
    ASSERT_FALSE(bootChainTester->m_recRes);
}

TEST_F(FuncSync_Test, getActiveBootChainRes_A)
{
    OtaPersistence::setPackageHashA(persistence, "AAAAAA");
    auto msgPtr = std::make_unique<FuncGetActiveBootChainRes>("A");
    const SeqId id = funcsync->m_event.setMsgId(*msgPtr.get());
    funcsync->setSeqIdDidKey(id, DID_BOOT_SOFTWARE_IDENTIFIER);
    FuncId funcId = funcsync->getActiveBootChainRes(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kSync);
    EXPECT_EQ(funcsync->m_hash, "AAAAAA");
    sleep(1);
    ASSERT_TRUE(variantTester->m_recRes);
}

TEST_F(FuncSync_Test, getActiveBootChainRes_B)
{
    OtaPersistence::setPackageHashB(persistence, "BBBBBB");
    auto msgPtr = std::make_unique<FuncGetActiveBootChainRes>("B");
    const SeqId id = funcsync->m_event.setMsgId(*msgPtr.get());
    funcsync->setSeqIdDidKey(id, DID_BOOT_SOFTWARE_IDENTIFIER);
    FuncId funcId = funcsync->getActiveBootChainRes(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kSync);
    EXPECT_EQ(funcsync->m_hash, "BBBBBB");
    sleep(1);
    ASSERT_TRUE(variantTester->m_recRes);
}

TEST_F(FuncSync_Test, getActiveBootChainRes_wrong_msg_type)
{
    auto msgPtr = std::make_unique<FuncGetActiveBootChainReq>();
    const SeqId id = funcsync->m_event.setMsgId(*msgPtr.get());
    funcsync->setSeqIdDidKey(id, DID_BOOT_SOFTWARE_IDENTIFIER);
    FuncId funcId = funcsync->getActiveBootChainRes(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kSync);
    EXPECT_NE(funcsync->m_hash, "BBBBBB");
    sleep(1);
    ASSERT_FALSE(variantTester->m_recRes);
}

TEST_F(FuncSync_Test, getVariantInfoRes)
{
    auto msgPtr = std::make_unique<FuncGetVariantInfoRes>(DID_BOOT_SOFTWARE_IDENTIFIER, "00.00.01", "1.1.0", "boot_1.1", "serial_1.1", "spare_0.0.1", "bosch", "partnumber", "aabbccdd");
    FuncId funcId = funcsync->getVariantInfoRes(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kIdle);
    sleep(1);
    ASSERT_TRUE(daTester->m_recRes);
}

TEST_F(FuncSync_Test, getVariantInfoRes_wrong_msg_type)
{
    // for ut 100% coverage
    // wrong message type
    SecurityLifeCycleRes msg{true};
    funcsync->getVariantInfoRes(msg);
}

TEST_F(FuncSync_Test, getVariantInfoRes_error_msg)
{
    // for ut 100% coverage
    auto msgPtr = std::make_unique<FuncGetVariantInfoRes>(DID_BOOT_SOFTWARE_IDENTIFIER, "00.00.01", "1.1.0", "boot_1.1", "serial_1.1", "spare_0.0.1", "bosch", "partnumber", "aabbccdd");
    msgPtr->setErrCode(ErrorCode::InsufficientMemory);
    funcsync->getVariantInfoRes(*msgPtr);
    sleep(1);
    ASSERT_TRUE(daTester->m_recRes);
}

TEST_F(FuncSync_Test, ucmmReset)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcsync->ucmmReset(*msgPtr);
}

TEST_F(FuncSync_Test, setSeqIdDidKey)
{
    funcsync->setSeqIdDidKey(0, 10);
    funcsync->setSeqIdDidKey(1, 11);
    funcsync->setSeqIdDidKey(2, 12);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap.size(), 3);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap[0], 10);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap[1], 11);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap[2], 12);
}

TEST_F(FuncSync_Test, getSeqIdDidKey)
{
    funcsync->setSeqIdDidKey(100, 1);
    funcsync->setSeqIdDidKey(101, 2);
    funcsync->setSeqIdDidKey(102, 3);

    UInt16 didKey = funcsync->getSeqIdDidKey(100);
    ASSERT_EQ(didKey, 1);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap.size(), 2);

    didKey = funcsync->getSeqIdDidKey(101);
    ASSERT_EQ(didKey, 2);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap.size(), 1);

    didKey = funcsync->getSeqIdDidKey(1000);
    ASSERT_EQ(didKey, DID_INVALID_DID);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap.size(), 1);

    didKey = funcsync->getSeqIdDidKey(102);
    ASSERT_EQ(didKey, 3);
    ASSERT_EQ(funcsync->m_seqIdDidKeyMap.size(), 0);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch