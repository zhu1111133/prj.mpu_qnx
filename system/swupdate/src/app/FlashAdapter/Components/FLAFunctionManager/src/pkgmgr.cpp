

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/pkgmgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "pkgmgr.hpp"
#include "fileUtility.hpp"
#include "tarwrapper.hpp"
#include "zipUtility.hpp"
#include "jsonHelper.hpp"
#include "commonconst.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::utl::getDiskSpace;

PkgMgr::PkgMgr(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
{
}

Bool PkgMgr::prepareDir() const
{
    // Create work dir, clean up first
    Log_Info(m_paraRef.log) << "Creating work dir...";

    String baseDir = ota_paths::BASE_DIR;
    String flaDir = ota_paths::FLA_DIR;
    String workDir = ota_paths::FLA_WORK_DIRECTORY;
    String revertDir = ota_paths::FLA_REVERT_WORK_DIRECTORY;
    String parameterDir = ota_paths::PARAMETER_REVERT_WORK_DIRECTORY;
    if (!swupdate::utl::dirExists(baseDir)) {
        Log_Info(m_paraRef.log) << "Creating base dir " << baseDir;
        // createPath() would create multiple folders if they do not exist
        if (!swupdate::utl::createPath((baseDir + "/txt").c_str())) {
            Log_Error(m_paraRef.log) << "Failed to create base dir " << baseDir;
            return false;
        }
    }
    if (swupdate::utl::dirExists(flaDir)) {
        Log_Info(m_paraRef.log) << flaDir << " exists, remove it";
        swupdate::utl::deleteAllFiles(flaDir);
    }
    if (!swupdate::utl::createPath((flaDir + "/txt").c_str())) {
        Log_Error(m_paraRef.log) << "can not create dir " << flaDir;
        return false;
    }
    if (!swupdate::utl::createPath((workDir + "/txt").c_str())) {
        Log_Error(m_paraRef.log) << "can not create dir " << workDir;
        return false;
    }
    if (!swupdate::utl::createPath((revertDir + "/txt").c_str())) {
        Log_Error(m_paraRef.log) << "can not create dir " << revertDir;
        return false;
    }
    if (!swupdate::utl::createPath((parameterDir + "/txt").c_str())) {
        Log_Error(m_paraRef.log) << "can not create dir " << parameterDir;
        return false;
    }
    return true;
}

/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
Bool PkgMgr::parsePackage(UpdaterPkgType pkgType, swupdate::com::ErrorCode& errorCode)
{
    if (m_parsed) {
        return true;
    }
    m_pkgType = pkgType;

    // check root package exists
    Log_Info(m_paraRef.log) << "Checking package exists...";
    if (!app3PackageExists()) {
        Log_Error(m_paraRef.log) << getApp3File() << " not exist";
        errorCode = swupdate::com::ErrorCode::PackageNotExist;
        return false;
    }

    // parse manifest
    std::ignore = parseApp3Manifest();
    // check disk space
    if (!checkSpace()) {
        errorCode = swupdate::com::ErrorCode::InsufficientSpace;
        return false;
    }

    // extract root package
    Log_Info(m_paraRef.log) << "Extracting package...";
    if (!extractApp3Package()) {
        Log_Error(m_paraRef.log) << "failed to extract package";
        errorCode = swupdate::com::ErrorCode::ExtractPackageFailed;
        return false;
    }

    // parse master mcu manifest
    if (!parseMasterMcuManifest()) {
        Log_Error(m_paraRef.log) << "failed to parse master mcu manifest";
        errorCode = swupdate::com::ErrorCode::InvalidPackageManifest;
        return false;
    }

    // parse slave manifest
    if (!parseSlaveMcuManifest()) {
        Log_Error(m_paraRef.log) << "failed parse slave mcu manifest";
        errorCode = swupdate::com::ErrorCode::InvalidPackageManifest;
        return false;
    }

    // parse eth manifest
    if (!parseEthManifest()) {
        Log_Error(m_paraRef.log) << "failed parse eth manifest";
        errorCode = swupdate::com::ErrorCode::InvalidPackageManifest;
        return false;
    }
    if (pkgType == UpdaterPkgType::Normal) {
        // set a flag in persistence to indicate that we need to backup parameter pkg in finish stage, we don't want to re-parse the app_3 again...
        OtaPersistence::setHasParameterPkg(m_paraRef.persistence, hasParameterPkgInApp3());
    }

    m_parsed = true;

    return true;
}

Bool PkgMgr::checkSpace() const
{
    if (m_app3Config.needSpace == 0) {
        Log_Info(m_paraRef.log) << "getting need space from manifest failed, skip checking space";
    }
    else {
        const UInt64 diskSpace = bosch::bsw::swupdate::utl::getDiskSpace(getApp3WorkDir());  // bytes
        if (diskSpace <= (m_app3Config.needSpace + ota_const::EXTRA_SPACE)) {
            Log_Error(m_paraRef.log) << "not enough space, left " << diskSpace / (1024 * 1024) << " MB, need " << (m_app3Config.needSpace + ota_const::EXTRA_SPACE) / (1024 * 1024) << " MB";
            return false;
        }
    }
    return true;
}

Bool PkgMgr::backupParameterPkgExists() const
{
    return swupdate::utl::fileExists(getRevertParameterApp3File());
}

void PkgMgr::backupParameterPkg() const
{
    // backup the app_3 only if it contains parameter package
    const Bool hasParaPkg = OtaPersistence::getHasParameterPkg(m_paraRef.persistence, false);
    if (hasParaPkg) {
        Log_Info(m_paraRef.log) << "backup parameter pkg";
        // remove first
        if (backupParameterPkgExists()) {
            swupdate::utl::deleteFile(getRevertParameterApp3File());
        }
        else {
            std::ignore = swupdate::utl::createPath(getRevertParameterApp3File().c_str());
        }
        // backup the whole app_3 now
        swupdate::utl::copyFile(getNormalApp3File().c_str(), getRevertParameterApp3File().c_str());
        if (backupParameterPkgExists()) {
            Log_Info(m_paraRef.log) << "Backup to " << getRevertParameterApp3File() << " succeed";
        }
        else {
            Log_Info(m_paraRef.log) << "Backup to " << getRevertParameterApp3File() << " failed";
        }
    }
    else {
        Log_Info(m_paraRef.log) << "no parameter pkg, no need to backup";
    }
}

void PkgMgr::clear()
{
    m_app3Config.reset();
    m_masterMcuConfig.reset();
    m_slaveMcuConfig.reset();
    m_ethConfig.reset();
    m_pkgType = UpdaterPkgType::Unknown;
    m_parsed = false;
}

Bool PkgMgr::checkHash(const String& filePath, const String& hash, const String& hashAlgorithm)
{
    Log_Debug(m_paraRef.log) << "checking hash for " << filePath << " " << hashAlgorithm;
    swupdate::utl::HashHelper::Algorithm algorithm{swupdate::utl::HashHelper::Algorithm::SHA256};
    if (m_str2Algorithm.count(hashAlgorithm) != 0) {
        algorithm = m_str2Algorithm[hashAlgorithm];
    }
    else {
        Log_Error(m_paraRef.log) << "not support hash algorithm " << hashAlgorithm;
        return false;
    }
    const swupdate::utl::HashHelper hashHelper{filePath, algorithm};
    String realHash = hashHelper.getHash();
    if (realHash != hash) {
        Log_Error(m_paraRef.log) << filePath << " hash check failed, real value " << realHash << ", expected " << hash;
        return false;
    }
    else {
        Log_Debug(m_paraRef.log) << filePath << " hash check succeed";
    }

    return true;
}

Bool PkgMgr::hasParameterPkgInApp3() const
{
    for (const auto& it : m_masterMcuConfig.packages) {
        // 0x03 is parameter package
        if (it.type == "0x03") {
            return true;
        }
    }
    for (const auto& it : m_slaveMcuConfig.packages) {
        // 0x03 is parameter package
        if (it.type == "0x03") {
            return true;
        }
    }
    Log_Debug(m_paraRef.log) << "no parameter pkg to backup";
    return false;
}

Bool PkgMgr::getEcuUpdatePkgPath(ArtifactType artifactType, Vector<Map<String, String>>& vPkgPath) const
{
    STUB;
    if (artifactType == ArtifactType::Ethnet) {
        return getEthUpdatePkgPath(vPkgPath);
    }
    else if (artifactType == ArtifactType::MasterMcu) {
        return getMcuUpdatePkgPath(m_masterMcuConfig, vPkgPath);
    }
    else if (artifactType == ArtifactType::SlaveMcu) {
        return getMcuUpdatePkgPath(m_slaveMcuConfig, vPkgPath);
    }
    else {
        return false;
    }
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
Bool PkgMgr::getMcuUpdatePkgPath(const McuManifestConfig& config, Vector<Map<String, String>>& vPkgPath) const
{
    Bool found{false};
    for (const auto& it : config.packages) {
        const Map<String, String> pkg = {{it.type, it.filePath}};
        vPkgPath.push_back(pkg);
        found = true;
    }
    return found;
}

Bool PkgMgr::getBackupParameterPkgPath(ArtifactType artifactType, Vector<Map<String, String>>& vPkgPath) const
{
    Bool found{false};
    if (artifactType == ArtifactType::MasterMcu) {
        for (const auto& it : m_masterMcuConfig.packages) {
            // 0x03 is parameter package
            if (it.type == "0x03") {
                const Map<String, String> pkg = {{it.type, it.filePath}};
                vPkgPath.push_back(pkg);
                found = true;
            }
        }
    }
    else if (artifactType == ArtifactType::SlaveMcu) {
        for (const auto& it : m_slaveMcuConfig.packages) {
            // 0x03 is parameter package
            if (it.type == "0x03") {
                const Map<String, String> pkg = {{it.type, it.filePath}};
                vPkgPath.push_back(pkg);
                found = true;
            }
        }
    }
    else {
        return false;
    }
    return found;
}

Bool PkgMgr::getEthUpdatePkgPath(Vector<Map<String, String>>& vPkgPath) const
{
    Bool found{false};
    for (const auto& it : m_ethConfig.packages) {
        const Map<String, String> pkg = {{it.security, it.filePath}};
        vPkgPath.push_back(pkg);
        found = true;
    }
    return found;
}

UInt64 PkgMgr::getArtifactNumber() const
{
    return m_app3Config.artifactNum;
}

String PkgMgr::getApp3WorkDir() const
{
    if (m_pkgType == UpdaterPkgType::Normal) {
        return getNormalWorkDir();
    }
    else if (m_pkgType == UpdaterPkgType::BackUp) {
        return getRevertWorkDir();
    }
    else if (m_pkgType == UpdaterPkgType::BackUpParam) {
        return getRevertParameterWorkDir();
    }
    else {
        return "";
    }
}

String PkgMgr::getApp3File() const
{
    if (m_pkgType == UpdaterPkgType::Normal) {
        return getNormalApp3File();
    }
    else if (m_pkgType == UpdaterPkgType::BackUp) {
        return getRevertApp3File();
    }
    else if (m_pkgType == UpdaterPkgType::BackUpParam) {
        return getRevertParameterApp3File();
    }
    else {
        return "";
    }
}

String PkgMgr::getApp3ManifestFile() const
{
    return getApp3WorkDir() + "/" + ota_paths::FLA_MANIFEST_NAME;
}

Bool PkgMgr::app3PackageExists() const
{
    return swupdate::utl::fileExists(getApp3File());
}

Bool PkgMgr::app3ManifestExists() const
{
    return swupdate::utl::fileExists(getApp3ManifestFile());
}

Bool PkgMgr::extractApp3Package() const
{
    swupdate::zip::DecompressHandler handler(getApp3File(), getApp3WorkDir());
    if (handler.decompress()) {
        Log_Info(m_paraRef.log) << "extracted files to " << handler.getInfo();
    }
    else {
        Log_Error(m_paraRef.log) << "extracted files error: " << handler.getInfo();
        return false;
    }
    return true;
}

Bool PkgMgr::extractApp3Manifest() const
{
    swupdate::zip::DecompressHandler handler(getApp3File(), getApp3WorkDir());
    if (handler.decompress(ota_paths::FLA_MANIFEST_NAME)) {
        Log_Info(m_paraRef.log) << "extracted manifest to " << handler.getInfo();
    }
    else {
        Log_Error(m_paraRef.log) << "extracted manifest error: " << handler.getInfo();
        return false;
    }

    return true;
}

Bool PkgMgr::parseApp3Manifest()
{
    m_app3Config.reset();
    // cleanup first
    if (app3ManifestExists()) {
        swupdate::utl::deleteFile(getApp3ManifestFile());
    }
    // extract manifest
    if (!extractApp3Manifest()) {
        return false;
    }

    if (!app3ManifestExists()) {
        Log_Info(m_paraRef.log) << "app3 manifest not exist";
        return false;
    }
    std::ifstream in(getApp3ManifestFile().c_str());
    if (!in.good()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << getApp3ManifestFile();
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        Poco::JSON::Object::Ptr updateManifestPtr = swupdate::util::json::getObject(objectPtr, "update_manifest");
        if (!updateManifestPtr.isNull()) {
            m_app3Config.needSpace = swupdate::util::json::getUInt64(updateManifestPtr, "totalsize");                               // bytes
            m_app3Config.enableRollback = static_cast<Bool>(swupdate::util::json::getUInt64(updateManifestPtr, "enablerollback"));  // 0 or 1
            m_app3Config.enableClone = static_cast<Bool>(swupdate::util::json::getUInt64(updateManifestPtr, "enableclone"));        // 0 or 1
            m_app3Config.artifactNum = swupdate::util::json::getUInt64(updateManifestPtr, "artifact_number");
            // get all artifacts
            Poco::JSON::Array::Ptr artifactsPtr = swupdate::util::json::getArray(updateManifestPtr, "artifacts");
            if (!artifactsPtr.isNull()) {
                for (const auto& item : *artifactsPtr) {
                    Poco::JSON::Object::Ptr itemPtr = swupdate::util::json::extract(item);
                    Artifact artifact{};
                    artifact.artifactType = str2ArtifactType(swupdate::util::json::get(itemPtr, "artifact_type"));
                    artifact.artifactPath = getApp3WorkDir() + "/" + swupdate::util::json::get(itemPtr, "artifact_address");
                    if (artifactValid(artifact)) {
                        m_app3Config.artifacts.push_back(artifact);
                    }
                    else {
                        return false;
                    }
                }
            }
            if (m_app3Config.artifactNum != m_app3Config.artifacts.size()) {
                Log_Error(m_paraRef.log) << "artifact number not equal to artifacts size, num: " << m_app3Config.artifactNum << ", size: " << m_app3Config.artifacts.size();
                return false;
            }
        }
        else {
            Log_Error(m_paraRef.log) << "updateManifestPtr null";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "manifest format error";
        return false;
    }
    return true;
}

Bool PkgMgr::parseMasterMcuManifest()
{
    for (const auto& it : m_app3Config.artifacts) {
        if (it.artifactType == ArtifactType::MasterMcu) {
            return parseMcuManifest(it.artifactPath, it.artifactPath + "/" + ota_paths::FLA_MANIFEST_NAME, m_masterMcuConfig);
        }
    }
    // it is OK to have no master mcu artifact
    return true;
}

Bool PkgMgr::parseSlaveMcuManifest()
{
    for (const auto& it : m_app3Config.artifacts) {
        if (it.artifactType == ArtifactType::SlaveMcu) {
            return parseMcuManifest(it.artifactPath, it.artifactPath + "/" + ota_paths::FLA_MANIFEST_NAME, m_slaveMcuConfig);
        }
    }
    //  it is OK to have no slave mcu artifact
    return true;
}

Bool PkgMgr::parseMcuManifest(const String& artifactPath, const String& manifestPath, McuManifestConfig& config)
{
    config.reset();
    if (!swupdate::utl::fileExists(manifestPath)) {
        Log_Info(m_paraRef.log) << manifestPath << " manifest not exist";
        return false;
    }
    std::ifstream in(manifestPath.c_str());
    if (!in.good()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << manifestPath;
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        // get array "packages"
        swupdate::util::json::Array::Ptr packagesPtr = swupdate::util::json::getArray(objectPtr, "packages");
        if (!packagesPtr.isNull()) {
            for (const auto& item : *packagesPtr) {
                Poco::JSON::Object::Ptr itemPtr = swupdate::util::json::extract(item);
                McuPkg package{};
                package.name = swupdate::util::json::get(itemPtr, "name");
                //package.type = str2McuPackageType(swupdate::util::json::get(itemPtr, "type"));
                package.type = swupdate::util::json::get(itemPtr, "type");  // "0x01" "0x02" or "0x03"
                package.ignore = static_cast<Bool>(swupdate::util::json::getUInt64(itemPtr, "ignore"));
                package.filePath = artifactPath + "/" + swupdate::util::json::get(itemPtr, "filename");
                package.version = swupdate::util::json::get(itemPtr, "version");
                package.moduleType = swupdate::util::json::get(itemPtr, "module_type");
                package.hash = swupdate::util::json::get(itemPtr, "hash");                     // optional
                package.hashAlgorithm = swupdate::util::json::get(itemPtr, "hash_algorithm");  // optional

                // check hash if needed
                Bool hashPassed{true};
                if (!package.hash.empty() && !package.hashAlgorithm.empty()) {
                    hashPassed = checkHash(package.filePath, package.hash, package.hashAlgorithm);
                }
                if (hashPassed) {
                    config.packages.push_back(package);
                }
                else {
                    return false;
                }
            }
        }
        else {
            Log_Error(m_paraRef.log) << "empty array packages";
            return false;
        }
    }
    else {
        Log_Error(m_paraRef.log) << "objectPtr null";
        return false;
    }
    return true;
}

Bool PkgMgr::parseEthManifest()
{
    m_ethConfig.reset();
    String ethArtifactDir{};
    String ethManifestPath{};
    for (const auto& it : m_app3Config.artifacts) {
        if (it.artifactType == ArtifactType::Ethnet) {
            ethArtifactDir = it.artifactPath;
            ethManifestPath = it.artifactPath + "/" + ota_paths::FLA_MANIFEST_NAME;
            break;
        }
    }
    if (ethArtifactDir.empty()) {
        // it is OK to have no ethnet artifact
        return true;
    }

    if (!swupdate::utl::fileExists(ethManifestPath)) {
        Log_Info(m_paraRef.log) << ethManifestPath << " manifest not exist";
        return false;
    }
    std::ifstream in(ethManifestPath.c_str());
    if (!in.good()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << ethManifestPath;
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        // get array "packages"
        swupdate::util::json::Array::Ptr packagesPtr = swupdate::util::json::getArray(objectPtr, "packages");
        if (!packagesPtr.isNull()) {
            for (const auto& item : *packagesPtr) {
                Poco::JSON::Object::Ptr itemPtr = swupdate::util::json::extract(item);
                EthPkg package{};
                package.partNumber = swupdate::util::json::get(itemPtr, "part number");
                package.name = swupdate::util::json::get(itemPtr, "name");
                package.filePath = ethArtifactDir + "/" + swupdate::util::json::get(itemPtr, "filename");
                package.security = swupdate::util::json::get(itemPtr, "security");  // "Y" or "N"
                package.deliveryDate = swupdate::util::json::get(itemPtr, "delivery date");
                package.moduleType = swupdate::util::json::get(itemPtr, "module_type");
                package.hash = swupdate::util::json::get(itemPtr, "hash");                     // optional
                package.hashAlgorithm = swupdate::util::json::get(itemPtr, "hash_algorithm");  // optional

                // check hash if needed
                Bool hashPassed{true};
                if (!package.hash.empty() && !package.hashAlgorithm.empty()) {
                    hashPassed = checkHash(package.filePath, package.hash, package.hashAlgorithm);
                }
                if (hashPassed) {
                    m_ethConfig.packages.push_back(package);
                }
                else {
                    return false;
                }
            }
        }
        else {
            Log_Error(m_paraRef.log) << "empty array packages";
            return false;
        }
    }
    else {
        Log_Error(m_paraRef.log) << "objectPtr null";
        return false;
    }
    return true;
}

//
//
Bool PkgMgr::artifactValid(const Artifact& artifact) const
{
    if (artifact.artifactType == ArtifactType::Unknown) {
        Log_Error(m_paraRef.log) << "invalid artifact type " << static_cast<UInt32>(artifact.artifactType);
        return false;
    }
    if (artifact.artifactPath.empty() || artifact.artifactPath == getApp3WorkDir() + "/") {
        Log_Error(m_paraRef.log) << "invalid artifact path " << artifact.artifactPath;
        return false;
    }
    return true;
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
