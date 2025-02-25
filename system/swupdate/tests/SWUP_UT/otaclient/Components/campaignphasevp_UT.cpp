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
#include "campaignphasevp.hpp"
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

class CampaignPhaseVp_Test : public ::testing::Test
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
        camPvp = std::make_unique<CampaignPhaseVp>(*parameterRefPtr, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    CampaignPhaseVp::Ptr camPvp{nullptr};
    EventService::Ptr eventPtr{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    ComponentParameterRef* parameterRefPtr{nullptr};
};

TEST_F(CampaignPhaseVp_Test, transferVehiclePackageDataReq)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPvp->transferVehiclePackageDataReq(*msgPtr);

    String testPackagePath = "unit_test_path";
    PkgInfo::Ptr pkgInfo;
    pkgInfo = std::make_shared<PkgInfoTar>(*parameterRefPtr, testPackagePath);
    pkgMgr->m_pkgInfoMap.clear();
    pkgMgr->m_vehiclePackageName = testPackagePath;
    pkgMgr->m_pkgInfoMap.insert(std::make_pair(testPackagePath, pkgInfo));
    camPvp->transferVehiclePackageDataReq(*msgPtr);
}

TEST_F(CampaignPhaseVp_Test, transferVehiclePackageRes)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPvp->transferVehiclePackageRes(*msgPtr);

    msgPtr->m_errFlag = true;
    msgPtr->m_result = bosch::bsw::swupdate::com::ErrorCode::PackageInconsistent;
    camPvp->transferVehiclePackageRes(*msgPtr);
}

TEST_F(CampaignPhaseVp_Test, transferVehiclePackageDataRes)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPvp->transferVehiclePackageDataRes(*msgPtr);

    msgPtr->m_errFlag = true;
    msgPtr->m_result = bosch::bsw::swupdate::com::ErrorCode::PackageInconsistent;
    camPvp->transferVehiclePackageDataRes(*msgPtr);
}

TEST_F(CampaignPhaseVp_Test, proc)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camPvp->proc(*msgPtr);
}

void ExtractPackDummy(String path)
{
    if (path.empty()) {
        return;
    }

    String filepath = path + "/extract_package_dummy";

    std::ofstream file(filepath.c_str(), std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Failed to open the file." << std::endl;
        return;
    }

    const int fileSize = 100;
    char data[fileSize] = {0};

    for (int i = 0; i < fileSize; i += 10) {
        file.write(data + i, 10);
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    file.flush();  // 确保数据被写入文件
    file.close();
}

TEST_F(CampaignPhaseVp_Test, startVehiclePackageReq)
{
    std::remove("/tmp/update/bsw/extract_package_dummy");
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    String testPackagePath = "/tmp/update/bsw";
    PkgInfo::Ptr pkgInfo;
    pkgInfo = std::make_shared<PkgInfoTar>(*parameterRefPtr, testPackagePath);
    pkgMgr->m_pkgInfoMap.clear();
    // pkgMgr->m_vehiclePackageName = testPackagePath;
    pkgMgr->m_swpkgTotalSize = 100;
    pkgMgr->m_packageWorkDir = "/tmp/update/bsw";
    pkgMgr->m_pkgInfoMap.insert(std::make_pair(testPackagePath, pkgInfo));
    ExtractPackDummy(pkgMgr->m_packageWorkDir);

    camPvp->startVehiclePackageReq(*msgPtr);

    std::this_thread::sleep_for(std::chrono::seconds(5));
}

TEST_F(CampaignPhaseVp_Test, startVehiclePackageReq_1)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    String testPackagePath = "/tmp/update/bsw";
    PkgInfo::Ptr pkgInfo;
    pkgInfo = std::make_shared<PkgInfoTar>(*parameterRefPtr, testPackagePath);
    pkgMgr->m_pkgInfoMap.clear();
    // pkgMgr->m_vehiclePackageName = testPackagePath;
    pkgMgr->m_swpkgTotalSize = 100;
    pkgMgr->m_packageWorkDir = "/tmp/update/bsw";
    pkgMgr->m_pkgInfoMap.insert(std::make_pair(testPackagePath, pkgInfo));
    pkgMgr->m_parsed = true;
    camPvp->startVehiclePackageReq(*msgPtr);
    std::this_thread::sleep_for(std::chrono::seconds(5));
}
}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch