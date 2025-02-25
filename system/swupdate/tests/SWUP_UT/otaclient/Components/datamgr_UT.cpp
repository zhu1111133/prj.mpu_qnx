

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

/// @file         tests/SWUP_IT/otaclient/Components/test_otaclient_function_manager_IT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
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
//#include "ucmmrequester.hpp"
#include "jsonpersistence.hpp"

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

class DataMgr_Test : public ::testing::Test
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
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence;
};

TEST_F(DataMgr_Test, updateVehicleStatus)
{
    STUB;
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "P");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "10");
    EXPECT_EQ(dataMgr->m_vehicleStatusMap[ota_const::VEHICLE_SPEED], "10");
    EXPECT_EQ(dataMgr->m_vehicleStatusMap[ota_const::VEHICLE_GEAR], "P");
}

TEST_F(DataMgr_Test, checkVehicleConditions)
{
    STUB;
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "P");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "2");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), true);

    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "invalid_float");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), false);

    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "6");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), false);

    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "2");
    dataMgr->setVehicleSafeCondition("height", "10", ">");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), false);

    dataMgr->m_vehicleConditionVec.erase(dataMgr->m_vehicleConditionVec.begin() + 2);
    for (auto& et : dataMgr->m_vehicleConditionVec) {
        if (et.key == ota_const::VEHICLE_SPEED) {
            et.check = nullptr;
        }
    }
    EXPECT_EQ(dataMgr->checkVehicleConditions(), false);
}

TEST_F(DataMgr_Test, setVehicleSafeCondition)
{
    STUB;
    dataMgr->setVehicleSafeCondition("height", "10", ">");
    dataMgr->updateVehicleStatus("height", "11");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "P");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "2");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), true);
    EXPECT_EQ(dataMgr->m_vehicleConditionVec.size(), 3);
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[2].key, "height");
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[2].value, "10");
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[2].oper, ">");
    checkFunction func0 = std::bind(&DataMgr::gt, dataMgr.get(), std::placeholders::_1, std::placeholders::_2);
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[2].check.target<Bool (*)(DataMgr*, const String&, const String&)>(), func0.target<Bool (*)(DataMgr*, const String&, const String&)>());

    dataMgr->updateVehicleStatus("height", "9");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), false);

    dataMgr->updateVehicleStatus("height", "invalid_float");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), false);

    dataMgr->setVehicleSafeCondition(ota_const::VEHICLE_SPEED, "5", "<");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "3");
    dataMgr->updateVehicleStatus("height", "12");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), true);
    EXPECT_EQ(dataMgr->m_vehicleConditionVec.size(), 4);
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[3].key, ota_const::VEHICLE_SPEED);
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[3].value, "5");
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[3].oper, "<");
    checkFunction func1 = std::bind(&DataMgr::lt, dataMgr.get(), std::placeholders::_1, std::placeholders::_2);
    EXPECT_EQ(dataMgr->m_vehicleConditionVec[3].check.target<Bool (*)(DataMgr*, const String&, const String&)>(), func1.target<Bool (*)(DataMgr*, const String&, const String&)>());

    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "6");
    EXPECT_EQ(dataMgr->checkVehicleConditions(), false);
}

TEST_F(DataMgr_Test, LastUpgradeResult)
{
    STUB;
    dataMgr->setUpgradeResult(UpgradeResultType::kTransferSucceed);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kTransferSucceed);
}

TEST_F(DataMgr_Test, Other)
{
    STUB;
    EXPECT_EQ(dataMgr->getUpgradeDetailInfo(), "Ok");
    EXPECT_EQ(dataMgr->getUpgradeErrorCode(), ErrorCode::Ok);
    dataMgr->setReady(true);
    EXPECT_EQ(dataMgr->getReady(), true);
    dataMgr->setRescue(true);
    EXPECT_EQ(dataMgr->getRescue(), true);
    dataMgr->reset();
}

TEST_F(DataMgr_Test, Progress)
{
    STUB;
    dataMgr->setProgress(DataMgr::Step::kTransfer, (Percent)45);
    dataMgr->incProgress(DataMgr::Step::kTransfer, (Percent)95);
    dataMgr->getProgress();
    dataMgr->incProgress(DataMgr::Step::kTransfer, (Percent)35);
    dataMgr->setProgress(DataMgr::Step::kTransfer, (Percent)101);
    dataMgr->getProgress();

    dataMgr->setProgress(static_cast<DataMgr::Step>(5), (Percent)101);
    dataMgr->getProgress();
    // EXPECT_EQ(dataMgr->getProgress(), (Percent)95);
}

TEST_F(DataMgr_Test, incProgress)
{
    STUB;
    dataMgr->setProgress(DataMgr::Step::kTransfer, (Percent)45);
    dataMgr->incProgress(DataMgr::Step::kTransfer, (Percent)101);
}

TEST_F(DataMgr_Test, getProgress)
{
    STUB;
    dataMgr->setProgress(DataMgr::Step::kExtract, (Percent)100);
    dataMgr->setProgress(DataMgr::Step::kTransfer, (Percent)100);
    dataMgr->setProgress(DataMgr::Step::kUcmmProcess, (Percent)100);
    dataMgr->getProgress();
}
}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch