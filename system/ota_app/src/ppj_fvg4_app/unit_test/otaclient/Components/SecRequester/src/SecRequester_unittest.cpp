#include "gtest/gtest.h"
#include "stub/SecRequester.hpp"

namespace {

using namespace bosch::bsw::otaclient;

class SecRequesterTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
        requester = std::make_unique<SecRequester>(*paraRef, event);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
    std::unique_ptr<SecRequester> requester;
};

TEST_F(SecRequesterTest, ConstructionDoesNotCrash)
{
    EXPECT_NE(requester, nullptr);
}

TEST_F(SecRequesterTest, StartAndStopLifecycle)
{
    requester->start();
    requester->stop();
}

}  // namespace
