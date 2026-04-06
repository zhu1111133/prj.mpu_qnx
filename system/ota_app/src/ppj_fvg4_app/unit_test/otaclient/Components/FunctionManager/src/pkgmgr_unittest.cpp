#include <string>
#include <memory>
#include <sstream>

#define private public
#define protected public

#include "pkgmgr.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class PkgMgrTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        mgr = std::make_shared<PkgMgr>(*paraRef);
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr mgr;
};

TEST_F(PkgMgrTest, Constructor_DefaultState) {
    EXPECT_FALSE(mgr->m_parsed);
    EXPECT_EQ(mgr->m_swpkgTotalSize, 0u);
    EXPECT_TRUE(mgr->m_packageRootDir.empty());
}

TEST_F(PkgMgrTest, SetPackagePath_GetPackagePath) {
    mgr->setPackagePath("/tmp/test/package.zip");
    EXPECT_EQ(mgr->getPackagePath(), "/tmp/test/package.zip");
}

TEST_F(PkgMgrTest, CompareVersions_Equal) {
    EXPECT_EQ(mgr->compareVersions("01.02.03", "01.02.03"), 0);
}

TEST_F(PkgMgrTest, CompareVersions_Less) {
    EXPECT_LT(mgr->compareVersions("01.02.03", "01.02.04"), 0);
}

TEST_F(PkgMgrTest, CompareVersions_Greater) {
    EXPECT_GT(mgr->compareVersions("02.00.00", "01.99.99"), 0);
}

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_EmptyBoard_ReturnsTrue) {
    EXPECT_TRUE(mgr->checkEcuSoftwareVer(""));
}

TEST_F(PkgMgrTest, CheckEcuSoftwareVer_SpecialVersion_ReturnsTrue) {
    EXPECT_TRUE(mgr->checkEcuSoftwareVer("00.00.00"));
    EXPECT_TRUE(mgr->checkEcuSoftwareVer("99.99.99"));
}

TEST_F(PkgMgrTest, GetExtractPercent_ZeroTotalSize) {
    EXPECT_EQ(mgr->getExtractPercent(), 0);
}

TEST_F(PkgMgrTest, Cleanup_NoThrow) {
    mgr->setPackagePath("/tmp/test/package.zip");
    EXPECT_NO_THROW(mgr->cleanup());
    EXPECT_FALSE(mgr->m_parsed);
}

TEST_F(PkgMgrTest, GetEnableOTAAutoReset) {
    Bool result = mgr->getEnableOTAAutoReset();
    EXPECT_TRUE(result);
}
