#include "gtest/gtest.h"

#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace
{
ARATypes::TransferIdType makeTid(UInt8 seed)
{
    ARATypes::TransferIdType tid{};
    tid[0] = seed;
    tid[1] = static_cast<UInt8>(seed + 1U);
    return tid;
}
}  // namespace

TEST(PkgMgrProductionTest, RegisterSoftwarePackageTracksMetadataAndTransferId)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    PkgMgr mgr(paraRef);

    ASSERT_TRUE(mgr.regSwp("SWP_CORE", "UCM_CORE", "1.2.3", 42.5));
    EXPECT_TRUE(mgr.isExistSwp("SWP_CORE"));
    EXPECT_EQ(mgr.getUcmId("SWP_CORE"), "UCM_CORE");
    EXPECT_EQ(mgr.getVer("SWP_CORE"), "1.2.3");
    EXPECT_EQ(mgr.getSize("SWP_CORE"), 42.5);
    EXPECT_FALSE(mgr.hasValidTransferId("SWP_CORE"));

    const auto tid = makeTid(0x11U);
    ASSERT_TRUE(mgr.setTransferId("SWP_CORE", tid));
    EXPECT_TRUE(mgr.hasValidTransferId("SWP_CORE"));
    EXPECT_EQ(mgr.getTransferId("SWP_CORE"), tid);
    EXPECT_EQ(mgr.getSwName(tid), "SWP_CORE");
    EXPECT_EQ(mgr.getUcmId(tid), "UCM_CORE");
    EXPECT_EQ(mgr.getPkgType(tid), PkgType::kSwp);
}

TEST(PkgMgrProductionTest, RegisterVehiclePackageReturnsStableTransferIdAndCanBeRemoved)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    PkgMgr mgr(paraRef);

    const auto firstTid = mgr.regVp();
    const auto secondTid = mgr.regVp();

    EXPECT_EQ(firstTid, secondTid);
    EXPECT_EQ(mgr.getPkgType(firstTid), PkgType::kVp);

    mgr.unregVp(firstTid);
    EXPECT_EQ(mgr.getPkgType(firstTid), PkgType::kNotExist);
}

TEST(PkgMgrProductionTest, CleanupClearsRegisteredPackagesAndTransferMappings)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    PkgMgr mgr(paraRef);

    const auto swTid = makeTid(0x31U);
    ASSERT_TRUE(mgr.regSwp("SWP_CLEAN", "UCM_CLEAN", "9.9.9", 9.0));
    ASSERT_TRUE(mgr.setTransferId("SWP_CLEAN", swTid));
    const auto vpTid = mgr.regVp();

    mgr.cleanup();

    EXPECT_FALSE(mgr.isExistSwp("SWP_CLEAN"));
    EXPECT_EQ(mgr.getPkgType(swTid), PkgType::kNotExist);
    EXPECT_EQ(mgr.getPkgType(vpTid), PkgType::kNotExist);
}

TEST(PkgMgrProductionTest, SetTransferIdFailsForNonExistentPackage)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    PkgMgr mgr(paraRef);

    EXPECT_FALSE(mgr.setTransferId("NO_SUCH_PKG", makeTid(0xFFU)));
}

TEST(PkgMgrProductionTest, UnregSwpWithUnknownTidDoesNothing)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    PkgMgr mgr(paraRef);

    ASSERT_TRUE(mgr.regSwp("STAY", "UCM_S", "1.0", 1.0));
    mgr.unregVp(makeTid(0xEEU));
    EXPECT_TRUE(mgr.isExistSwp("STAY"));
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
