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

}  // namespace
