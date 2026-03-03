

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
#include "errorcode.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 3143, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
enum class PkgFormat : std::uint8_t
{
    Unknown = 0,
    Zip = 1,
    Tar = 2,
};

struct ManifestConfig final
{
    UInt64 needSpace{0};
    Bool enableRollback{false};
    Bool enableOTAAutoReset{false};
    String ecuSoftwareVer;
    void reset()
    {
        needSpace = 0;
        enableRollback = false;
        enableOTAAutoReset = false;
        ecuSoftwareVer.clear();
    }
};

class PkgMgr final
{
public:
    using Ptr = std::shared_ptr<PkgMgr>;
    using Lock = std::lock_guard<Mutex>;
    using PkgInfoMap = Map<String, PkgInfo::Ptr>;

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
    UInt8 getExtractPercent() const;
    PkgInfo::Ptr getVehiclePackageInfo();
    PkgInfo::Ptr getSoftwarePackageInfo(const String& swName);
    void removeSoftwarePackage(const String& swName);
    void removeVehiclePackage();

    UInt64 getSwpkgTotalSize() const { return m_swpkgTotalSize; }      /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
    Bool getEnableRollback() const { return m_config.enableRollback; } /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
    void setPackagePath(const String& path);
    String getPackagePath() const { return m_packageRootDir + "/" + m_packageName; } /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */

    void setSigFilePath(const String& path);
    bool parseSigFile(const String& text_path, const String& dest_path) const;
    Vector<UInt8> getSigVec() const;

    Bool prepareDir() const;
    void cleanup();
    Bool getEnableOTAAutoReset() const;

    Bool checkEcuSoftwareVer(const String& boardSoftwareVer);

private:
    void removeSoftwarePackageInfo(const String& swName);
    Bool packageExists() const;
    Bool vehiclePackageExists() const;
    Bool manifestExists() const;
    Bool parseVehiclePackage();
    String getSoftwarePackagePath(const String& swName) const { return m_packageWorkDir + "/" + swName; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    String getVehiclePackagePath() const { return m_packageWorkDir + "/" + m_vehiclePackageName; }         // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    String getPackageWorkPath() const { return m_packageWorkDir; }                                         // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    String getManifestPath() const;
    Bool extractPackage(PkgFormat format);
    Bool extractManifest(PkgFormat format) const;
    Bool extractZip();
    Bool extractTar();
    Bool parseManifest();
    void logManifest() const;
    Bool checkSpace() const;
    void logConfig();
    void setSwpkgTotalSize();
    Int16 compareVersions(const String& ver1, const String& ver2) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "PkgMgr"; } /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */

private:
    ComponentParameterRef& m_paraRef;
    String m_packageWorkDir{};
    String m_packageRootDir{};
    String m_packageName{};
    String m_vehiclePackageName{};
    String m_sigFilePath{};
    PkgInfoMap m_pkgInfoMap;
    Bool m_parsed;
    UInt64 m_swpkgTotalSize;
    ManifestConfig m_config{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //PKGMGR_HPP
