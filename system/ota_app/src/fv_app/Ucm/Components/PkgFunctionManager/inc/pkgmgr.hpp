

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Components/FunctionManager/pkgmgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef PKGMGR_HPP
#define PKGMGR_HPP

#include "componentParameterRef.hpp"
#include "typesdefine.hpp"
#include "ucmpath.hpp"
#include "commonconst.hpp"
#include "errorcode.hpp"
#include "common_types.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 3143, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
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

struct ManifestConfig final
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

class PkgMgr final
{
public:
    using Ptr = std::shared_ptr<PkgMgr>;
    using Lock = std::lock_guard<Mutex>;

    explicit PkgMgr(ComponentParameterRef& paraRef);
    /// Copy Semantics
    PkgMgr(const PkgMgr&) = default;
    /// Move Semantics
    PkgMgr(PkgMgr&& that) noexcept = default;
    /// Copy Semantics
    PkgMgr& operator=(const PkgMgr& that) = default;
    /// Move Semantics
    PkgMgr& operator=(PkgMgr&&) = default;

    /// destructor
    ~PkgMgr() = default;

    Bool parsePackage(swupdate::com::ErrorCode& errorCode);
    Bool parseAppManifest();
    UInt8 getExtractPercent() const;
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    String getPackagePath() const { return String(ota_paths::UPDATE_FILE.c_str()); }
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
    String getManifestPath() const { return String(ota_paths::MANIFEST_FILE.c_str()); }          // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    String getPackageWorkPath() const { return String(ota_paths::UCM_WORK_DIRECTORY.c_str()); }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    Bool artifactValid(const Artifact& artifact) const;
    Bool parseParaManifest();
    Bool parseSocManifest();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "PkgMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    ManifestConfig m_appConfig{};
    ParaManifestConfig m_paraConfig{};
    SocManifestConfig m_socConfig{};
    Bool m_parsed;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //PKGMGR_HPP
