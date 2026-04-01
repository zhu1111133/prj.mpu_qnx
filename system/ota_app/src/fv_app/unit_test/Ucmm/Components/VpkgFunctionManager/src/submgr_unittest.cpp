#include "gtest/gtest.h"

#include "submgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(SubMgrProductionTest, RegistersTracksStateAndUnregistersSubordinates)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    SubMgr mgr(paraRef);

    mgr.regSub("UCM_A");
    mgr.regSub("UCM_B");

    auto subList = mgr.getSubList();
    ASSERT_EQ(subList.size(), 2U);
    EXPECT_EQ(subList[0], "UCM_A");
    EXPECT_EQ(subList[1], "UCM_B");
    EXPECT_EQ(mgr.getState("UCM_A"), ARATypes::PackageManagerStatusType::kIdle);

    mgr.setState("UCM_A", ARATypes::PackageManagerStatusType::kBusy);
    EXPECT_EQ(mgr.getState("UCM_A"), ARATypes::PackageManagerStatusType::kBusy);

    mgr.unregSub("UCM_B");
    subList = mgr.getSubList();
    ASSERT_EQ(subList.size(), 1U);
    EXPECT_EQ(subList[0], "UCM_A");
}

TEST(SubMgrProductionTest, StoresAndClearsSoftwarePackageAndClusterInfo)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    SubMgr mgr(paraRef);

    ARATypes::SwPackageInfoVectorType swpsInfo(2U);
    mgr.storeSwpsInfo(swpsInfo);
    EXPECT_EQ(mgr.getSwpsInfoList().size(), 2U);
    mgr.clearSwpsInfo();
    EXPECT_TRUE(mgr.getSwpsInfoList().empty());

    ARATypes::SwDescVectorType swClusters(3U);
    mgr.storeSwClustersInfo(swClusters);
    EXPECT_EQ(mgr.getSwClusterInfoList().size(), 3U);
    mgr.clearSwClustersInfo();
    EXPECT_TRUE(mgr.getSwClusterInfoList().empty());
}

TEST(SubMgrProductionTest, GetStateReturnsIdleForUnknownName)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    SubMgr mgr(paraRef);

    EXPECT_EQ(mgr.getState("UNKNOWN"), ARATypes::PackageManagerStatusType::kIdle);
}

TEST(SubMgrProductionTest, SetStateIgnoresUnknownName)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    SubMgr mgr(paraRef);

    mgr.setState("UNKNOWN", ARATypes::PackageManagerStatusType::kBusy);
    EXPECT_EQ(mgr.getState("UNKNOWN"), ARATypes::PackageManagerStatusType::kIdle);
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
