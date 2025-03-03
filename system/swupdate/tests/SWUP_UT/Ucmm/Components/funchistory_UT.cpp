

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/Ucmm/Components/funchistory_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "aratypes.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "monkey.hpp"
#include "componentParameterRef.hpp"
#include "commonconst.hpp"
#include "funchistory.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "functionmanager.hpp"
#include "message_vpm.hpp"
#include "requesterprovider.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::ucmm::ARATypes;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::per;

// Test fixture for FuncHistory class
class FuncHistoryTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        STUB;
        // Set up any necessary objects or variables
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        paraRef = new ComponentParameterRef{logger, persistence, dataMgr};

        ucmRequesterMgr = std::make_unique<UcmRequesterMgrTester>(*paraRef, std::make_unique<Event>(EventId::EventUcmRequesterMgr));
        ucmRequesterMgr->start();

        functionManager = std::make_unique<FunctionManager>(*paraRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();

        ucmmProvider = std::make_unique<UcmmProviderTester>(*paraRef, std::make_unique<Event>(EventId::EventUcmmProvider));
        ucmmProvider->start();

        funcHistory = std::make_shared<FuncHistory>(*paraRef, functionManager->getEvent());
    }

    void TearDown() override
    {
        STUB;
        functionManager->stop();
        ucmRequesterMgr->stop();
        ucmmProvider->stop();
        delete paraRef;
    }

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    Persistence::Ptr persistence{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    UcmmProviderTester::Ptr ucmmProvider{nullptr};

    std::shared_ptr<FuncHistory> funcHistory;
    UcmRequesterMgrTester::Ptr ucmRequesterMgr{nullptr};
};

TEST_F(FuncHistoryTest, vpmGetCampaignHistory_wrong_msg_type)
{
    // wrong message type
    VpmTransferVehiclePackageReq msg(1024);
    FuncId funcId = funcHistory->vpmGetCampaignHistory(msg);
    ASSERT_EQ(funcId, FuncId::kIdle);
}

TEST_F(FuncHistoryTest, vpmGetCampaignHistory)
{
    VpmGetCampaignHistoryReq msg(0, 100);
    FuncId funcId = funcHistory->vpmGetCampaignHistory(msg);
    ASSERT_EQ(funcId, FuncId::kHistory);
    ASSERT_EQ(funcHistory->m_stsId, FuncHistory::StsId::kGetHistory);
    sleep(1);
    ASSERT_TRUE(ucmRequesterMgr->recvRes);
}

TEST_F(FuncHistoryTest, pmGetHistory)
{
    ARATypes::CampaignHistoryType history;
    UcmGetHistoryRes msg(std::move(history));
    FuncId funcId = funcHistory->pmGetHistory(msg);
    ASSERT_EQ(funcId, FuncId::kIdle);
    sleep(1);
    ASSERT_TRUE(ucmmProvider->recvRes);
}

TEST_F(FuncHistoryTest, pmGetHistory_wrong_msg_type)
{
    // wrong message type
    VpmGetCampaignHistoryReq msg(0, 100);
    FuncId funcId = funcHistory->pmGetHistory(msg);
    ASSERT_EQ(funcId, FuncId::kIdle);
}

TEST_F(FuncHistoryTest, proc_valid)
{
    ARATypes::CampaignHistoryType history;
    UcmGetHistoryRes msg(std::move(history));

    funcHistory->changeSts(FuncHistory::StsId::kGetHistory);
    FuncId funcId = funcHistory->proc(msg);
    ASSERT_EQ(funcId, FuncId::kIdle);
}

TEST_F(FuncHistoryTest, proc_invalid)
{
    VpmTransferVehiclePackageReq msg(1024);
    FuncId funcId = funcHistory->proc(msg);
    ASSERT_EQ(funcId, FuncId::kError);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch