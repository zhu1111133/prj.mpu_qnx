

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

/// @file         tests/SWUP_UT/Ucmm/Components/funccampaign_UT.cpp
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
#include "funccampaign.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "functionmanager.hpp"
#include "message_vpm.hpp"
#include "requesterprovider.hpp"
#include "aratypes.hpp"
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

// Test fixture for FuncCampaign class
class FuncCampaignTest : public ::testing::Test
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

        vdaProvider = std::make_unique<VdaProviderTester>(*paraRef, std::make_unique<Event>(EventId::EventVdaProvider));
        vdaProvider->start();

        functionManager = std::make_unique<FunctionManager>(*paraRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();

        funcCampaign = std::make_shared<FuncCampaign>(*paraRef, functionManager->getEvent(), functionManager->m_pkgMgr);

        ucmRequesterMgr = std::make_unique<UcmRequesterMgrTester>(*paraRef, std::make_unique<Event>(EventId::EventUcmRequesterMgr));
        ucmRequesterMgr->start();
    }

    void TearDown() override
    {
        STUB;
        functionManager->stop();
        vdaProvider->stop();
        ucmRequesterMgr->stop();
        delete paraRef;
    }

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    Persistence::Ptr persistence{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    VdaProviderTester::Ptr vdaProvider{nullptr};
    UcmRequesterMgrTester::Ptr ucmRequesterMgr{nullptr};

    std::shared_ptr<FuncCampaign> funcCampaign;
};

TEST_F(FuncCampaignTest, buildPhase)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);
    ASSERT_EQ(phase->getPhaseId(), PhaseId::kVp);

    phase = funcCampaign->buildPhase(PhaseId::kSwp);
    ASSERT_EQ(phase->getPhaseId(), PhaseId::kSwp);

    phase = funcCampaign->buildPhase(PhaseId::kActivating);
    ASSERT_EQ(phase->getPhaseId(), PhaseId::kActivating);

    phase = funcCampaign->buildPhase(PhaseId::kFinishing);
    ASSERT_EQ(phase->getPhaseId(), PhaseId::kFinishing);

    phase = funcCampaign->buildPhase(PhaseId::kCancelling);
    ASSERT_EQ(phase->getPhaseId(), PhaseId::kCancelling);

    phase = funcCampaign->buildPhase(PhaseId::kIdle);
    ASSERT_EQ(phase, nullptr);

    phase = funcCampaign->buildPhase(PhaseId::kError);
    ASSERT_EQ(phase, nullptr);

    // test default case
    phase = funcCampaign->buildPhase(static_cast<PhaseId>(100));
    ASSERT_EQ(phase, nullptr);
}

TEST_F(FuncCampaignTest, changePhase)
{
    FuncId funcId;
    funcId = funcCampaign->changePhase(PhaseId::kVp);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_EQ(funcCampaign->m_phaseId, PhaseId::kVp);
    ASSERT_EQ(funcCampaign->m_phase->getPhaseId(), PhaseId::kVp);

    funcId = funcCampaign->changePhase(PhaseId::kSwp);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_EQ(funcCampaign->m_phaseId, PhaseId::kSwp);
    ASSERT_EQ(funcCampaign->m_phase->getPhaseId(), PhaseId::kSwp);

    funcId = funcCampaign->changePhase(PhaseId::kActivating);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_EQ(funcCampaign->m_phaseId, PhaseId::kActivating);
    ASSERT_EQ(funcCampaign->m_phase->getPhaseId(), PhaseId::kActivating);

    funcId = funcCampaign->changePhase(PhaseId::kFinishing);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_EQ(funcCampaign->m_phaseId, PhaseId::kFinishing);
    ASSERT_EQ(funcCampaign->m_phase->getPhaseId(), PhaseId::kFinishing);

    funcId = funcCampaign->changePhase(PhaseId::kCancelling);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_EQ(funcCampaign->m_phaseId, PhaseId::kCancelling);
    ASSERT_EQ(funcCampaign->m_phase->getPhaseId(), PhaseId::kCancelling);

    funcId = funcCampaign->changePhase(PhaseId::kIdle);
    ASSERT_EQ(funcId, FuncId::kIdle);
    ASSERT_EQ(funcCampaign->m_phase, nullptr);

    funcId = funcCampaign->changePhase(PhaseId::kError);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_EQ(funcCampaign->m_phase, nullptr);
}

TEST_F(FuncCampaignTest, proc)
{
    ARATypes::TransferIdType transferid{{0}};
    VpmCancelReq msg(std::move(transferid));
    FuncId funcId = funcCampaign->proc(msg);
    ASSERT_EQ(funcId, FuncId::kCampaign);
}

TEST_F(FuncCampaignTest, CampaignPhaseBase_Error)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);

    ARATypes::TransferIdType tid{{0}};
    std::unique_ptr<VpmTransferVehiclePackageRes> msgPtr = std::make_unique<VpmTransferVehiclePackageRes>(std::move(tid));
    PhaseId result = phase->Error(*msgPtr);
    ASSERT_EQ(result, PhaseId::kError);

    std::unique_ptr<VdaGetSwProcessProgressReq> msgPtr1 = std::make_unique<VdaGetSwProcessProgressReq>();
    result = phase->Error(*msgPtr1);
    ASSERT_EQ(result, PhaseId::kError);
}

TEST_F(FuncCampaignTest, CampaignPhaseBase_vdaGetSwProcessProgress)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);

    std::unique_ptr<VdaGetSwProcessProgressReq> msgPtr = std::make_unique<VdaGetSwProcessProgressReq>();
    PhaseId result = phase->vdaGetSwProcessProgress(*msgPtr);

    ASSERT_EQ(result, PhaseId::kVp);
    while (!vdaProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(vdaProvider->progress, 0xFF);
}

TEST_F(FuncCampaignTest, CampaignPhaseBase_pmGetUpgradeResult_message_error)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);

    ARATypes::UpgradeResultVectorType upgradeResults{};
    UcmGetUpgradeResultRes msg(std::move(upgradeResults));
    msg.setErrCode(swupdate::com::ErrorCode::ActivationFailed);

    PhaseId result = phase->pmGetUpgradeResult(msg);
    ASSERT_EQ(result, PhaseId::kVp);
}

TEST_F(FuncCampaignTest, CampaignPhaseBase_vpmGetCampaignHistory)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);

    VpmGetCampaignHistoryReq msg{0, 0};
    PhaseId result = phase->vpmGetCampaignHistory(msg);
    sleep(1);
    ASSERT_TRUE(ucmRequesterMgr->recvRes);
    ASSERT_EQ(result, PhaseId::kVp);
}

TEST_F(FuncCampaignTest, CampaignPhaseBase_vpmGetCampaignHistory_wrong_msg_type)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);

    ARATypes::UpgradeResultVectorType upgradeResults{};
    UcmGetUpgradeResultRes msg(std::move(upgradeResults));
    PhaseId result = phase->vpmGetCampaignHistory(msg);
    ASSERT_EQ(result, PhaseId::kVp);
}

TEST_F(FuncCampaignTest, CampaignPhaseBase_pmGetCampaignHistory_wrong_msg_type)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);

    // wrong message type
    VpmGetCampaignHistoryReq msg{0, 0};
    PhaseId result = phase->pmGetCampaignHistory(msg);
    ASSERT_EQ(result, PhaseId::kVp);
}

TEST_F(FuncCampaignTest, CampaignPhaseBase_pmGetCampaignHistory_message_error)
{
    CampaignPhaseBase::Ptr phase{nullptr};

    phase = funcCampaign->buildPhase(PhaseId::kVp);

    VpmGetCampaignHistoryReq msg{0, 0};
    msg.setErrCode(swupdate::com::ErrorCode::ActivationFailed);
    PhaseId result = phase->pmGetCampaignHistory(msg);
    ASSERT_EQ(result, PhaseId::kVp);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
