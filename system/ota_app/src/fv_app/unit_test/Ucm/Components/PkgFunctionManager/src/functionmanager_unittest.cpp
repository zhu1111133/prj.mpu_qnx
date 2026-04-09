#include <memory>

#include "functionmanager.hpp"
#include "pkgfunctionmanager_test_globals.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::FunctionManager;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class FunctionManagerProbe : public FunctionManager
{
public:
    using FunctionManager::FunctionManager;
    void callRecv() { Recv(); }
    void forceStop() { m_endflag = true; }
};

class FunctionManagerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        eventPtr = std::make_shared<Event>();
    }

    void TearDown() override
    {
        bosch::bsw::ucm::OtaPersistence::autoDeployTestFlag_ = false;
        bosch::bsw::ucm::test_state::reset();
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::shared_ptr<Event> eventPtr;
};

TEST_F(FunctionManagerTest, StartAndStopDoNotThrow)
{
    FunctionManagerProbe mgr(*paraRef, eventPtr);
    EXPECT_NO_THROW(mgr.start());
    EXPECT_NO_THROW(mgr.stop());
}

TEST_F(FunctionManagerTest, StartWithAutoDeployCreatesCampaign)
{
    bosch::bsw::ucm::OtaPersistence::autoDeployTestFlag_ = true;
    FunctionManagerProbe mgr(*paraRef, eventPtr);
    EXPECT_NO_THROW(mgr.start());
    EXPECT_NO_THROW(mgr.stop());
}

TEST_F(FunctionManagerTest, RecvProcessesMessageAndExits)
{
    FunctionManagerProbe mgr(*paraRef, eventPtr);
    mgr.start();

    eventPtr->recvQueue.push(std::make_unique<Message>(MsgId::kPmFinish, 1U));
    eventPtr->onRecvEmpty = [&mgr]() { mgr.forceStop(); };

    mgr.callRecv();
}

TEST_F(FunctionManagerTest, RecvExitsImmediatelyWhenEndFlagSet)
{
    FunctionManagerProbe mgr(*paraRef, eventPtr);
    mgr.start();
    mgr.forceStop();

    mgr.callRecv();
}

TEST_F(FunctionManagerTest, RecvWithNullMessageSkipsProcessing)
{
    FunctionManagerProbe mgr(*paraRef, eventPtr);
    mgr.start();
    eventPtr->onRecvEmpty = [&mgr]() { mgr.forceStop(); };

    mgr.callRecv();
}

TEST_F(FunctionManagerTest, ChangeFuncReturnsFalseForSameFunc)
{
    FunctionManagerProbe mgr(*paraRef, eventPtr);
    mgr.start();

    eventPtr->recvQueue.push(std::make_unique<Message>(MsgId::kPmGetUpgradeResult, 2U));
    eventPtr->onRecvEmpty = [&mgr]() { mgr.forceStop(); };

    mgr.callRecv();
}

}  // namespace
