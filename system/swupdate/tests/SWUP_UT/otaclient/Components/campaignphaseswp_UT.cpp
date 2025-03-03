/// ==============================================================================

/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/otaclient/campaignphaseactivate_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       ULU4sgh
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
#include "errorcode.hpp"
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
#include "campaignphaseswp.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
#include "pkgInfoTar.hpp"
#include "jsonpersistence.hpp"
#include <fstream>
#include <future>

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

class CampaignPhaseswp_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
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
        parameterRefPtr = new ComponentParameterRef(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*parameterRefPtr);

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        camPswp = std::make_unique<CampaignPhaseSwp>(*parameterRefPtr, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    CampaignPhaseSwp::Ptr camPswp{nullptr};
    EventService::Ptr eventPtr{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    ComponentParameterRef* parameterRefPtr{nullptr};
};

TEST_F(CampaignPhaseswp_Test, transferSoftwarePackageDataReq)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPswp->transferSoftwarePackageDataReq(*msgPtr);

    auto msgPtr_1 = std::make_unique<UcmmSoftwarePackageTransferReq>("unit_test_path");
    camPswp->transferSoftwarePackageDataReq(*msgPtr_1);

    String testPackagePath = "unit_test_path";
    PkgInfo::Ptr pkgInfo;
    pkgInfo = std::make_shared<PkgInfoTar>(*parameterRefPtr, testPackagePath);
    pkgMgr->m_pkgInfoMap.clear();
    pkgMgr->m_vehiclePackageName = testPackagePath;
    pkgMgr->m_pkgInfoMap.insert(std::make_pair(testPackagePath, pkgInfo));
    camPswp->transferSoftwarePackageDataReq(*msgPtr_1);
}

TEST_F(CampaignPhaseswp_Test, transferSoftwarePackageDataRes)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    msgPtr->m_errFlag = true;
    camPswp->transferSoftwarePackageDataRes(*msgPtr);
    msgPtr->m_errFlag = false;
    camPswp->transferSoftwarePackageDataRes(*msgPtr);

    String testPackagePath = "unit_test_path";
    PkgInfo::Ptr pkgInfo;
    pkgInfo = std::make_shared<PkgInfoTar>(*parameterRefPtr, testPackagePath);

    auto msgPtr_1 = std::make_unique<FuncTransferSoftwarePackageDataRes>(pkgInfo);
    msgPtr_1->m_errFlag = false;
    camPswp->transferSoftwarePackageDataRes(*msgPtr_1);

    auto MsgPtr_2 = std::make_unique<FuncTransferSoftwarePackageDataRes>(nullptr);
    msgPtr_1->m_errFlag = false;
    camPswp->transferSoftwarePackageDataRes(*MsgPtr_2);
}

TEST_F(CampaignPhaseswp_Test, startUpdating)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPswp->startUpdating(*msgPtr);
}

#if 0
TEST_F(CampaignPhaseswp_Test, updateFailed)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPswp->updateFailed(*msgPtr);
}
#endif

TEST_F(CampaignPhaseswp_Test, proc)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPswp->proc(*msgPtr);

    camPswp->m_stsId = CampaignPhaseSwp::StsId::kWorking;
    auto msgPtr_1 = std::make_unique<UcmmStartUpdatingReq>();
    camPswp->proc(*msgPtr_1);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch