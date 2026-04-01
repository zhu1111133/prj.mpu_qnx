#include <memory>

#include "pkgmgr.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucm::Artifact;
using bosch::bsw::ucm::ArtifactType;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

TEST(PkgMgrTest, StubbedParseAndArtifactAccess) {
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    PkgMgr mgr(paraRef);

    ErrorCode ec = ErrorCode::Ok;
    EXPECT_TRUE(mgr.parsePackage(ec));

    Artifact artifact;
    EXPECT_TRUE(mgr.getArtifact(ArtifactType::kMasterSoc, artifact));
    EXPECT_EQ(artifact.artifactType, ArtifactType::kMasterSoc);
}

}  // namespace
