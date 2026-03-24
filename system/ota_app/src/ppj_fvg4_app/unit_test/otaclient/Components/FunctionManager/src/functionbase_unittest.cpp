#include <string>
#include <memory>
#include <vector>
#include <sstream>

#define private public
#define protected public

#include "functionbase.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class TestFunction : public FunctionBase {
public:
    using FunctionBase::FunctionBase;
    FuncId proc(Message&) override { return FuncId::kIdle; }
};

class FunctionBaseTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        func = std::make_unique<TestFunction>(*paraRef, FuncId::kIdle, *event);
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    std::unique_ptr<TestFunction> func;
};

TEST_F(FunctionBaseTest, Constructor_SetsFuncId) {
    EXPECT_EQ(func->m_funcId, FuncId::kIdle);
}

TEST_F(FunctionBaseTest, GetFuncId_ReturnsCorrectId) {
    EXPECT_EQ(func->getFuncId(), FuncId::kIdle);
}

TEST_F(FunctionBaseTest, Error_WithPrcReq_SendsResponse) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = func->Error(msg);
    EXPECT_EQ(result, FuncId::kError);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(FunctionBaseTest, Error_WithNonPrcReq_DoesNotSend) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = func->Error(msg);
    EXPECT_EQ(result, FuncId::kError);
    EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(FunctionBaseTest, Error_ReturnsKError) {
    Message msg;
    EXPECT_EQ(func->Error(msg), FuncId::kError);
}

TEST_F(FunctionBaseTest, NotifyProgress_SendsEvents) {
    dataMgr->setUpgradeResult(UpgradeResultType::kInstalling);
    func->notifyProgress();
    EXPECT_GE(event->sentEvents.size(), 2u);
}
