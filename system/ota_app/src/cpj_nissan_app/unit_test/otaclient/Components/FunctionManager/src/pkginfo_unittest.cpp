#include <fstream>
#include <cstdio>
#include <string>
#include <vector>
#include <sstream>

#define private public
#define protected public

#include "pkginfo.hpp"
#include "pkgInfoTar.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class PkgInfoTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        tmpFile = "/tmp/ut_pkginfo_test.bin";
    }
    void TearDown() override {
        std::remove(tmpFile.c_str());
        g_ota_reset_overrides();
    }
    void createTempFile(const std::string& content) {
        std::ofstream ofs(tmpFile, std::ios::binary);
        ofs.write(content.data(), static_cast<std::streamsize>(content.size()));
        ofs.close();
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::string tmpFile;
};

TEST_F(PkgInfoTest, PkgInfo_Constructor) {
    PkgInfoTar tar(*paraRef, "/test/package.tar");
    EXPECT_EQ(tar.getPackageFullPath(), "/test/package.tar");
    EXPECT_EQ(tar.m_packageFullPath, "/test/package.tar");
}

TEST_F(PkgInfoTest, PkgInfoTar_Constructor) {
    PkgInfoTar tar(*paraRef, "/some/path.tar");
    EXPECT_EQ(tar.m_packageSize, 0u);
    EXPECT_EQ(tar.m_packageFullPath, "/some/path.tar");
}

TEST_F(PkgInfoTest, PkgInfoTar_OpenExistingFile) {
    createTempFile("hello");
    PkgInfoTar tar(*paraRef, tmpFile);
    EXPECT_TRUE(tar.open());
    EXPECT_EQ(tar.packageSize(), 5u);
    tar.close();
}

TEST_F(PkgInfoTest, PkgInfoTar_OpenNonExistentFile) {
    PkgInfoTar tar(*paraRef, "/tmp/ut_nonexistent_file_xyz.bin");
    EXPECT_FALSE(tar.open());
}

TEST_F(PkgInfoTest, PkgInfoTar_ReadData_FullBlock) {
    createTempFile("ABCDEFGHIJ");
    PkgInfoTar tar(*paraRef, tmpFile);
    ASSERT_TRUE(tar.open());
    Vector<uint8_t> buf;
    size_t n = tar.read(buf, 5);
    EXPECT_EQ(n, 5u);
    EXPECT_EQ(buf.size(), 5u);
    EXPECT_EQ(buf[0], 'A');
    EXPECT_EQ(buf[4], 'E');
    tar.close();
}

TEST_F(PkgInfoTest, PkgInfoTar_ReadData_BlockLargerThanAvailable) {
    createTempFile("ABC");
    PkgInfoTar tar(*paraRef, tmpFile);
    ASSERT_TRUE(tar.open());
    Vector<uint8_t> buf;
    size_t n = tar.read(buf, 10);
    EXPECT_EQ(n, 3u);
    EXPECT_EQ(buf.size(), 3u);
    tar.close();
}

TEST_F(PkgInfoTest, PkgInfoTar_ReadOnEofReturnsZero) {
    createTempFile("XY");
    PkgInfoTar tar(*paraRef, tmpFile);
    ASSERT_TRUE(tar.open());
    Vector<uint8_t> buf;
    tar.read(buf, 10);
    size_t n = tar.read(buf, 10);
    EXPECT_EQ(n, 0u);
    tar.close();
}

TEST_F(PkgInfoTest, PkgInfoTar_ReadOnBadStreamReturnsZero) {
    PkgInfoTar tar(*paraRef, "/tmp/ut_nonexistent_xyz.bin");
    Vector<uint8_t> buf;
    size_t n = tar.read(buf, 10);
    EXPECT_EQ(n, 0u);
}

TEST_F(PkgInfoTest, PkgInfoTar_Eof) {
    createTempFile("XY");
    PkgInfoTar tar(*paraRef, tmpFile);
    ASSERT_TRUE(tar.open());
    EXPECT_FALSE(tar.eof());
    Vector<uint8_t> buf;
    tar.read(buf, 10);
    EXPECT_TRUE(tar.eof());
    tar.close();
}

TEST_F(PkgInfoTest, PkgInfoTar_Close) {
    createTempFile("data");
    PkgInfoTar tar(*paraRef, tmpFile);
    ASSERT_TRUE(tar.open());
    EXPECT_NO_THROW(tar.close());
}

TEST_F(PkgInfoTest, PkgInfoTar_RemoveWithOpenFile) {
    createTempFile("data");
    PkgInfoTar tar(*paraRef, tmpFile);
    ASSERT_TRUE(tar.open());
    EXPECT_TRUE(tar.m_ifs.is_open());
    EXPECT_NO_THROW(tar.remove());
}

TEST_F(PkgInfoTest, PkgInfoTar_RemoveWithClosedFile) {
    createTempFile("data");
    PkgInfoTar tar(*paraRef, tmpFile);
    EXPECT_FALSE(tar.m_ifs.is_open());
    EXPECT_NO_THROW(tar.remove());
}

TEST_F(PkgInfoTest, PkgInfo_GetPackageName) {
    PkgInfoTar tar(*paraRef, "/test/path/mypackage.tar");
    EXPECT_EQ(tar.getPackageName(), "mypackage.tar");
}

TEST_F(PkgInfoTest, PkgInfo_GetPackageFullPath) {
    PkgInfoTar tar(*paraRef, "/a/b/c.tar");
    EXPECT_EQ(tar.getPackageFullPath(), "/a/b/c.tar");
}

TEST_F(PkgInfoTest, PkgInfoTar_PackageSize) {
    createTempFile("0123456789");
    PkgInfoTar tar(*paraRef, tmpFile);
    ASSERT_TRUE(tar.open());
    EXPECT_EQ(tar.packageSize(), 10u);
    tar.close();
}
