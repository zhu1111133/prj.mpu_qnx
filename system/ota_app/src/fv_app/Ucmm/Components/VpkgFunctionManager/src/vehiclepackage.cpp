/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/vehiclepackage.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "vehiclepackage.hpp"
#include "tarwrapper.hpp"
#include "ucmmpath.hpp"
#include "fileUtility.hpp"
#include "zipUtility.hpp"
#include "aratypes.hpp"
#include <ostream>

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

using namespace bosch::bsw::ucmm::ARATypes; /*PRQA S 2519 EOF*/

namespace
{
inline std::string toString(const TransferIdType& tid)
{
    std::ostringstream out;
    out << "TransferID= ";
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(tid.begin(), tid.end(), [&out](TransferIdType::value_type v) { out << std::hex << static_cast<bosch::bsw::UInt32>(v) << " "; });
    return out.str();
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace ucmm
{
VPkg::VPkg(ComponentParameterRef& paraRef,
           PkgMgr::Ptr& pkgMgr,
           StepMgr& stepMgr,
           SubMgr& subMgr,
           const ARATypes::TransferIdType& transferId,
           std::uint64_t expectedBytes,
           std::uint64_t receivedBytes,
           std::uint64_t expectedBlock)
    : m_paraRef{paraRef}
    , m_manifestParser{paraRef, pkgMgr, stepMgr, subMgr}
    , m_transferId{transferId}
    , m_expectedBytes{expectedBytes}
    , m_receivedBytes{receivedBytes}
    , m_expectedBlock{expectedBlock}
    , m_resultOfRecovery{Status::NotInitialized}
{
    // ReopenVehiclePackage(); - should be done by client as the function is virtual, cannot call it from ctor
}

/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "function has to be virtual", true_no_defect); */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool VPkg::extract(VPkgFormat format)
{
    switch (format) {
    case VPkgFormat::Zip: {
        return extractZip();
    }
    // coco begin validated: extract() is only called with VPkgFormat::Zip by openVehiclePackage(). Tar format is deprecated and the default branch is defensive.
    case VPkgFormat::Tar: {
        return extractTar();
    }
    default: {
        Log_Error(m_paraRef.log) << "invalid vpkg format";
    }
    }
    return false;
    // coco end
}

// coco begin validated: extractTar() is never called; extract() only uses VPkgFormat::Zip. The #ifndef UNIT_TEST body depends on TarWrapper and real filesystem paths unavailable in UT.
Bool VPkg::extractTar() const
{
#ifndef UNIT_TEST
    const String workDirectory = ota_paths::UCMM_WORK_DIRECTORY;
    const String vpkgTar = ota_paths::VEHICLEPKG_TAR;
    const String signTar = ota_paths::SIGNEDCONTAINER_TAR;
    try {
        const String sValue{"*"};
        swupdate::arc::TarWrapper::extractGlob(vpkgTar, workDirectory, sValue);
        const Vector<swupdate::utl::File> files = swupdate::utl::getAllFilesAndDirs(workDirectory);
        if (files.size() == 0UL) {
            Log_Error(m_paraRef.log) << "VPkg::Extract: failed (output size is 0) on extraction of " << vpkgTar;
            return false;
            // return ara::core::Result<bool>::FromError(
            //     ara::ucm::pkgmgr::MakeErrorCode(ara::ucm::pkgmgr::UCMErrorDomainErrc::PackageInconsistent));
        }
    }
    catch (...) {
        Log_Error(m_paraRef.log) << "VPkg::Extract: failed on exception during extraction of " << vpkgTar;
        return false;
        // return ara::core::Result<bool>::FromError(
        //     ara::ucm::pkgmgr::MakeErrorCode(ara::ucm::pkgmgr::UCMErrorDomainErrc::InvalidPackageManifest));
    }

    Log_Debug(m_paraRef.log) << "VPkg::Extract: succeeded extracting" << vpkgTar << "to" << workDirectory;

    try {
        const String sValue{"*"};
        swupdate::arc::TarWrapper::extractGlob(signTar, workDirectory, sValue);
        const Vector<swupdate::utl::File> files = swupdate::utl::getAllFilesAndDirs(workDirectory);
        if (files.size() == 0UL) {
            Log_Error(m_paraRef.log) << "VPkg::Extract: failed on extraction of" << signTar;
            return false;
            //return ara::core::Result<bool>::FromError(
            //    ara::ucm::pkgmgr::MakeErrorCode(ara::ucm::pkgmgr::UCMErrorDomainErrc::PackageInconsistent));
        }
        if (!swupdate::utl::fileExists(ota_paths::MANIFEST_JSON)) {
            Log_Error(m_paraRef.log) << "VPkg::CheckAuthentication: failed to access manifest from " << signTar;
            return false;
            // return ara::core::Result<bool>::FromError(
            //     ara::ucm::pkgmgr::MakeErrorCode(ara::ucm::pkgmgr::UCMErrorDomainErrc::PackageInconsistent));
        }
    }
    catch (...) {
        Log_Error(m_paraRef.log) << "VPkg::CheckAuthentication: failed on exception during extraction data from"
                                 << signTar << "to" << workDirectory;
        return false;
        // return ara::core::Result<bool>::FromError(
        //     ara::ucm::pkgmgr::MakeErrorCode(ara::ucm::pkgmgr::UCMErrorDomainErrc::InvalidPackageManifest));
    }
    return true;
#else
    return false;
#endif
}
// coco end

Bool VPkg::extractZip() const
{
    String workDirectory = ota_paths::UCMM_WORK_DIRECTORY;
    String vpkgZip = ota_paths::VEHICLEPKG_ZIP;
    String signZip = ota_paths::SIGNEDCONTAINER_ZIP;
    swupdate::zip::DecompressHandler vpkgHandler(vpkgZip, workDirectory);
    if (vpkgHandler.decompress()) {
        Log_Info(m_paraRef.log) << "extracted files to " << vpkgHandler.getInfo();
    }
    else {
        Log_Error(m_paraRef.log) << "extracted files error: " << vpkgHandler.getInfo();
        return false;
    }

    Log_Debug(m_paraRef.log) << "VPkg::Extract: succeeded extracting" << vpkgZip << "to" << workDirectory;

    swupdate::zip::DecompressHandler signHandler(signZip, workDirectory);
    if (signHandler.decompress()) {
        Log_Info(m_paraRef.log) << "extracted files to " << signHandler.getInfo();
    }
    else {
        Log_Error(m_paraRef.log) << "extracted files error: " << signHandler.getInfo();
        return false;
    }

    if (!swupdate::utl::fileExists(ota_paths::MANIFEST_JSON)) {
        Log_Error(m_paraRef.log) << "VPkg::CheckAuthentication: failed to access manifest from " << signZip;
        return false;
    }

    Log_Debug(m_paraRef.log) << "VPkg::Extract: succeeded extracting" << signZip << "to" << workDirectory;

    return true;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool VPkg::checkAuthentication()
{
    // XXX check authentication
    Log_Debug(m_paraRef.log) << "VPkg::CheckAuthentication: successfully extracted data from " << ota_paths::SIGNEDCONTAINER_ZIP << " to "
                             << ota_paths::UCMM_WORK_DIRECTORY;
    return true;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool VPkg::parseAndLoad()
{
    const Bool err = m_manifestParser.loadConfigFile(ota_paths::MANIFEST_JSON);
    if (!err) {
        Log_Error(m_paraRef.log) << "VPkg::ParseAndLoad: failed to parse" << ota_paths::MANIFEST_JSON;
        return false;
        //const ara::core::ErrorDomain::SupportDataType kUcmErrSupportDataType{0};
        // return ara::core::Result<bool>::FromError(ara::ucm::pkgmgr::MakeErrorCode(
        //     ara::ucm::pkgmgr::UCMErrorDomainErrc::InvalidPackageManifest, kUcmErrSupportDataType));
    }
    Log_Debug(m_paraRef.log) << "VPkg::ParseAndLoad: successfully parsed" << ota_paths::MANIFEST_JSON;
    return true;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VPkg::reopenVehiclePackage()
{
    if (m_expectedBytes == 0U) {
        m_resultOfRecovery = Status::NoOngoingCampaign;
        Log_Debug(m_paraRef.log) << "VPkg::ReopenVehiclePackage: NoOngoingCampaign";
        return;  // no expected bytes => no ongoing campaign
    }

    // incomplete file => try to wait for the rest of the file
    if (m_expectedBytes != m_receivedBytes) {
        auto fileSize = swupdate::utl::fileGetSize(ota_paths::VEHICLEPKG_TAR);
        if (fileSize == m_expectedBytes) {
            // correct size
            m_resultOfRecovery = Status::SucceededWithIncompleteFile;
            Log_Debug(m_paraRef.log) << "VPkg::ReopenVehiclePackage: SucceededWithIncompleteFile, transferId =" << toString(m_transferId);
        }
        else {
            // incorrect size
            m_resultOfRecovery = Status::FailedWithIncompleteFile;
            Log_Debug(m_paraRef.log) << "VPkg::ReopenVehiclePackage: FailedWithIncompleteFile: expected size=" << m_expectedBytes
                                     << "but real size=" << fileSize;
        }
        return;  // incomplete file
    }

    // file is complete => perform usual operations as if the file is just received
    if (openVehiclePackage()) {
        m_resultOfRecovery = Status::SucceededWithCompleteFile;
    }
    else {
        m_resultOfRecovery = Status::FailedWithCompleteFile;
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool VPkg::openVehiclePackage()
{
    if (m_expectedBytes != m_receivedBytes) {
        // makes only sense if used directly without ReopenVehiclePackage
        // otherwise this condition is always false.

        m_resultOfRecovery = Status::FailedWithIncompleteFile;

        Log_Error(m_paraRef.log) << "VPkg::OpenVehiclePackage: FailedWithCompleteFile on Extract";
        return false;
        // return ara::core::Result<bool>::FromError(
        //     ara::ucm::pkgmgr::MakeErrorCode(ara::ucm::pkgmgr::UCMErrorDomainErrc::IncorrectSize));
    }

    Bool result = extract(VPkgFormat::Zip);
    if (!result) {
        m_resultOfRecovery = Status::FailedWithCompleteFile;
        Log_Error(m_paraRef.log) << "VPkg::OpenVehiclePackage: FailedWithCompleteFile on Extract";
        return result;
    }

    result = checkAuthentication();
    // coco begin validated: checkAuthentication() always returns true (no-op authentication check), so this failure path is unreachable.
    if (!result) {
        m_resultOfRecovery = Status::FailedWithCompleteFile;
        Log_Error(m_paraRef.log) << "VPkg::OpenVehiclePackage: FailedWithCompleteFile on CheckAuthentication";
        return result;
    }
    // coco end

    result = parseAndLoad();
    if (!result) {
        m_resultOfRecovery = Status::FailedWithCompleteFile;
        Log_Error(m_paraRef.log) << "VPkg::OpenVehiclePackage: FailedWithCompleteFile on ParseAndLoad";
        return result;
    }

    m_resultOfRecovery = Status::SucceededWithCompleteFile;
    Log_Debug(m_paraRef.log) << "VPkg::OpenVehiclePackage: SucceededWithCompleteFile";
    return true;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
