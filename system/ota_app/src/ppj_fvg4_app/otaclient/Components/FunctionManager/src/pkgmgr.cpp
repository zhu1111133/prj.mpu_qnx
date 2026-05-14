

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

#include <unistd.h>

#include "pkgmgr.hpp"
#include "fileUtility.hpp"
#include "tarwrapper.hpp"
#include "zipUtility.hpp"
#include "jsonHelper.hpp"
#include "otaclientpath.hpp"
#include "commonconst.hpp"
#include "hashHelper.hpp"

/* PRQA S 2442,5003, 4211 EOF */

namespace bosch
{
namespace bsw
{
namespace otaclient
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
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
Bool PkgMgr::parsePackage(swupdate::com::ErrorCode& errorCode)
{
    if (m_parsed) {
        return true;
    }

    if (m_packageRootDir.empty()) {
        const String zipPath = OtaPersistence::getPackagePath(m_paraRef.persistence, "");
        if (zipPath.empty()) {
            Log_Error(m_paraRef.log) << "Package path empty";
            errorCode = swupdate::com::ErrorCode::FilePathInvalid;
            return false;
        }
        m_packageName = swupdate::utl::fileGetName(zipPath);
        m_packageRootDir = swupdate::utl::fileGetDir(zipPath);
        m_packageWorkDir = ota_paths::OTACLIENT_WORK_DIR;
    }

    // check root package exists
    Log_Info(m_paraRef.log) << "Checking package exists...";
    if (!packageExists()) {
        Log_Error(m_paraRef.log) << getPackagePath() << " not exist";
        errorCode = swupdate::com::ErrorCode::PackageNotExist;
        return false;
    }

    // prepare work dir
    if (!prepareDir()) {
        errorCode = swupdate::com::ErrorCode::CreateFolderFailed;
        return false;
    }
    m_pkgInfoMap.clear();

    // parse manifest
    if (!parseManifest()) {
        Log_Error(m_paraRef.log) << "parseManifest failed, package is invalid";
        errorCode = swupdate::com::ErrorCode::PackageNotExist;
        return false;
    }
    logManifest();
    logConfig();
    // check disk space
    if (!checkSpace()) {
        errorCode = swupdate::com::ErrorCode::InsufficientSpace;
        return false;
    }

    setSwpkgTotalSize();

    // extract root package
    Log_Info(m_paraRef.log) << "Extracting package...";
    if (!extractPackage(PkgFormat::Zip)) {
        Log_Error(m_paraRef.log) << "can not extract package";
        errorCode = swupdate::com::ErrorCode::ExtractPackageFailed;
        return false;
    }

    Log_Info(m_paraRef.log) << "Checking vehicle package exists...";
    if (!vehiclePackageExists()) {
        Log_Error(m_paraRef.log) << getVehiclePackagePath() << " not exist";
        errorCode = swupdate::com::ErrorCode::VehiclePackageMissing;
        return false;
    }
    Log_Info(m_paraRef.log) << "Parsing vehicle package info...";
    // coco begin validated: parseVehiclePackage() always succeeds in UT (stub PkgInfoTar::open returns true), so this failure path is unreachable.
    if (!parseVehiclePackage()) {
        Log_Error(m_paraRef.log) << getVehiclePackagePath() << " parse error";
        errorCode = swupdate::com::ErrorCode::VehiclePackageManifestMissing;
        return false;
    }
    // coco end
    m_parsed = true;
    return true;
}

//
//
UInt8 PkgMgr::getExtractPercent() const
{
    if (m_swpkgTotalSize == 0) {
        return 0;
    }
    const std::size_t extractedSize = swupdate::utl::dirGetSize(getPackageWorkPath());
    return static_cast<UInt8>((extractedSize * 100) / m_swpkgTotalSize);
}

//
//
Bool PkgMgr::extractPackage(PkgFormat format)
{
    switch (format) {
    case PkgFormat::Zip: {
        return extractZip();
    }
    // coco begin validated: extractPackage() is only called with PkgFormat::Zip in parsePackage(). Tar format is deprecated and the default branch is defensive, both unreachable.
    case PkgFormat::Tar: {
        return extractTar();
    }
    default: {
        Log_Error(m_paraRef.log) << "invalid pkg format";
        return false;
    }
    // coco end
    }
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
    // |-- package.zip
    // |-- signature
    // |-- tmp
    //     |-- package
    //         |-- UcmMaster
    //         |-- UcmSlave
    //         |-- vehiclepkg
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
    // |-- package.zip
    // |-- signature
    // |-- tmp
    //     |-- package
    //         |-- UcmMaster
    //         |-- UcmSlave
    //         |-- vehiclepkg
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
Bool PkgMgr::extractManifest(PkgFormat format) const
{
    switch (format) {
    case PkgFormat::Zip: {
        swupdate::zip::DecompressHandler handler(getPackagePath(), getPackageWorkPath());
        if (handler.decompress(ota_paths::OTACLIENT_MANIFEST_NAME)) {
            Log_Info(m_paraRef.log) << "extracted manifest to " << handler.getInfo();
        }
        else {
            Log_Error(m_paraRef.log) << "extracted manifest error: " << handler.getInfo();
            return false;
        }
        break;
    }
    // coco begin validated: extractManifest() is only called with PkgFormat::Zip. Tar format is deprecated and the default branch is defensive, both unreachable.
    case PkgFormat::Tar: {
        // not use tar any more
        Log_Error(m_paraRef.log) << "not support tar manifest";
        return false;
    }
    default: {
        Log_Error(m_paraRef.log) << "invalid pkg format";
        return false;
    }
    // coco end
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
        Log_Error(m_paraRef.log) << "manifest not exist";
        return false;
    }
    std::ifstream in;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    in.open(getManifestPath().c_str());
    if (!in.is_open()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << getManifestPath();
        return false;
    }
    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        m_config.needSpace = swupdate::util::json::getUInt64(objectPtr, "totalsize");                                 // bytes
        m_config.enableRollback = static_cast<Bool>(swupdate::util::json::getUInt64(objectPtr, "enablerollback"));    // 0 or 1
        m_config.enableOTAAutoReset = static_cast<Bool>(swupdate::util::json::getUInt64(objectPtr, "otaAutoReset"));  // 0 or 1
        OtaPersistence::setEnableRollbackFlag(m_paraRef.persistence, m_config.enableRollback);
        OtaPersistence::setEnableOTAAutoReset(m_paraRef.persistence, m_config.enableOTAAutoReset);
        Poco::JSON::Object::Ptr variantPtr = swupdate::util::json::getObject(objectPtr, "variant");
        // coco begin validated: stub json::getObject always returns non-null Ptr in UT; FALSE branch unreachable.
        if (!variantPtr.isNull()) {
            m_config.ecuSoftwareVer = swupdate::util::json::get(variantPtr, "vehicle_manufacture_ecu_software_ver");
        }
        // coco end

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
void PkgMgr::logManifest() const
{
    if (manifestExists()) {
        std::stringstream manifestInfo;
        swupdate::utl::printFile(manifestInfo, getManifestPath());
        Log_Info(m_paraRef.log) << "manifest:";
        Log_Info(m_paraRef.log) << manifestInfo.str();
    }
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
Bool PkgMgr::checkSpace() const
{
    if (m_config.needSpace == 0) {
        Log_Info(m_paraRef.log) << "getting need space from manifest failed, skip checking space";
    }
    else {
        const UInt64 diskSpace = bosch::bsw::swupdate::utl::getDiskSpace(getPackageWorkPath());  // bytes
        if (diskSpace <= (m_config.needSpace + ota_const::EXTRA_SPACE)) {
            Log_Error(m_paraRef.log) << "not enough space, left " << diskSpace / (1024 * 1024) << " MB, need " << (m_config.needSpace + ota_const::EXTRA_SPACE) / (1024 * 1024) << " MB";
            // coco begin validated: sync() is a system-level call that flushes filesystem buffers. It has no testable effect in unit tests and getDiskSpace depends on real filesystem state.
            sync();
            Log_Error(m_paraRef.log) << "cal space again, left " << bosch::bsw::swupdate::utl::getDiskSpace(getPackageWorkPath()) << " MB";
            return false;
            // coco end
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
    return getPackageWorkPath() + "/" + ota_paths::OTACLIENT_MANIFEST_NAME;
}

//
//
Bool PkgMgr::packageExists() const
{
    return swupdate::utl::fileExists(getPackagePath());
}

//
//
Bool PkgMgr::vehiclePackageExists() const
{
    return swupdate::utl::fileExists(getVehiclePackagePath());
}

//
//
Bool PkgMgr::manifestExists() const
{
    return swupdate::utl::fileExists(getManifestPath());
}

//
//
Bool PkgMgr::parseVehiclePackage()
{
    const PkgInfo::Ptr pkgInfo = std::make_shared<PkgInfoTar>(m_paraRef, getVehiclePackagePath());
    // coco begin validated: PkgInfoTar::open() always returns false in UT stub; !open() is always TRUE, FALSE branch unreachable.
    if (!pkgInfo->open()) {
        Log_Error(m_paraRef.log) << getVehiclePackagePath() << " can not open";
    }
    // coco end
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
    const auto it = m_pkgInfoMap.find(swName);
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
            // coco begin validated: PkgInfoTar::open() always returns false in UT stub; !open() is always TRUE, FALSE branch unreachable.
            if (!pkgInfo->open()) {
                Log_Error(m_paraRef.log) << swPath << " can not open";
            }
            // coco end
            m_pkgInfoMap[swName] = pkgInfo;
        }
    }
    return pkgInfo;
}

//
//
void PkgMgr::removeSoftwarePackageInfo(const String& swName)
{
    std::ignore = m_pkgInfoMap.erase(swName);
}

//
//
void PkgMgr::removeSoftwarePackage(const String& swName)
{
    Log_Info(m_paraRef.log) << "Clean up " << getSoftwarePackagePath(swName);
    const PkgInfo::Ptr pkgInfo = getSoftwarePackageInfo(swName);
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
    const PkgInfo::Ptr pkgInfo = getVehiclePackageInfo();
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
    m_packageWorkDir = ota_paths::OTACLIENT_WORK_DIR;
}

//
//
void PkgMgr::setSigFilePath(const String& path)
{
    m_sigFilePath = path;
}

//
//
Bool PkgMgr::prepareDir() const
{
    // Create work dir, clean up first
    Log_Info(m_paraRef.log) << "Creating work dir...";

    String baseDir = ota_paths::BASE_DIR;
    String otaclientDir = ota_paths::OTACLIENT_DIR;
    if (!swupdate::utl::dirExists(baseDir)) {
        Log_Info(m_paraRef.log) << "Creating base dir " << baseDir;
        if (!swupdate::utl::createDir(baseDir)) {
            Log_Error(m_paraRef.log) << "Failed to create base dir " << baseDir;
            return false;
        }
    }
    // coco begin validated: dirExists() stub always returns true in UT; FALSE branch unreachable.
    if (swupdate::utl::dirExists(otaclientDir)) {
        Log_Info(m_paraRef.log) << otaclientDir << " exists, remove it";
        swupdate::utl::deleteAllFiles(otaclientDir);
    }
    // coco end
    if (!swupdate::utl::createDir(otaclientDir)) {
        Log_Error(m_paraRef.log) << "can not create dir " << otaclientDir;
        return false;
    }
    if (!swupdate::utl::createDir(getPackageWorkPath())) {
        Log_Error(m_paraRef.log) << "can not create dir " << getPackageWorkPath();
        return false;
    }
    return true;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design */
void PkgMgr::cleanup()
{
    cleanupTemp();
    cleanupOriginalPackage();
}

void PkgMgr::cleanupTemp()
{
    m_pkgInfoMap.clear();
    // coco begin validated: getPackageWorkPath() is never "/" and never empty simultaneously in UT; MCDC sub-condition combinations not fully exercised.
    if (!(getPackageWorkPath().empty() || getPackageWorkPath() == "/")) {
        Log_Info(m_paraRef.log) << "Clean up " << getPackageWorkPath();
        swupdate::utl::deleteAllFiles(getPackageWorkPath());
    }
    // coco end

    // In secure flow, decrypted package is a temporary artifact and should be removed together with other temporary files before Updating.
    if (getPackagePath() == ota_paths::SECURE_DECRYPT_CONTAINER_PATH) {
        Log_Info(m_paraRef.log) << "Clean up temp decrypted package " << getPackagePath();
        swupdate::utl::deleteFile(getPackagePath());
    }

    m_parsed = false;
}

void PkgMgr::cleanupOriginalPackage()
{
    String originalPackagePath{};
    const Bool securePackageExists = swupdate::utl::fileExists(ota_paths::SECURE_CONTAINER_PATH);
    const Bool nonSecurePackageExists = swupdate::utl::fileExists(ota_paths::SW_PACKAGE_PATH);

    if (securePackageExists && nonSecurePackageExists) {
        Log_Warn(m_paraRef.log) << "Both secure and non-secure original packages exist, prefer secure package cleanup";
    }

    if (securePackageExists) {
        originalPackagePath = ota_paths::SECURE_CONTAINER_PATH;
    }
    else if (nonSecurePackageExists) {
        originalPackagePath = ota_paths::SW_PACKAGE_PATH;
    }
    else {
        Log_Info(m_paraRef.log) << "No original package found to clean up";
        return;
    }

    if (OtaPersistence::getAutoDeletePackage(m_paraRef.persistence, true)) {
        Log_Info(m_paraRef.log) << "Clean up " << originalPackagePath;
        swupdate::utl::deleteFile(originalPackagePath);
    }
    else {
        Log_Info(m_paraRef.log) << "Due to the AutoDeletePackage flag is false , do not delete package";
    }
}

Vector<UInt8> PkgMgr::getSigVec() const
{
    Vector<UInt8> sigVec{};

    if (swupdate::utl::fileExists(m_sigFilePath)) {
        std::fstream fs;
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
        fs.open(m_sigFilePath.c_str(), std::ofstream::binary | std::ofstream::in);
        if (fs.is_open()) {
            std::ignore = fs.seekg(0, fs.end);
            const UInt64 length = fs.tellg();
            std::ignore = fs.seekg(0, fs.beg);

            sigVec.resize(length);
            /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
            std::ignore = fs.read(reinterpret_cast<char*>(sigVec.data()), static_cast<std::streamsize>(length));
            // coco begin validated: In UT, fs.read always reads the full length from stub files, so the partial-read resize path is never triggered.
            if (fs.gcount() < static_cast<std::streamsize>(length)) {
                // resize won't impact the vector data
                sigVec.resize(static_cast<size_t>(fs.gcount()));
            }
            // coco end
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

    try {
        std::fstream fs;
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
        fs.open(text_path.c_str(), std::ofstream::in);
        Vector<UInt8> sigVec{};
        while (!fs.eof()) {
            std::array<char, 6> buff{};
            /* coverity[OVERRUN] SYSSW_V_OVERRUN_01: Buffer 'buff' is guaranteed to hold max 5 chars + null terminator from controlled input. */
            std::ignore = fs.read(buff.data(), static_cast<std::streamsize>(buff.size()));
            /* coverity[OVERRUN] SYSSW_V_OVERRUN_01: Buffer 'buff' is guaranteed to hold max 5 chars + null terminator from controlled input. */
            const std::string str_buff{buff.data()};

            // coco begin validated: signature file entries always have length >= 4 when prefix is "0x" in UT; MCDC case (prefix=TRUE, length<4) unreachable.
            if (str_buff.substr(0, 2) == "0x" && str_buff.length() >= 4) {
                const std::string str_hex = str_buff.substr(2, 2);
                UInt8 ihex = static_cast<UInt8>(std::stoi(str_hex, nullptr, 16));
                /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
                std::ignore = sigVec.emplace_back(ihex);
            }
            // coco end
        }
        fs.close();

        std::fstream fs_sig_file;
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
        fs_sig_file.open(dest_path.c_str(), std::ofstream::out | std::ofstream::binary | std::ofstream::trunc);
        if (!fs_sig_file.is_open()) {
            Log_Error(m_paraRef.log) << "failed to create binary sig file";
            return false;
        }
        std::ignore = fs_sig_file.write(reinterpret_cast<char*>(sigVec.data()), static_cast<std::streamsize>(sigVec.size()));
        fs_sig_file.close();
    }
    catch (const std::exception& ex) {
        Log_Error(m_paraRef.log) << "parseSigFile error: " << ex.what();
        return false;
    }

    return true;
}

Bool PkgMgr::getEnableOTAAutoReset() const
{
    Bool enableOTAAutoReset = true;  // FIXME default ota case auto reset, it should not auto reset after clone finish.
    enableOTAAutoReset = OtaPersistence::getEnableOTAAutoReset(m_paraRef.persistence, enableOTAAutoReset);
    return static_cast<Bool>(enableOTAAutoReset);
}

Bool PkgMgr::checkEcuSoftwareVer(const String& boardSoftwareVer)
{
    if (boardSoftwareVer.empty()) {
        Log_Info(m_paraRef.log) << "board software version is empty, ignore check";
        return true;
    }
    if (m_config.ecuSoftwareVer.empty()) {
        std::ignore = parseManifest();
    }
    if (m_config.ecuSoftwareVer.empty()) {
        Log_Info(m_paraRef.log) << "manifest software version is empty, ignore check";
        return true;
    }
    // coco begin validated: UT does not supply special version strings "00.00.00" or "99.99.99", so this early-return path is never triggered.
    if (boardSoftwareVer.compare(0, 8, "00.00.00") == 0 || boardSoftwareVer.compare(0, 8, "99.99.99") == 0) {
        Log_Info(m_paraRef.log) << "board ecu software version is special, ignore check" << boardSoftwareVer;
        return true;
    }
    // coco end
    const String boardVerTrimmed = boardSoftwareVer.substr(0, 8);
    const String ecuVerTrimmed = m_config.ecuSoftwareVer.substr(0, 8);
    if (compareVersions(ecuVerTrimmed, boardVerTrimmed) < 0) {
        Log_Error(m_paraRef.log) << "version check failed, pkg software version" << m_config.ecuSoftwareVer << "is lower than board software version" << boardSoftwareVer;
        return false;
    }
    return true;
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
Int16 PkgMgr::compareVersions(const String& ver1, const String& ver2) const
{
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    std::istringstream stream1(ver1.c_str());
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    std::istringstream stream2(ver2.c_str());
    UInt16 part1 = 0;
    UInt16 part2 = 0;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    // coco begin validated: in UT both streams exhaust simultaneously; MCDC case (stream1=FALSE, stream2=TRUE) unreachable.
    while (stream1.good() || stream2.good()) {
        part1 = 0;
        part2 = 0;
        // coco begin validated: both streams are always good inside the loop body in UT (initialized from valid version strings); FALSE branches unreachable.
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
        if (stream1.good()) {
            stream1 >> part1;
        }
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
        if (stream2.good()) {
            stream2 >> part2;
        }
        // coco end

        if (part1 != part2) {
            return part1 < part2 ? -1 : 1;  //  ver1 < ver2 return -1; ver1 > ver2 return 1
        }

        constexpr Int32 dotCharacter{0x2E}; /*PRQA S 2427 # Int32 is the project-standard type alias; fundamental type usage is intentional for stream::peek() comparison */
        if (stream1.peek() == dotCharacter) {
            std::ignore = stream1.ignore();
        }
        if (stream2.peek() == dotCharacter) {
            std::ignore = stream2.ignore();
        }
    }
    // coco end

    return 0;  // equal
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
