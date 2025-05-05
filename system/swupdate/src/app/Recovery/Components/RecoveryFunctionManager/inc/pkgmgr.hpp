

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

/// @file         src/app/otaclient/Components/FunctionManager/pkgmgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef PKGMGR_HPP
#define PKGMGR_HPP

#include <sstream>
#include "componentParameterRef.hpp"
#include "typesdefine.hpp"
#include "pkgInfoTar.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
enum class PkgFormat
{
    Unknown = 0,
    Zip = 1,
    Tar = 2,
};

struct ManifestConfig final
{
    UInt64 needSpace{0};
    Bool enableRollback{false};
    void reset()
    {
        needSpace = 0;
        enableRollback = false;
    }
};

class PkgMgr final
{
public:
    using Ptr = std::shared_ptr<PkgMgr>;
    using Lock = std::lock_guard<Mutex>;
    using PkgInfoMap = Map<String, PkgInfo::Ptr>;

    PkgMgr(ComponentParameterRef& paraRef);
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

    Bool parsePackage();
    UInt8 getExtractPercent();
    PkgInfo::Ptr getVehiclePackageInfo();
    PkgInfo::Ptr getSoftwarePackageInfo(const String& swName);
    void removeSoftwarePackage(const String& swName);
    void removeVehiclePackage();
    UInt64 getSwpkgTotalSize() const { return m_swpkgTotalSize; }
    Bool getEnableRollback() const { return m_config.enableRollback; }

    void setPackagePath(const String& path);
    String getPackagePath() const { return m_packageRootDir + "/" + m_packageName; }

    void setSigFilePath(const String& path);
    bool parseSigFile(const String& text_path, const String& dest_path) const;
    Vector<UInt8> getSigVec() const;

    Bool prepareDir();
    void cleanup();

private:
    void removeSoftwarePackageInfo(const String& swName);
    Bool packageExists();
    Bool vehiclePackageExists();
    Bool manifestExists();
    Bool parseVehiclePackage();
    String getSoftwarePackagePath(const String& swName) const { return m_packageWorkDir + "/" + swName; }
    String getVehiclePackagePath() const { return m_packageWorkDir + "/" + m_vehiclePackageName; }
    String getPackageWorkPath() const { return m_packageWorkDir; }
    String getManifestPath() const;
    Bool extractPackage(PkgFormat format);
    Bool extractManifest(PkgFormat format);
    Bool extractZip();
    Bool extractTar();
    Bool parseManifest();
    Bool checkSpace();
    void logConfig();
    void setSwpkgTotalSize();

    const Char* logComponentName() const { return "PkgMgr"; }

private:
    ComponentParameterRef& m_paraRef;
    String m_packageWorkDir;
    String m_packageRootDir;
    String m_packageName;
    String m_vehiclePackageName;
    String m_sigFilePath;
    PkgInfoMap m_pkgInfoMap;
    Bool m_parsed;
    UInt64 m_swpkgTotalSize;
    ManifestConfig m_config;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //PKGMGR_HPP
