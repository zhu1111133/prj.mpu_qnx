#include "pkgmgr.hpp"
#include "pkgfunctionmanager_test_globals.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{

PkgMgr::PkgMgr(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
    , m_parsed{false}
{
}

Bool PkgMgr::parseAppManifest()
{
    m_parsed = test_state::parseAppManifestResult;
    return m_parsed;
}

Bool PkgMgr::parsePackage(swupdate::com::ErrorCode&)
{
    return test_state::parsePackageResult;
}

UInt8 PkgMgr::getExtractPercent() const
{
    return test_state::extractPercent;
}

Vector<Artifact> PkgMgr::getArtifacts() const
{
    Vector<Artifact> artifacts;
    if (test_state::hasSocArtifact) {
        artifacts.push_back({ArtifactType::kMasterSoc, ""});
    }
    if (test_state::hasParameterArtifact) {
        artifacts.push_back({ArtifactType::kMasterSocParameter, ""});
    }
    return artifacts;
}

Bool PkgMgr::getEnableRollback() const
{
    return test_state::enableRollback;
}

Bool PkgMgr::getArtifact(ArtifactType type, Artifact& artifact) const
{
    artifact.artifactType = type;
    if (type == ArtifactType::kMasterSoc || type == ArtifactType::kSlaveSoc) {
        return test_state::hasSocArtifact;
    }
    return test_state::hasParameterArtifact;
}

Bool PkgMgr::getParaZipFile(String& filePath) const
{
    filePath = test_state::paraZipPath;
    return test_state::getParaZipFileResult;
}

Bool PkgMgr::getParaManifestFile(String& filePath) const
{
    filePath = test_state::paraManifestPath;
    return test_state::getParaManifestFileResult;
}

Bool PkgMgr::getSocZipFile(String& filePath, Bool, Bool) const
{
    filePath = test_state::socZipPath;
    return test_state::getSocZipFileResult;
}

Bool PkgMgr::packageExists() const { return true; }
Bool PkgMgr::manifestExists() const { return true; }
Bool PkgMgr::extractPackage() const { return true; }
Bool PkgMgr::extractManifest() const { return true; }
void PkgMgr::logManifest() const {}
Bool PkgMgr::checkSpace() const { return true; }
void PkgMgr::logConfig() const {}
void PkgMgr::storeConfig() const {}
Bool PkgMgr::artifactValid(const Artifact&) const { return true; }
Bool PkgMgr::parseParaManifest() { return true; }
Bool PkgMgr::parseSocManifest() { return true; }

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
