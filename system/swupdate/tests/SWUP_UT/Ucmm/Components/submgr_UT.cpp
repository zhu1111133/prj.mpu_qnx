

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

/// @file         tests/SWUP_UT/Ucmm/Components/submgr_UT.cpp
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
#include "submgr.hpp"
#include "persistence.hpp"
#include "vehicle_package_manifest_types.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::ucmm::mnf_parser;
using namespace bosch::bsw::swupdate::per;

class SubMgr_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
        dataMgr.reset();
        logger.reset();
        subMgr.reset();
        persistence.reset();
        delete parameterRef;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        dataMgr = std::make_shared<DataMgr>(logger);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};
        subMgr = std::make_shared<SubMgr>(*parameterRef);
    }
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    std::shared_ptr<SubMgr> subMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
};

TEST_F(SubMgr_Test, RegSubTest)
{
    std::string testName = "TestSub";
    subMgr->regSub(testName);

    UcmSubList subList = subMgr->getSubList();

    ASSERT_TRUE(std::find(subList.begin(), subList.end(), testName) != subList.end());
}

TEST_F(SubMgr_Test, SetAndGetStateTest)
{
    std::string testName = "TestSub";
    subMgr->regSub(testName);

    ARATypes::PackageManagerStatusType testState = ARATypes::PackageManagerStatusType::kReady;
    subMgr->setState(testName, testState);

    ARATypes::PackageManagerStatusType retrievedState = subMgr->getState(testName);

    ASSERT_EQ(testState, retrievedState);

    retrievedState = subMgr->getState("notExist");
    ASSERT_EQ(retrievedState, ARATypes::PackageManagerStatusType::kIdle);
}

TEST_F(SubMgr_Test, setState_count_zero)
{
    // for ut C1 report 100%
    std::string testName = "TestSub";

    ARATypes::PackageManagerStatusType testState = ARATypes::PackageManagerStatusType::kReady;
    subMgr->setState(testName, testState);
}

TEST_F(SubMgr_Test, UnregSubTest)
{
    std::string testName = "TestSub";
    subMgr->regSub(testName);

    subMgr->unregSub(testName);

    UcmSubList subList = subMgr->getSubList();

    ASSERT_TRUE(std::find(subList.begin(), subList.end(), testName) == subList.end());
}

TEST_F(SubMgr_Test, StoreAndGetSwpsInfoTest)
{
    ARATypes::SwPackageInfoVectorType testSwpsInfo;
    ARATypes::SwPackageInfoType swpsInfo1;

    testSwpsInfo.push_back(swpsInfo1);

    ARATypes::SwPackageInfoType swpsInfo2;

    testSwpsInfo.push_back(swpsInfo2);

    subMgr->storeSwpsInfo(testSwpsInfo);

    UcmSwpInfoList& retrievedSwpsInfoList = subMgr->getSwpsInfoList();

    ASSERT_EQ(testSwpsInfo.size(), retrievedSwpsInfoList.size());
}

TEST_F(SubMgr_Test, ClearSwpsInfoTest)
{
    ARATypes::SwPackageInfoVectorType testSwpsInfo;
    ARATypes::SwPackageInfoType swpsInfo1;
    testSwpsInfo.push_back(swpsInfo1);

    ARATypes::SwPackageInfoType swpsInfo2;
    testSwpsInfo.push_back(swpsInfo2);

    subMgr->storeSwpsInfo(testSwpsInfo);

    subMgr->clearSwpsInfo();

    UcmSwpInfoList& retrievedSwpsInfoList = subMgr->getSwpsInfoList();

    ASSERT_TRUE(retrievedSwpsInfoList.empty());
}

TEST_F(SubMgr_Test, StoreAndGetSwClustersInfoTest)
{
    ARATypes::SwDescVectorType swClusters;
    ARATypes::SwDescType descType1;
    ARATypes::SwDescType descType2;
    swClusters.push_back(descType1);
    swClusters.push_back(descType2);

    subMgr->storeSwClustersInfo(swClusters);

    UcmSwClusterList& results = subMgr->getSwClusterInfoList();

    ASSERT_EQ(swClusters.size(), results.size());
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
