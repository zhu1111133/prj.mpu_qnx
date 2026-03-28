#include <memory>

#include "datamgr.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::DataMgr;
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::UpgradeResultType;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

TEST(DataMgrTest, SetAndGetUpgradeResult)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.setUpgradeResult(UpgradeResultType::kInstalling);

    EXPECT_EQ(dataMgr.getUpgradeResult(), UpgradeResultType::kInstalling);
}

TEST(DataMgrTest, SetAndGetErrorCode)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.setErrorCode(ErrorCode::TransferFailed);

    EXPECT_EQ(dataMgr.getErrorCode(), ErrorCode::TransferFailed);
}

TEST(DataMgrTest, ProgressUsesWeightedSteps)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.setProgress(DataMgr::Step::kExtract, 100U);
    dataMgr.setProgress(DataMgr::Step::kUcmInstall, 50U);

    EXPECT_EQ(dataMgr.getProgress(), 55U);
}

TEST(DataMgrTest, ProgressCapsAtHundredPercent)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.setProgress(DataMgr::Step::kExtract, 200U);
    dataMgr.setProgress(DataMgr::Step::kUcmInstall, 100U);

    EXPECT_EQ(dataMgr.getProgress(), 100U);
}

TEST(DataMgrTest, UnknownStepHasZeroWeight)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.setProgress(DataMgr::Step::kUnknown, 100U);
    EXPECT_EQ(dataMgr.getProgress(), 0U);
}

TEST(DataMgrTest, ResetClearsProgress)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.setProgress(DataMgr::Step::kExtract, 100U);
    dataMgr.setProgress(DataMgr::Step::kUcmInstall, 100U);
    EXPECT_EQ(dataMgr.getProgress(), 100U);

    dataMgr.reset();
    EXPECT_EQ(dataMgr.getProgress(), 0U);
}

TEST(DataMgrTest, FreshInstanceHasZeroProgress)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    EXPECT_EQ(dataMgr.getProgress(), 0U);
}

TEST(DataMgrTest, ResetOnFreshInstanceIsNoOp)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.reset();
    EXPECT_EQ(dataMgr.getProgress(), 0U);
}

TEST(DataMgrTest, UndefinedStepWeightFallsBackToZero)
{
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    DataMgr dataMgr(logger, persistence);

    dataMgr.setProgress(static_cast<DataMgr::Step>(99), 100U);
    EXPECT_EQ(dataMgr.getProgress(), 0U);
}

}  // namespace
