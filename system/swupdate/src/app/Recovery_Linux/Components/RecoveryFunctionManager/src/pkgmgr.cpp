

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

/// @file         src/app/otaclient/Components/FunctionManager/pkgmgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "pkgmgr.hpp"

#include "commonconst.hpp"
#include "fileUtility.hpp"
#include "jsonHelper.hpp"
#include "recoverypath.hpp"
#include "tarwrapper.hpp"
#include "zipUtility.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
PkgMgr::PkgMgr(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
    , m_packageRootDir{}
    , m_vehiclePackageName{ota_paths::VIHICLE_PACKAGE_NAME}
    , m_pkgInfoMap{}
    , m_parsed{false}
    , m_swpkgTotalSize{0}
{
}

//
//
Bool PkgMgr::parsePackage()
{
    if (m_parsed) return true;

    if (m_packageRootDir.empty()) {
        String zipPath = OtaPersistence::getPackagePath(m_paraRef.persistence, "");
        if (zipPath.empty()) {
            Log_Error(m_paraRef.log) << "Package path empty";
            return false;
        }
        m_packageName = swupdate::utl::fileGetName(zipPath);
        m_packageRootDir = swupdate::utl::fileGetDir(zipPath);
        m_packageWorkDir = ota_paths::RECOVERY_WORK_DIR;
    }

    // check root package exists
    Log_Info(m_paraRef.log) << "Checking package exists...";
    if (!packageExists()) {
        Log_Error(m_paraRef.log) << getPackagePath() << " not exist";
        return false;
    }

    // prepare work dir
    if (!prepareDir()) {
        return false;
    }
    m_pkgInfoMap.clear();

    // parse manifest
    parseManifest();
    logConfig();
    // check disk space
    if (!checkSpace()) {
        return false;
    }

    setSwpkgTotalSize();

    // extract root package
    Log_Info(m_paraRef.log) << "Extracting package...";
    //m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 0);
    if (!extractPackage(PkgFormat::Zip)) {
        Log_Error(m_paraRef.log) << "can not extract package";
        return false;
    }
    //m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 100);

    Log_Info(m_paraRef.log) << "Checking vehicle package exists...";
    if (!vehiclePackageExists()) {
        Log_Error(m_paraRef.log) << getVehiclePackagePath() << " not exist";
        return false;
    }
    Log_Info(m_paraRef.log) << "Parsing vehicle package info...";
    if (!parseVehiclePackage()) {
        Log_Error(m_paraRef.log) << getVehiclePackagePath() << " parse error";
        return false;
    }
    m_parsed = true;
    return true;
}

//
//
UInt8 PkgMgr::getExtractPercent()
{
    if (m_swpkgTotalSize == 0) return 0;
    std::size_t extractedSize = swupdate::utl::dirGetSize(getPackageWorkPath());
    return static_cast<UInt8>((extractedSize * 100) / m_swpkgTotalSize);
}

//
//
Bool PkgMgr::extractPackage(PkgFormat format)
{
    switch (format) {
    case PkgFormat::Zip: {
        return extractZip();
        break;
    }
    case PkgFormat::Tar: {
        return extractTar();
        break;
    }
    default: {
        Log_Error(m_paraRef.log) << "invalid pkg format";
        return false;
    }
    }
    return true;
}

//
//
Bool PkgMgr::extractZip()
{
    // Sub DA post package.zip and signature file to a folder, for example /cache/update
    // PkgMgr extract package.zip to /cache/update/tmp
    // tmp folder contains Uvehiclepkg and software packages: cmMaster and UcmSlave
    // Following is an example for the directory structure
    // .
    // ├── package.zip
    // ├── signature
    // └── tmp
    //     └── package
    //         ├── UcmMaster
    //         ├── UcmSlave
    //         └── vehiclepkg
    swupdate::zip::DecompressHandler handler(getPackagePath(), getPackageWorkPath());
    if (handler.decompress()) {
        Log_Info(m_paraRef.log) << "extracted files to " << handler.getInfo();
    }
    else {
        Log_Error(m_paraRef.log) << "extracted files error: " << handler.getInfo();
        return false;
    }
    Vector<swupdate::utl::File> files = swupdate::utl::getAllFilesAndDirs(getPackageWorkPath());
    if (files.size() == 0) {
        Log_Error(m_paraRef.log) << "extracted package " << getPackagePath() << " failed";
        return false;
    }
    else {
        for (auto& it : files) {
            // the extracted dir holds all other packages, update m_packageWorkDir
            if (it.isDirectory()) {
                m_packageWorkDir = it.getPath();
                Log_Info(m_paraRef.log) << "update work path " << getPackageWorkPath();
                break;
            }
        }
    }
    return true;
}

//
//
Bool PkgMgr::extractTar()
{
    // Sub DA post package.tar and signature file to a folder, for example /cache/update
    // PkgMgr extract package.tar to /cache/update/tmp/package
    // package folder contains Uvehiclepkg and software packages: cmMaster and UcmSlave
    // Following is an example for the directory structure
    // .
    // ├── package.tar
    // ├── signature
    // └── tmp
    //     └── package
    //         ├── UcmMaster
    //         ├── UcmSlave
    //         └── vehiclepkg
    swupdate::arc::TarWrapper::extractGlob(getPackagePath(), getPackageWorkPath(), "*");
    Vector<swupdate::utl::File> files = swupdate::utl::getAllFilesAndDirs(getPackageWorkPath());
    if (files.size() == 0) {
        Log_Error(m_paraRef.log) << "extracted package " << getPackagePath() << " failed";
        return false;
    }
    else {
        for (auto& it : files) {
            // the extracted dir holds all other packages, update m_packageWorkDir
            if (it.isDirectory()) {
                m_packageWorkDir = it.getPath();
                Log_Info(m_paraRef.log) << "updated work path " << getPackageWorkPath();
                break;
            }
        }
    }
    return true;
}

//
//
Bool PkgMgr::extractManifest(PkgFormat format)
{
    switch (format) {
    case PkgFormat::Zip: {
        swupdate::zip::DecompressHandler handler(getPackagePath(), getPackageWorkPath());
        if (handler.decompress(ota_paths::UPDATE_MANIFEST_NAME)) {
            Log_Info(m_paraRef.log) << "extracted manifest to " << handler.getInfo();
        }
        else {
            Log_Error(m_paraRef.log) << "extracted manifest error: " << handler.getInfo();
            return false;
        }
        break;
    }
    case PkgFormat::Tar: {
        // not use tar any more
        Log_Error(m_paraRef.log) << "not support tar manifest";
        return false;
    }
    default: {
        Log_Error(m_paraRef.log) << "invalid pkg format";
        return false;
    }
    }
    return true;
}

//
//
Bool PkgMgr::parseManifest()
{
    m_config.reset();
    // extract manifest
    if (!extractManifest(PkgFormat::Zip)) {
        return false;
    }

    if (!manifestExists()) {
        Log_Info(m_paraRef.log) << "manifest not exist";
        return false;
    }
    std::ifstream in(getManifestPath().c_str());
    if (!in) {
        Log_Error(m_paraRef.log) << "can not open manifest " << getManifestPath();
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (objectPtr) {
        m_config.needSpace = swupdate::util::json::getUInt64(objectPtr, "totalsize");                               // bytes
        m_config.enableRollback = static_cast<Bool>(swupdate::util::json::getUInt64(objectPtr, "enablerollback"));  // 0 or 1
#ifdef TEST_ENABLE_ROLLBACK
        m_config.enableRollback = true;
#endif
    }
    else {
        Log_Error(m_paraRef.log) << "manifest format error";
        return false;
    }
    return true;
}

//
//
void PkgMgr::logConfig()
{
    Log_Info(m_paraRef.log) << "manifest totalsize: " << m_config.needSpace;
    Log_Info(m_paraRef.log) << "manifest enablerollback: " << m_config.enableRollback;
}

//
//
Bool PkgMgr::checkSpace()
{
    if (m_config.needSpace == 0) {
        Log_Info(m_paraRef.log) << "getting need space from manifest failed, skip checking space";
    }
    else {
        UInt64 diskSpace = bosch::bsw::swupdate::utl::getDiskSpace(getPackageWorkPath());  // bytes
        if (diskSpace <= (m_config.needSpace + ota_const::EXTRA_SPACE)) {
            Log_Error(m_paraRef.log) << "not enough space, left " << diskSpace / (1024 * 1024) << " MB, need " << (m_config.needSpace + ota_const::EXTRA_SPACE) / (1024 * 1024) << " MB";
            return false;
        }
    }
    return true;
}

//
//
void PkgMgr::setSwpkgTotalSize()
{
    m_swpkgTotalSize = m_config.needSpace;
    // we haven't extracted the pkg yet, this block not work
    // if (m_swpkgTotalSize == 0) {
    //     Vector<swupdate::utl::File> files = swupdate::utl::getAllFilesAndDirs(getPackageWorkPath());
    //     if (files.size() != 0) {
    //         for (auto& it : files) {
    //             if (it.isFile()) {
    //                 m_swpkgTotalSize += swupdate::utl::fileGetSize(it.getPath());
    //             }
    //         }
    //     }
    // }
}

//
//
String PkgMgr::getManifestPath() const
{
    return getPackageWorkPath() + "/" + ota_paths::UPDATE_MANIFEST_NAME;
}

//
//
Bool PkgMgr::packageExists()
{
    return swupdate::utl::fileExists(getPackagePath());
}

//
//
Bool PkgMgr::vehiclePackageExists()
{
    return swupdate::utl::fileExists(getVehiclePackagePath());
}

//
//
Bool PkgMgr::manifestExists()
{
    return swupdate::utl::fileExists(getManifestPath());
}

//
//
Bool PkgMgr::parseVehiclePackage()
{
    PkgInfo::Ptr pkgInfo = std::make_shared<PkgInfoTar>(m_paraRef, getVehiclePackagePath());
    if (!pkgInfo->open()) {
        Log_Error(m_paraRef.log) << getVehiclePackagePath() << " can not open";
    }
    m_pkgInfoMap[m_vehiclePackageName] = pkgInfo;
    return true;
}

//
//
PkgInfo::Ptr PkgMgr::getVehiclePackageInfo()
{
    return getSoftwarePackageInfo(m_vehiclePackageName);
}

//
//
PkgInfo::Ptr PkgMgr::getSoftwarePackageInfo(const String& swName)
{
    PkgInfo::Ptr pkgInfo;
    auto it = m_pkgInfoMap.find(swName);
    if (it != m_pkgInfoMap.end()) {
        pkgInfo = it->second;
    }
    else {
        String swPath = getSoftwarePackagePath(swName);
        // check exists
        if (!swupdate::utl::fileExists(swPath)) {
            Log_Error(m_paraRef.log) << swPath << " not exist";
        }
        else {
            pkgInfo = std::make_shared<PkgInfoTar>(m_paraRef, swPath);
            if (!pkgInfo->open()) {
                Log_Error(m_paraRef.log) << swPath << " can not open";
            }
            m_pkgInfoMap[swName] = pkgInfo;
        }
    }
    return pkgInfo;
}

//
//
void PkgMgr::removeSoftwarePackageInfo(const String& swName)
{
    m_pkgInfoMap.erase(swName);
}

//
//
void PkgMgr::removeSoftwarePackage(const String& swName)
{
    Log_Info(m_paraRef.log) << "Clean up " << getSoftwarePackagePath(swName);
    PkgInfo::Ptr pkgInfo = getSoftwarePackageInfo(swName);
    if (pkgInfo) {
        pkgInfo->close();
        pkgInfo->remove();
        removeSoftwarePackageInfo(swName);
    }
    else {
        swupdate::utl::deleteFile(getSoftwarePackagePath(swName));
    }
}

//
//
void PkgMgr::removeVehiclePackage()
{
    Log_Info(m_paraRef.log) << "Clean up " << getVehiclePackagePath();
    PkgInfo::Ptr pkgInfo = getVehiclePackageInfo();
    if (pkgInfo) {
        pkgInfo->close();
        pkgInfo->remove();
        removeSoftwarePackageInfo(m_vehiclePackageName);
    }
    else {
        swupdate::utl::deleteFile(getVehiclePackagePath());
    }
}

//
//
void PkgMgr::setPackagePath(const String& path)
{
    OtaPersistence::setPackagePath(m_paraRef.persistence, path);
    m_packageName = swupdate::utl::fileGetName(path);
    m_packageRootDir = swupdate::utl::fileGetDir(path);
    m_packageWorkDir = ota_paths::RECOVERY_WORK_DIR;
}

//
//
void PkgMgr::setSigFilePath(const String& path)
{
    m_sigFilePath = path;
}

//
//
Bool PkgMgr::prepareDir()
{
    // Create work dir, clean up first
    Log_Info(m_paraRef.log) << "Creating work dir...";

    String baseDir = ota_paths::BASE_DIR;
    String recoveryDir = ota_paths::RECOVERY_DIR;
    if (!swupdate::utl::dirExists(baseDir)) {
        Log_Info(m_paraRef.log) << "Creating base dir " << baseDir;
        if (!swupdate::utl::createDir(baseDir)) {
            Log_Error(m_paraRef.log) << "Failed to create base dir " << baseDir;
            return false;
        }
    }
    if (swupdate::utl::dirExists(recoveryDir)) {
        Log_Info(m_paraRef.log) << recoveryDir << " exists, remove it";
        swupdate::utl::deleteAllFiles(recoveryDir);
    }
    if (!swupdate::utl::createDir(recoveryDir)) {
        Log_Error(m_paraRef.log) << "can not create dir " << recoveryDir;
        return false;
    }
    if (!swupdate::utl::createDir(getPackageWorkPath())) {
        Log_Error(m_paraRef.log) << "can not create dir " << getPackageWorkPath();
        return false;
    }
    return true;
}

//
//
void PkgMgr::cleanup()
{
    m_pkgInfoMap.clear();
    // if (!(getPackageWorkPath().empty() || getPackageWorkPath() == "/")) {
    //     Log_Info(m_paraRef.log) << "Clean up " << getPackageWorkPath();
    //     swupdate::utl::deleteAllFiles(getPackageWorkPath());
    // }
    // if (!(getPackagePath().empty() || getPackagePath() == "/")) {
    //     Log_Info(m_paraRef.log) << "Clean up " << getPackagePath();
    //     swupdate::utl::deleteFile(getPackagePath());
    // }
    m_parsed = false;
}

Vector<UInt8> PkgMgr::getSigVec() const
{
    Vector<UInt8> sigVec{};

    if (swupdate::utl::fileExists(m_sigFilePath)) {
        std::fstream fs{m_sigFilePath.c_str(), std::ofstream::binary | std::ofstream::in};
        if (fs) {
            fs.seekg(0, fs.end);
            UInt64 length = fs.tellg();
            fs.seekg(0, fs.beg);

            char* buffer = new char[length];
            fs.read(buffer, length);
            fs.close();

            sigVec.assign(buffer, buffer + length);
            delete[] buffer;
            fs.close();
        }
    }
    return sigVec;
}
bool PkgMgr::parseSigFile(const String& text_path, const String& dest_path) const
{
    if (!swupdate::utl::fileExists(text_path)) {
        Log_Error(m_paraRef.log) << "rsa file not exist " << text_path;
        return false;
    }

    std::fstream fs(text_path.c_str(), std::ofstream::in);
    std::stringstream ss;
    Vector<UInt8> sigVec{};
    while (!fs.eof()) {
        char buff[6] = {0};
        fs.read(buff, 6);

        std::string str_buff{buff};

        if (str_buff.substr(0, 2) == "0x" && str_buff.length() >= 4) {
            std::string str_hex = str_buff.substr(2, 2);
            UInt8 ihex = static_cast<UInt8>(std::stoi(str_hex, nullptr, 16));
            sigVec.emplace_back(ihex);
        }
    }
    fs.close();

    std::fstream fs_sig_file(dest_path.c_str(), std::ofstream::out | std::ofstream::binary | std::ofstream::trunc);
    if (fs_sig_file) {
        fs_sig_file.write((char*)sigVec.data(), sigVec.size());
    }
    fs_sig_file.close();

    return true;
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
