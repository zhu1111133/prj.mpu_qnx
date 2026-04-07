#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#define private public
#include "stub/stmrequester.hpp"
#undef private

#include "gtest/gtest.h"

namespace {

using namespace bosch::bsw::otaclient;
using ModeType = StmRequester::ModeType;

class StmRequesterTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
        requester = std::make_unique<StmRequester>(*paraRef, event);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
    std::unique_ptr<StmRequester> requester;
};

TEST_F(StmRequesterTest, ConstructorInitializesModeTypeWithInvalid)
{
    ASSERT_EQ(requester->m_modeType.size(), 1u);
    EXPECT_EQ(requester->m_modeType[0], ModeType::kInvalid);
}

TEST_F(StmRequesterTest, IsUpdateModeReturnsFalseInitially)
{
    EXPECT_FALSE(requester->isUpdateMode());
}

TEST_F(StmRequesterTest, IsUpdateModeReturnsTrueWhenAllUpdate)
{
    requester->m_modeType[0] = ModeType::kUpdate;
    EXPECT_TRUE(requester->isUpdateMode());
}

TEST_F(StmRequesterTest, IsNormalModeReturnsTrueWhenAllNormal)
{
    requester->m_modeType[0] = ModeType::kNormal;
    EXPECT_TRUE(requester->isNormalMode());
}

TEST_F(StmRequesterTest, IsNormalModeReturnsFalseWhenNotAllNormal)
{
    EXPECT_FALSE(requester->isNormalMode());
}

}  // namespace
