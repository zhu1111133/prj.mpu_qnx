#include <memory>

#include "campaignphaseactivating.hpp"
#include "gtest/gtest.h"

namespace bosch
{
namespace bsw
{
namespace ucm
{
namespace
{
bool g_parseAppManifestResult{true};
bool g_parsePackageResult{true};
bool g_enableRollback{true};
bool g_hasSocArtifact{true};
bool g_hasParameterArtifact{false};
bosch::bsw::UInt8 g_extractPercent{100U};
bosch::bsw::String g_socZipPath{"/tmp/soc.zip"};
bosch::bsw::String g_paraZipPath{"/tmp/para.zip"};
bosch::bsw::String g_paraManifestPath{"/tmp/para_manifest.json"};
}  // namespace

PkgMgr::PkgMgr(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
    , m_parsed{false}
{
}

Bool PkgMgr::parseAppManifest()
{
    m_parsed = g_parseAppManifestResult;
    return m_parsed;
}

Bool PkgMgr::parsePackage(swupdate::com::ErrorCode&)
{
    return g_parsePackageResult;
}

UInt8 PkgMgr::getExtractPercent() const
{
    return g_extractPercent;
}

Vector<Artifact> PkgMgr::getArtifacts() const
{
    Vector<Artifact> artifacts;
    Artifact artifact;
    artifact.artifactType = ArtifactType::kMasterSoc;
    artifacts.push_back(artifact);
    return artifacts;
}

Bool PkgMgr::getEnableRollback() const
{
    return g_enableRollback;
}

Bool PkgMgr::getArtifact(ArtifactType type, Artifact& artifact) const
{
    artifact.artifactType = type;
    if (type == ArtifactType::kMasterSoc || type == ArtifactType::kSlaveSoc) {
        return g_hasSocArtifact;
    }
    return g_hasParameterArtifact;
}

Bool PkgMgr::getParaZipFile(String& filePath) const
{
    filePath = g_paraZipPath;
    return true;
}

Bool PkgMgr::getParaManifestFile(String& filePath) const
{
    filePath = g_paraManifestPath;
    return true;
}

Bool PkgMgr::getSocZipFile(String& filePath, Bool, Bool) const
{
    filePath = g_socZipPath;
    return true;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

namespace {

using bosch::bsw::ucm::CampaignPhaseActivating;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::UcmActivateReq;
using bosch::bsw::ucm::UcmGetUpgradeResultReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class CampaignPhaseActivatingTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);

        bosch::bsw::ucm::g_parseAppManifestResult = true;
        bosch::bsw::ucm::g_enableRollback = true;
        bosch::bsw::ucm::g_hasSocArtifact = true;
        bosch::bsw::ucm::g_hasParameterArtifact = false;
    }

    Event event;
    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
};

TEST_F(CampaignPhaseActivatingTest, ProcHandlesGetUpgradeResultRequest)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    UcmGetUpgradeResultReq req;
    const auto eventsBefore = event.sentEvents.size();

    const auto phaseId = phase.proc(req);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event.sentEvents.size(), eventsBefore + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, bosch::bsw::swupdate::com::EventId::EventUcmProvider);
}

TEST_F(CampaignPhaseActivatingTest, ProcActivateRequestCanMoveToCancellingWhenManifestInvalid)
{
    CampaignPhaseActivating phase(*paraRef, event, pkgMgr);
    bosch::bsw::ucm::g_parseAppManifestResult = false;
    UcmActivateReq req;

    const auto phaseId = phase.proc(req);

    EXPECT_EQ(phaseId, PhaseId::kCancelling);
    ASSERT_FALSE(event.sentEvents.empty());
}

}  // namespace
