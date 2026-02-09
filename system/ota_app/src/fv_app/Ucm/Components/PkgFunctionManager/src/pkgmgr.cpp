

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

/// @file         src/app/Ucm/Components/FunctionManager/pkgmgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <unistd.h>
#include "pkgmgr.hpp"
#include "fileUtility.hpp"
#include "zipUtility.hpp"
#include "jsonHelper.hpp"
#include "commonpath.hpp"
#include "hashHelper.hpp"
#include <fstream>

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

//
//
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
Bool PkgMgr::parsePackage(swupdate::com::ErrorCode& errorCode)
{
    if (m_parsed) {
        return true;
    }
    // check root package exists
    Log_Info(m_paraRef.log) << "Checking package exists..."; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    if (!packageExists()) {
        Log_Error(m_paraRef.log) << getPackagePath() << " not exist"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        errorCode = swupdate::com::ErrorCode::PackageNotExist;
        return false;
    }

    // parse App manifest
    Log_Info(m_paraRef.log) << "parsing manifest"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    std::ignore = parseAppManifest();
    logManifest();
    storeConfig();
    // check disk space
    if (!checkSpace()) {
        errorCode = swupdate::com::ErrorCode::InsufficientSpace;
        return false;
    }

    // extract root package
    Log_Info(m_paraRef.log) << "Extracting package..."; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    if (!extractPackage()) {
        Log_Error(m_paraRef.log) << "can not extract package"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        errorCode = swupdate::com::ErrorCode::ExtractPackageFailed;
        return false;
    }

    // parse parameter manifest
    if (!parseParaManifest()) {
        Log_Error(m_paraRef.log) << "failed to parse parameter manifest"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        errorCode = swupdate::com::ErrorCode::InvalidPackageManifest;
        return false;
    }

    // parse soc manifest
    if (!parseSocManifest()) {
        Log_Error(m_paraRef.log) << "failed to parse soc manifest"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        errorCode = swupdate::com::ErrorCode::InvalidPackageManifest;
        return false;
    }

    logConfig();
    m_parsed = true;

    return true;
}

//
//
Bool PkgMgr::packageExists() const
{
    return swupdate::utl::fileExists(getPackagePath());
}

//
//
Bool PkgMgr::manifestExists() const
{
    return swupdate::utl::fileExists(getManifestPath());
}

//
//
UInt8 PkgMgr::getExtractPercent() const
{
    if (m_appConfig.needSpace == 0) {
        return 0;
    }
    const std::size_t extractedSize = swupdate::utl::dirGetSize(getPackageWorkPath());
    return static_cast<UInt8>((extractedSize * 100) / m_appConfig.needSpace);
}

//
//
Bool PkgMgr::extractPackage() const
{
    swupdate::zip::DecompressHandler handler(getPackagePath(), getPackageWorkPath());
    if (handler.decompress()) {
        Log_Info(m_paraRef.log) << "extracted files to " << handler.getInfo(); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    }
    else {
        Log_Error(m_paraRef.log) << "extracted files error: " << handler.getInfo(); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    return true;
}

//
//
Bool PkgMgr::extractManifest() const
{
    swupdate::zip::DecompressHandler handler(getPackagePath(), getPackageWorkPath());
    if (handler.decompress(ota_paths::UCM_MANIFEST_NAME)) {
        Log_Info(m_paraRef.log) << "extracted manifest to " << handler.getInfo(); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    }
    else {
        Log_Error(m_paraRef.log) << "extracted manifest error: " << handler.getInfo(); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }

    return true;
}

//
//
Bool PkgMgr::parseAppManifest()
{
    m_appConfig.reset();
    // cleanup first
    if (manifestExists()) {
        swupdate::utl::deleteFile(getManifestPath());
    }
    // extract manifest
    if (!extractManifest()) {
        return false;
    }

    if (!manifestExists()) {
        Log_Info(m_paraRef.log) << "manifest not exist"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    std::ifstream in;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    in.open(getManifestPath().c_str());
    if (!in.is_open()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << getManifestPath(); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        Poco::JSON::Object::Ptr updateManifestPtr = swupdate::util::json::getObject(objectPtr, "update_manifest");
        if (!updateManifestPtr.isNull()) {
            m_appConfig.needSpace = swupdate::util::json::getUInt64(updateManifestPtr, "totalsize");                               // bytes
            m_appConfig.enableRollback = static_cast<Bool>(swupdate::util::json::getUInt64(updateManifestPtr, "enablerollback"));  // 0 or 1
            m_appConfig.enableClone = static_cast<Bool>(swupdate::util::json::getUInt64(updateManifestPtr, "enableclone"));        // 0 or 1
            m_appConfig.artifactNum = swupdate::util::json::getUInt64(updateManifestPtr, "artifact_number");
            // get all artifacts
            Poco::JSON::Array::Ptr artifactsPtr = swupdate::util::json::getArray(updateManifestPtr, "artifacts");
            if (!artifactsPtr.isNull()) {
                for (const auto& item : *artifactsPtr) {
                    Poco::JSON::Object::Ptr itemPtr = swupdate::util::json::extract(item);
                    Artifact artifact{};
                    artifact.artifactType = str2ArtifactType(swupdate::util::json::get(itemPtr, "artifact_type"));
                    artifact.artifactPath = getPackageWorkPath() + "/" + swupdate::util::json::get(itemPtr, "artifact_address");
                    if (artifactValid(artifact)) {
                        m_appConfig.artifacts.push_back(artifact);
                    }
                    else {
                        return false;
                    }
                }
            }
            if (m_appConfig.artifactNum != m_appConfig.artifacts.size()) {
                Log_Error(m_paraRef.log) << "artifact number not equal to artifacts size, num: " << m_appConfig.artifactNum << ", size: " << m_appConfig.artifacts.size(); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
                return false;
            }
        }
        else {
            Log_Error(m_paraRef.log) << "updateManifestPtr null"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
            return false;
        }
    }
    else {
        Log_Error(m_paraRef.log) << "manifest format error"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    return true;
}

//
//
Bool PkgMgr::parseParaManifest()
{
    m_paraConfig.reset();
    String paraArtifactDir{};
    String paraManifestPath{};
    for (const auto& it : m_appConfig.artifacts) {
        if (it.artifactType == ArtifactType::kMasterSocParameter || it.artifactType == ArtifactType::kSlaveSocParameter) {
            paraArtifactDir = it.artifactPath;
            paraManifestPath = it.artifactPath + "/" + ota_paths::UCM_MANIFEST_NAME;
            break;
        }
    }
    if (paraArtifactDir.empty()) {
        // it is OK to have no parameter artifact
        return true;
    }

    if (!swupdate::utl::fileExists(paraManifestPath)) {
        Log_Info(m_paraRef.log) << paraManifestPath << " manifest not exist"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    std::ifstream in;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    in.open(paraManifestPath.c_str());
    if (!in.is_open()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << paraManifestPath; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        m_paraConfig.paraPkg.name = swupdate::util::json::get(objectPtr, "name");
        m_paraConfig.paraPkg.filePath = paraArtifactDir + "/" + m_paraConfig.paraPkg.name;
        m_paraConfig.paraPkg.fileSize = swupdate::util::json::getUInt64(objectPtr, "original_size");
        m_paraConfig.paraPkg.hash = swupdate::util::json::get(objectPtr, "hash");
        m_paraConfig.paraPkg.hashAlgorithm = swupdate::util::json::get(objectPtr, "hash_algorithm");
    }
    else {
        Log_Error(m_paraRef.log) << "objectPtr null" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return false;
    }
    return true;
}

//
//
Bool PkgMgr::parseSocManifest()
{
    m_socConfig.reset();
    String socArtifactDir{};
    String socManifestPath{};
    for (const auto& it : m_appConfig.artifacts) {
        if (it.artifactType == ArtifactType::kMasterSoc || it.artifactType == ArtifactType::kSlaveSoc) {
            socArtifactDir = it.artifactPath;
            socManifestPath = it.artifactPath + "/" + ota_paths::UCM_MANIFEST_NAME;
            break;
        }
    }
    if (socArtifactDir.empty()) {
        // it is OK to have no soc artifact
        return true;
    }

    if (!swupdate::utl::fileExists(socManifestPath)) {
        Log_Info(m_paraRef.log) << socManifestPath << " manifest not exist"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    std::ifstream in;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    in.open(socManifestPath.c_str());
    if (!in.is_open()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << socManifestPath; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        // get array "packages"
        swupdate::util::json::Array::Ptr packagesPtr = swupdate::util::json::getArray(objectPtr, "packages");
        if (!packagesPtr.isNull()) {
            for (const auto& item : *packagesPtr) {
                Poco::JSON::Object::Ptr itemPtr = swupdate::util::json::extract(item);
                SocPkg package{};
                package.type = swupdate::util::json::get(itemPtr, "type");  // "package" or "signature"
                package.filePath = socArtifactDir + "/" + swupdate::util::json::get(itemPtr, "filename");
                package.isFullPkg = static_cast<Bool>(swupdate::util::json::getUInt64(itemPtr, "full"));
                package.isSignedPkg = static_cast<Bool>(swupdate::util::json::getUInt64(itemPtr, "signed"));
                m_socConfig.packages.push_back(package);
            }
        }
        else {
            Log_Error(m_paraRef.log) << "empty array packages"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
            return false;
        }
    }
    else {
        Log_Error(m_paraRef.log) << "objectPtr null" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return false;
    }
    return true;
}

//
//
void PkgMgr::logManifest() const
{
    if (manifestExists()) {
        std::stringstream manifestInfo;
        swupdate::utl::printFile(manifestInfo, getManifestPath());
        Log_Info(m_paraRef.log) << "manifest:"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        Log_Info(m_paraRef.log) << manifestInfo.str(); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    }
}

//
//
void PkgMgr::logConfig() const
{
    Log_Info(m_paraRef.log) << "manifest totalsize: " << m_appConfig.needSpace; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    Log_Info(m_paraRef.log) << "manifest enablerollback: " << m_appConfig.enableRollback; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    Log_Info(m_paraRef.log) << "manifest enableclone: " << m_appConfig.enableClone; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    Log_Info(m_paraRef.log) << "manifest artifactnumber: " << m_appConfig.artifactNum /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    UInt16 i = 0;
    for (const auto& it : m_appConfig.artifacts) {
        Log_Info(m_paraRef.log) << "artifact " << i << ": "; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        Log_Info(m_paraRef.log) << "artifact type: " << it.artifactType; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        Log_Info(m_paraRef.log) << "artifact path: " << it.artifactPath; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        i++;
    }
    Log_Info(m_paraRef.log) << "parameter name: " << m_paraConfig.paraPkg.name; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    Log_Info(m_paraRef.log) << "parameter filePath: " << m_paraConfig.paraPkg.filePath; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    Log_Info(m_paraRef.log) << "parameter fileSize: " << m_paraConfig.paraPkg.fileSize; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    Log_Info(m_paraRef.log) << "parameter hash: " << m_paraConfig.paraPkg.hash; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    Log_Info(m_paraRef.log) << "parameter hashAlgorithm: " << m_paraConfig.paraPkg.hashAlgorithm; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
}

//
//
void PkgMgr::storeConfig() const
{
    OtaPersistence::setEnableClone(m_paraRef.persistence, static_cast<UInt16>(m_appConfig.enableClone));
    OtaPersistence::setEnableRollback(m_paraRef.persistence, static_cast<UInt16>(m_appConfig.enableRollback));
}

//
//
Bool PkgMgr::checkSpace() const
{
    if (m_appConfig.needSpace == 0) {
        Log_Info(m_paraRef.log) << "getting need space from manifest failed, skip checking space"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
    }
    else {
        UInt64 diskSpace = bosch::bsw::swupdate::utl::getDiskSpace(getPackageWorkPath());  // bytes
        const UInt64 needSpace = m_appConfig.needSpace + ota_const::EXTRA_SPACE;
        UInt32 counter = 0;
        // WORKAROUND: UCM might check space before OTAClient deletes app_1, app_2, app_3 and update.zip, try 3 times, OTAClient should have delete them
        while (diskSpace <= needSpace && counter < 3) {
            Log_Error(m_paraRef.log) << "try " << counter << ", not enough space, left " << diskSpace / (1024 * 1024) << " MB, need " << needSpace / (1024 * 1024) << " MB"; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
            std::ignore = sleep(3);
            sync();
            diskSpace = bosch::bsw::swupdate::utl::getDiskSpace(getPackageWorkPath());  // bytes
            counter++;
        }
        if (diskSpace <= needSpace) {
            return false;
        }
    }
    return true;
}

//
//
Bool PkgMgr::getEnableRollback() const
{
    if (m_parsed) {
        return m_appConfig.enableRollback;
    }
    UInt16 enableRollback = 0;
    enableRollback = OtaPersistence::getEnableRollback(m_paraRef.persistence, 0);
#ifdef TEST_ENABLE_ROLLBACK
    enableRollback = 1;
#endif
    return static_cast<Bool>(enableRollback);
}

//
//
Bool PkgMgr::artifactValid(const Artifact& artifact) const
{
    if (artifact.artifactType == ArtifactType::kUnknown) {
        Log_Error(m_paraRef.log) << "invalid artifact type " << static_cast<UInt32>(artifact.artifactType); /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    if (artifact.artifactPath.empty() || artifact.artifactPath == getPackageWorkPath() + "/") {
        Log_Error(m_paraRef.log) << "invalid artifact path " << artifact.artifactPath; /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */
        return false;
    }
    return true;
}

//
//
Vector<Artifact> PkgMgr::getArtifacts() const
{
    return m_appConfig.artifacts;
}

//
//
Bool PkgMgr::getArtifact(ArtifactType type, Artifact& artifact) const
{
    for (const auto& it : m_appConfig.artifacts) {
        if (type == it.artifactType) {
            artifact = it;
            return true;
        }
    }
    return false;
}

//
//
Bool PkgMgr::getParaZipFile(String& filePath) const
{
    filePath = m_paraConfig.paraPkg.filePath;
    return !filePath.empty();
}

//
//
Bool PkgMgr::getParaManifestFile(String& filePath) const
{
    filePath.clear();
    for (const auto& it : m_appConfig.artifacts) {
        if (it.artifactType == ArtifactType::kMasterSocParameter || it.artifactType == ArtifactType::kSlaveSocParameter) {
            filePath = it.artifactPath + "/" + ota_paths::UCM_MANIFEST_NAME;
            break;
        }
    }
    return !filePath.empty();
}

//
//
Bool PkgMgr::getSocZipFile(String& filePath, Bool full, Bool signedPkg) const
{
    filePath.clear();
    for (const auto& it : m_socConfig.packages) {
        std::ignore = signedPkg;
        if (it.isFullPkg == full /*&& it.isSignedPkg == signedPkg*/ && it.type == "package") {
            filePath = it.filePath;
        }
    }
    return !filePath.empty();
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

