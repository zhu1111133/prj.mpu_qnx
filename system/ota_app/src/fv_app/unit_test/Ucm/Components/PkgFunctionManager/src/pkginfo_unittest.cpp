#include <memory>

#include "pkginfo.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PkgInfo;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class PkgInfoDummy : public PkgInfo {
public:
    PkgInfoDummy(ComponentParameterRef& paraRef, const bosch::bsw::String& path)
        : PkgInfo(paraRef, path) {}
    bosch::bsw::Bool open() override { return true; }
    size_t read(bosch::bsw::Vector<uint8_t>&, bosch::bsw::UInt32) override { return 0U; }
    bosch::bsw::Bool eof() override { return true; }
    void close() override {}
    void remove() override {}
    bosch::bsw::UInt64 packageSize() override { return 0U; }
};

TEST(PkgInfoTest, PackageNameAndPath) {
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgInfoDummy info(paraRef, "/tmp/test/update.tar");

    EXPECT_EQ(info.getPackageFullPath(), "/tmp/test/update.tar");
    EXPECT_EQ(info.getPackageName(), "update.tar");
}

}  // namespace
