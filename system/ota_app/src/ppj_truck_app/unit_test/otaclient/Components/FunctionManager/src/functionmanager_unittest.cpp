#include <string>
#include <memory>
#include <vector>
#include <sstream>

#define private public
#define protected public

#include "functionmanager.hpp"
#include "funcidle.hpp"
#include "funcsync.hpp"
#include "funccampaign.hpp"
#include "funcdownload.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class FunctionManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        auto eventPtr = std::make_shared<StubEvent>();
        eventRaw = eventPtr.get();
        fm = std::make_unique<FunctionManager>(*paraRef, eventPtr);
    }
    void TearDown() override {
        g_ota_reset_overrides();
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    StubEvent* eventRaw;
    std::unique_ptr<FunctionManager> fm;
};

TEST_F(FunctionManagerTest, Constructor_InitialState) {
    EXPECT_EQ(fm->m_funcId, FuncId::kinit);
    EXPECT_EQ(fm->m_currentFunction, nullptr);
    EXPECT_NE(fm->m_pkgMgr, nullptr);
}

TEST_F(FunctionManagerTest, Start_ChangesFuncToIdle) {
    fm->start();
    EXPECT_EQ(fm->m_funcId, FuncId::kIdle);
    EXPECT_NE(fm->m_currentFunction, nullptr);
}

TEST_F(FunctionManagerTest, Stop_CallsEventServiceStop) {
    fm->start();
    EXPECT_NO_THROW(fm->stop());
}

TEST_F(FunctionManagerTest, Recv_ProcessesMessage_ThenExitsOnNullptr) {
    fm->start();

    auto msg = std::make_unique<Message>(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg->setSrcId(EventId::EventDaProvider);
    eventRaw->recvQueue.push_back(std::move(msg));
    eventRaw->endFlagPtr = &fm->m_endflag;

    fm->Recv();

    EXPECT_TRUE(fm->m_endflag);
}

TEST_F(FunctionManagerTest, Recv_NullMessage_SetsEndFlag) {
    fm->start();
    eventRaw->endFlagPtr = &fm->m_endflag;

    fm->Recv();

    EXPECT_TRUE(fm->m_endflag);
}

TEST_F(FunctionManagerTest, Recv_ChangeFuncAndProcess) {
    fm->start();
    auto msg = std::make_unique<Message>(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    eventRaw->recvQueue.push_back(std::move(msg));
    eventRaw->endFlagPtr = &fm->m_endflag;

    fm->Recv();

    EXPECT_TRUE(fm->m_endflag);
}

TEST_F(FunctionManagerTest, BuildFunc_Idle_ReturnsFuncIdle) {
    auto func = fm->buildFunc(FuncId::kIdle);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->getFuncId(), FuncId::kIdle);
}

TEST_F(FunctionManagerTest, BuildFunc_Sync_ReturnsFuncSync) {
    auto func = fm->buildFunc(FuncId::kSync);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->getFuncId(), FuncId::kSync);
}

TEST_F(FunctionManagerTest, BuildFunc_Campaign_ReturnsFuncCampaign) {
    auto func = fm->buildFunc(FuncId::kCampaign);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->getFuncId(), FuncId::kCampaign);
}

TEST_F(FunctionManagerTest, BuildFunc_Download_ReturnsFuncDownload) {
    auto func = fm->buildFunc(FuncId::kDownload);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->getFuncId(), FuncId::kDownload);
}

TEST_F(FunctionManagerTest, BuildFunc_Error_ReturnsFuncIdle) {
    auto func = fm->buildFunc(FuncId::kError);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->getFuncId(), FuncId::kIdle);
}

TEST_F(FunctionManagerTest, BuildFunc_Init_ReturnsFuncIdle) {
    auto func = fm->buildFunc(FuncId::kinit);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->getFuncId(), FuncId::kIdle);
}

TEST_F(FunctionManagerTest, ChangeFunc_SameFunc_ReturnsFalse) {
    fm->start();
    bool changed = fm->changeFunc(FuncId::kIdle);
    EXPECT_FALSE(changed);
}

TEST_F(FunctionManagerTest, ChangeFunc_DifferentFunc_ReturnsTrue) {
    fm->start();
    bool changed = fm->changeFunc(FuncId::kSync);
    EXPECT_TRUE(changed);
    EXPECT_EQ(fm->m_funcId, FuncId::kSync);
    EXPECT_NE(fm->m_currentFunction, nullptr);
}

TEST_F(FunctionManagerTest, ChangeFunc_KError_ReturnsFalse) {
    fm->start();
    bool changed = fm->changeFunc(FuncId::kError);
    EXPECT_FALSE(changed);
    EXPECT_EQ(fm->m_funcId, FuncId::kIdle);
}
