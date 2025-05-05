/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Components/RecoveryFunctionManager/inc/swSwPkgMgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef SWSwPkgMgr_HPP
#define SWSwPkgMgr_HPP

#include "componentParameterRef.hpp"
#include "typesdefine.hpp"
#include "recoverypath.hpp"
#include "commonconst.hpp"
#include "errorcode.hpp"
#include "common_types.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
struct ParaPkg
{
    String name;
    String filePath;  // full path
    UInt64 fileSize{0};
    String hash;
    String hashAlgorithm;
    void reset()
    {
        fileSize = 0;
        name.clear();
        filePath.clear();
        hash.clear();
        hashAlgorithm.clear();
    }
};

struct ParaManifestConfig
{
    ParaPkg paraPkg;
    void reset()
    {
        paraPkg.reset();
    }
};

struct SocPkg
{
    String filePath;  // full path
    String type;
    Bool isFullPkg;
    Bool isSignedPkg;
};

struct SocManifestConfig
{
    Vector<SocPkg> packages;
    void reset()
    {
        packages.clear();
    }
};

struct SwManifestConfig final
{
    UInt64 needSpace{0};
    Bool enableRollback{false};
    Bool enableClone{false};
    UInt64 artifactNum{0};
    Vector<Artifact> artifacts{};
    void reset()
    {
        needSpace = 0;
        enableRollback = false;
        enableClone = false;
        artifactNum = 0;
        artifacts.clear();
    }
};

class SwPkgMgr final
{
public:
    using Ptr = std::shared_ptr<SwPkgMgr>;
    using Lock = std::lock_guard<Mutex>;

    explicit SwPkgMgr(ComponentParameterRef& paraRef, const String& swPkgName);
    /// Copy Semantics
    SwPkgMgr(const SwPkgMgr&) = default;
    /// Move Semantics
    SwPkgMgr(SwPkgMgr&& that) noexcept = default;
    /// Copy Semantics
    SwPkgMgr& operator=(const SwPkgMgr& that) = default;
    /// Move Semantics
    SwPkgMgr& operator=(SwPkgMgr&&) = default;

    /// destructor
    ~SwPkgMgr() = default;

    Bool parsePackage(swupdate::com::ErrorCode& errorCode);
    Bool parseAppManifest();
    UInt8 getExtractPercent() const;
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    String getPackagePath() const { return ota_paths::RECOVERY_WORK_DIR + "/" + m_swPkgName; }  // app_1
    Bool getEnableRollback() const;
    Vector<Artifact> getArtifacts() const;
    Bool getArtifact(ArtifactType type, Artifact& artifact) const;
    Bool getParaZipFile(String& filePath) const;
    Bool getParaManifestFile(String& filePath) const;
    Bool getSocZipFile(String& filePath, Bool full = true, Bool signedPkg = true) const;

private:
    Bool packageExists() const;
    Bool manifestExists() const;
    Bool extractPackage() const;
    Bool extractManifest() const;
    void logManifest() const;
    Bool checkSpace() const;
    void logConfig() const;
    void storeConfig() const;
    String getManifestPath() const { return ota_paths::SW_MANIFEST_FILE; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    String getPackageWorkPath() const { return ota_paths::SW_PKG_DIR; }     // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    Bool artifactValid(const Artifact& artifact) const;
    Bool parseParaManifest();
    Bool parseSocManifest();
    Bool prepareDir();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "SwPkgMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    SwManifestConfig m_appConfig{};
    ParaManifestConfig m_paraConfig{};
    SocManifestConfig m_socConfig{};
    String m_swPkgName;
    Bool m_parsed;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //SwPkgMgr_HPP
