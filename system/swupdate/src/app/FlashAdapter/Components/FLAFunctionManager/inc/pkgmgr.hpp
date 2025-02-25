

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/pkgmgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef PKGMGR_HPP
#define PKGMGR_HPP

#include <sstream>
#include <fstream>
#include "componentParameterRef.hpp"
#include "typesdefine.hpp"
#include "ucmpath.hpp"
#include "message_fun.hpp"
#include "hashHelper.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
struct McuPkg
{
    String name;
    //McuPackageType type;
    String type;
    Bool ignore;
    String filePath;  // full path
    String version;
    String moduleType;
    String hash;
    String hashAlgorithm;
};

struct McuManifestConfig
{
    Vector<McuPkg> packages;
    void reset()
    {
        packages.clear();
    }
};

struct EthPkg
{
    String partNumber;
    String name;
    String filePath;  // full path
    String security;
    String deliveryDate;
    String moduleType;
    String hash;
    String hashAlgorithm;
};

struct EthManifestConfig
{
    Vector<EthPkg> packages;
    void reset()
    {
        packages.clear();
    }
};

struct App3ManifestConfig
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
    //using PkgInfoMap = Map<String, PkgInfo::Ptr>;
    using PkgInfoMap = Map<const std::string, std::string>;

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

    Bool prepareDir() const;
    Bool parsePackage(UpdaterPkgType pkgType, swupdate::com::ErrorCode& errorCode);

    Bool getEcuUpdatePkgPath(ArtifactType artifactType, Vector<Map<String, String>>& vPkgPath) const;
    Bool getBackupParameterPkgPath(ArtifactType artifactType, Vector<Map<String, String>>& vPkgPath) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    String getNormalApp3File() const { return ota_paths::FLA_NORMAL_UPDATE_FILE; }
    UInt64 getArtifactNumber() const;
    void backupParameterPkg() const;
    Bool backupParameterPkgExists() const;
    void clear();

private:
    String getApp3WorkDir() const;
    String getApp3File() const;
    String getApp3ManifestFile() const;
    Bool app3PackageExists() const;
    Bool app3ManifestExists() const;
    Bool extractApp3Package() const;
    Bool extractApp3Manifest() const;
    Bool parseApp3Manifest();
    Bool parseMasterMcuManifest();
    Bool parseSlaveMcuManifest();
    Bool parseMcuManifest(const String& artifactPath, const String& manifestPath, McuManifestConfig& config);
    Bool parseEthManifest();

    Bool getMcuUpdatePkgPath(const McuManifestConfig& config, Vector<Map<String, String>>& vPkgPath) const;
    Bool getEthUpdatePkgPath(Vector<Map<String, String>>& vPkgPath) const;

    String getNormalWorkDir() const { return ota_paths::FLA_WORK_DIRECTORY; }
    String getRevertWorkDir() const { return ota_paths::FLA_REVERT_WORK_DIRECTORY; }
    String getRevertParameterWorkDir() const { return ota_paths::PARAMETER_REVERT_WORK_DIRECTORY; }
    String getRevertApp3File() const { return ota_paths::FLA_REVERT_UPDATE_FILE; }
    String getRevertParameterApp3File() const { return ota_paths::PARAMETER_REVERT_UPDATE_FILE; }

    Bool checkSpace() const;
    Bool checkHash(const String& filePath, const String& hash, const String& hashAlgorithm);
    Bool hasParameterPkgInApp3() const;
    Bool artifactValid(const Artifact& artifact) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "PkgMgr"; }

private:
    ComponentParameterRef& m_paraRef;
    App3ManifestConfig m_app3Config{};
    McuManifestConfig m_masterMcuConfig{};
    McuManifestConfig m_slaveMcuConfig{};
    EthManifestConfig m_ethConfig{};
    UpdaterPkgType m_pkgType{UpdaterPkgType::Unknown};
    Bool m_parsed{false};

    Map<String, swupdate::utl::HashHelper::Algorithm> m_str2Algorithm{
        {"md5", swupdate::utl::HashHelper::Algorithm::MD5},
        {"sha256", swupdate::utl::HashHelper::Algorithm::SHA256},
        {"sha512", swupdate::utl::HashHelper::Algorithm::SHA512},
    };
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //PKGMGR_HPP
