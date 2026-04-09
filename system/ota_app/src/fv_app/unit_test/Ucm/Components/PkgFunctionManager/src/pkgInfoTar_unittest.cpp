#include <cstdio>
#include <fstream>
#include <memory>

#include "pkgInfoTar.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PkgInfoTar;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

TEST(PkgInfoTarTest, OpenReadClose) {
    const std::string path = "/tmp/pkginfo_tar_test.bin";
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << "abcd";
    }

    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgInfoTar tar(paraRef, path);

    ASSERT_TRUE(tar.open());
    EXPECT_EQ(tar.packageSize(), 4U);

    bosch::bsw::Vector<uint8_t> block;
    const auto n = tar.read(block, 8U);
    EXPECT_EQ(n, 4U);
    EXPECT_EQ(block.size(), 4U);

    tar.close();
    tar.remove();
    std::remove(path.c_str());
}

TEST(PkgInfoTarTest, OpenFailsForNonexistentFile) {
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgInfoTar tar(paraRef, "/tmp/no_such_pkginfo_file.bin");

    EXPECT_FALSE(tar.open());
}

TEST(PkgInfoTarTest, ReadReturnsZeroAfterEof) {
    const std::string path = "/tmp/pkginfo_tar_eof.bin";
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << "ab";
    }

    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgInfoTar tar(paraRef, path);

    ASSERT_TRUE(tar.open());
    bosch::bsw::Vector<uint8_t> block;
    tar.read(block, 2U);
    EXPECT_FALSE(tar.eof());

    tar.read(block, 2U);
    EXPECT_TRUE(tar.eof());

    const auto n = tar.read(block, 2U);
    EXPECT_EQ(n, 0U);

    tar.close();
    std::remove(path.c_str());
}

TEST(PkgInfoTarTest, ReadExactBlockSize) {
    const std::string path = "/tmp/pkginfo_tar_exact.bin";
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << "1234";
    }

    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgInfoTar tar(paraRef, path);

    ASSERT_TRUE(tar.open());
    bosch::bsw::Vector<uint8_t> block;
    const auto n = tar.read(block, 4U);
    EXPECT_EQ(n, 4U);
    EXPECT_EQ(block.size(), 4U);

    tar.close();
    std::remove(path.c_str());
}

TEST(PkgInfoTarTest, RemoveWorksOnOpenFile) {
    const std::string path = "/tmp/pkginfo_tar_remove.bin";
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << "data";
    }

    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgInfoTar tar(paraRef, path);

    ASSERT_TRUE(tar.open());
    tar.remove();
}

TEST(PkgInfoTarTest, RemoveWorksOnUnopenedFile) {
    const std::string path = "/tmp/pkginfo_tar_remove_unopened.bin";
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << "data";
    }

    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgInfoTar tar(paraRef, path);

    tar.remove();
    std::remove(path.c_str());
}

}  // namespace
