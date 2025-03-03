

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
#include "parampath.hpp"
#include "commonconst.hpp"
#include "errorcode.hpp"
#include "commonpath.hpp"
#include <string>

namespace bosch
{
namespace bsw
{
namespace param
{
struct ManifestConfig final
{
    UInt64 needSpace{0};
    bosch::bsw::String hash_algorithm{};
    bosch::bsw::String hash_value{};
    Bool enableRollback{false};
    Bool enableClone{false};
    void reset()
    {
        needSpace = 0;
        enableRollback = false;
        enableClone = false;
    }
};

enum class Param_Manifest_Config : UInt8
{
    INSTALL_PARAM_MANIFEST = 0,
    BACKUP_PARAM_MANIFEST = 1,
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

    String readPkgHash(const String& manifestPath) const;

    bool readFilesHashFromList(const String& listFilePath, Map<String, String>& fileHashMap) const;

    Bool extractInstallParamPackage() const;

    // Bool parsePackage(swupdate::com::ErrorCode& errorCode);
    UInt8 getExtractPercent() const;
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    String getPackagePath() const { return String(param_paths::PARAM_INSTALL_PKG_FILE.c_str()); }
    Bool getEnableRollback() const;
    Bool checkListFileJson(const String& jsonPath) const;
    Bool validateListFileJsonContent(const String& jsonPath) const;

    UInt64 getAvailableSpace(const String& path) const;
    Bool parseManifest(const String& manifestPath, Param_Manifest_Config config_type);

    Bool deleteParamPackage() const;
    String getValFromBuildInfo(const String& key) const;

private:
    Bool packageExists() const;
    Bool workPathExists() const;
    Bool extractPackage() const;

    Bool manifestExists() const;

    // Bool parseManifest();
    Bool checkSpace() const;
    void logConfig();
    void storeConfig() const;
    String getManifestPath() const { return String(param_paths::PARAM_INSTALL_PKG_MANIFEST.c_str()); }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    String getPackageWorkPath() const { return String(param_paths::PARAM_ASW_DIR.c_str()); }            // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "PkgMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    ManifestConfig m_config{};
    ManifestConfig m_backup_config{};
    Bool m_parsed;
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //PKGMGR_HPP
