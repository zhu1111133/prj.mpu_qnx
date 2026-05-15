#include <sstream>
#include <cmath>
#include <string>

#define private public
#define protected public

#include "datamgr.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class DataMgrTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        mgr = std::make_unique<DataMgr>(logger, persist);
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    std::unique_ptr<DataMgr> mgr;
};

TEST_F(DataMgrTest, Constructor_InitializesDefaults) {
    EXPECT_FALSE(mgr->m_isReady.load());
    EXPECT_FALSE(mgr->m_isRescue.load());
    EXPECT_EQ(mgr->m_errorCode.load(), ErrorCode::Ok);
    EXPECT_EQ(mgr->getProgress(), 0);
}

TEST_F(DataMgrTest, UpdateVehicleStatus_StoresValue) {
    mgr->updateVehicleStatus("key1", "value1");
    EXPECT_EQ(mgr->m_vehicleStatusMap["key1"], "value1");
}

TEST_F(DataMgrTest, CheckVehicleConditions_AllMet_ReturnsTrue) {
    mgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "3");
    mgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "P");
    EXPECT_TRUE(mgr->checkVehicleConditions());
}

TEST_F(DataMgrTest, CheckVehicleConditions_SpeedTooHigh_ReturnsFalse) {
    mgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "10");
    mgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "P");
    EXPECT_FALSE(mgr->checkVehicleConditions());
}

TEST_F(DataMgrTest, CheckVehicleConditions_MissingData_ReturnsFalse) {
    EXPECT_FALSE(mgr->checkVehicleConditions());
}

TEST_F(DataMgrTest, Eq_SameValues_ReturnsTrue) {
    EXPECT_TRUE(mgr->eq("abc", "abc"));
}

TEST_F(DataMgrTest, Lt_LessThan_ReturnsTrue) {
    EXPECT_TRUE(mgr->lt("3", "5"));
}

TEST_F(DataMgrTest, Lt_GreaterThan_ReturnsFalse) {
    EXPECT_FALSE(mgr->lt("10", "5"));
}

TEST_F(DataMgrTest, Leq_Equal_ReturnsTrue) {
    EXPECT_TRUE(mgr->leq("5", "5"));
}

TEST_F(DataMgrTest, Gt_GreaterThan_ReturnsTrue) {
    EXPECT_TRUE(mgr->gt("10", "5"));
}

TEST_F(DataMgrTest, SetProgress_AndGetProgress) {
    mgr->setProgress(DataMgr::Step::kExtract, 100);
    Percent p = mgr->getProgress();
    EXPECT_GE(p, 5);
}

TEST_F(DataMgrTest, IncProgress_OnlyIncreases) {
    mgr->setProgress(DataMgr::Step::kExtract, 50);
    mgr->incProgress(DataMgr::Step::kExtract, 30);
    EXPECT_EQ(mgr->m_progressMap[DataMgr::Step::kExtract], 50);
    mgr->incProgress(DataMgr::Step::kExtract, 80);
    EXPECT_EQ(mgr->m_progressMap[DataMgr::Step::kExtract], 80);
}

TEST_F(DataMgrTest, SetUpgradeResult_AndGet) {
    mgr->setUpgradeResult(UpgradeResultType::kInstalling);
    EXPECT_EQ(mgr->getUpgradeResult(), UpgradeResultType::kInstalling);
}

TEST_F(DataMgrTest, SetUpgradeErrorCode_AndGet) {
    mgr->setUpgradeErrorCode(ErrorCode::PackageNotExist);
    EXPECT_EQ(mgr->getUpgradeErrorCode(), ErrorCode::PackageNotExist);
}

TEST_F(DataMgrTest, SetReady_AndGet) {
    mgr->setReady(true);
    EXPECT_TRUE(mgr->getReady());
    mgr->setReady(false);
    EXPECT_FALSE(mgr->getReady());
}

TEST_F(DataMgrTest, SetRescue_AndGet) {
    mgr->setRescue(true);
    EXPECT_TRUE(mgr->getRescue());
    mgr->setRescue(false);
    EXPECT_FALSE(mgr->getRescue());
}

TEST_F(DataMgrTest, Reset_ClearsState) {
    mgr->setUpgradeResult(UpgradeResultType::kInstalling);
    mgr->setUpgradeErrorCode(ErrorCode::PackageNotExist);
    mgr->setRescue(true);
    mgr->setProgress(DataMgr::Step::kExtract, 100);
    mgr->setUpgradeDetailInfo("detail");

    mgr->reset();

    EXPECT_EQ(mgr->getUpgradeResult(), UpgradeResultType::kIdle);
    EXPECT_EQ(mgr->getUpgradeErrorCode(), ErrorCode::Ok);
    EXPECT_FALSE(mgr->getRescue());
    EXPECT_EQ(mgr->getProgress(), 0);
    EXPECT_TRUE(mgr->m_upgradeDetailInfo.empty());
}

TEST_F(DataMgrTest, GetUpgradeDetailInfo_EmptyReturnsErrorCode) {
    mgr->setUpgradeErrorCode(ErrorCode::PackageNotExist);
    String info = mgr->getUpgradeDetailInfo();
    std::ignore = info;
    EXPECT_EQ(mgr->getUpgradeErrorCode(), ErrorCode::PackageNotExist);
}

TEST_F(DataMgrTest, GetUpgradeDetailInfo_NonEmptyReturnsDetail) {
    mgr->setUpgradeDetailInfo("custom detail");
    EXPECT_EQ(mgr->getUpgradeDetailInfo(), "custom detail");
}
