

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

#include "pkgmgr.hpp"
#include "fileUtility.hpp"
#include "zipUtility.hpp"
#include "jsonHelper.hpp"
#include "stringhelper.hpp"
#include <fstream>
#include <regex>
#include "parampath.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
PkgMgr::PkgMgr(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
    , m_parsed{false}
{
}

//
//
// Bool PkgMgr::parsePackage(swupdate::com::ErrorCode& errorCode)
// {
//     if (m_parsed) {
//         return true;
//     }
//     // check root package exists
//     Log_Info(m_paraRef.log) << "Checking package exists...";
//     if (!packageExists()) {
//         Log_Error(m_paraRef.log) << getPackagePath() << " not exist";
//         errorCode = swupdate::com::ErrorCode::PackageNotExist;
//         return false;
//     }

//     // parse manifest
//     std::ignore = parseManifest();
//     logConfig();
//     storeConfig();
//     // check disk space
//     if (!checkSpace()) {
//         errorCode = swupdate::com::ErrorCode::InsufficientSpace;
//         return false;
//     }

//     // extract root package
//     Log_Info(m_paraRef.log) << "Extracting package...";
//     if (!extractPackage()) {
//         Log_Error(m_paraRef.log) << "can not extract package";
//         errorCode = swupdate::com::ErrorCode::ExtractPackageFailed;
//         return false;
//     }
//     m_parsed = true;

//     return true;
// }

//
//
Bool PkgMgr::packageExists() const
{
    return swupdate::utl::fileExists(getPackagePath());
}

Bool PkgMgr::workPathExists() const
{
    if (swupdate::utl::dirExists(getPackageWorkPath())) {
        return true;
    }
    else {
        return false;
    }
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
    if (m_config.needSpace == 0) {
        return 0;
    }
    std::size_t extractedSize = swupdate::utl::dirGetSize(getPackageWorkPath());
    return static_cast<UInt8>((extractedSize * 100) / m_config.needSpace);
}

//
//
Bool PkgMgr::extractPackage() const
{
    if (swupdate::utl::dirExists(getPackageWorkPath())) {
        swupdate::utl::deleteAllFiles(getPackageWorkPath());
    }

    std::ignore = swupdate::utl::createDir(getPackageWorkPath());

    swupdate::zip::DecompressHandler handler(getPackagePath(), getPackageWorkPath());
    if (handler.decompress()) {
        Log_Info(m_paraRef.log) << "extracted files to " << handler.getInfo();
    }
    else {
        Log_Error(m_paraRef.log) << "extracted files error: " << handler.getInfo();
        return false;
    }
    return true;
}

//
//
String PkgMgr::readPkgHash(const String& manifestPath) const
{
    Log_Info(m_paraRef.log) << "readPkgHash : manifestPath: " << manifestPath;

    std::ifstream in(manifestPath.c_str());
    if (!in.good()) {
        Log_Error(m_paraRef.log) << "Cannot open manifest " << manifestPath;
        return "";
    }

    try {
        Poco::JSON::Parser parser;
        Poco::Dynamic::Var result = parser.parse(in);
        Poco::JSON::Object::Ptr objectPtr = result.extract<Poco::JSON::Object::Ptr>();

        if (!objectPtr.isNull()) {
            std::string hash = objectPtr->getValue<std::string>("hash");
            return hash;
        }
        else {
            Log_Error(m_paraRef.log) << "Manifest format error: Object is null";
        }
    }
    catch (const Poco::Exception& e) {
        Log_Error(m_paraRef.log) << "Manifest format error: " << e.displayText();
    }
    catch (const std::exception& e) {
        Log_Error(m_paraRef.log) << "Manifest format error: " << e.what();
    }
    catch (...) {
        Log_Error(m_paraRef.log) << "Unknown error occurred while processing the manifest";
    }
    return "";
}
//
//
Bool PkgMgr::parseManifest(const String& manifestPath, Param_Manifest_Config config_type)
{
    ManifestConfig& config = (config_type == Param_Manifest_Config::INSTALL_PARAM_MANIFEST) ? m_config : m_backup_config;
    config.reset();

    std::ifstream in(manifestPath.c_str());
    if (!in.good()) {
        Log_Error(m_paraRef.log) << "can not open manifest " << manifestPath;
        return false;
    }

    Poco::JSON::Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(in));
    if (!objectPtr.isNull()) {
        config.hash_value = swupdate::util::json::get(objectPtr, "hash");
        config.hash_algorithm = swupdate::util::json::get(objectPtr, "hash_algorithm");
        config.needSpace = swupdate::util::json::getUInt64(objectPtr, "original_size");
    }
    else {
        Log_Error(m_paraRef.log) << "manifest format error";
        return false;
    }

    return true;
}

void PkgMgr::logConfig()
{
    Log_Info(m_paraRef.log) << "manifest totalsize: " << m_config.needSpace;
    Log_Info(m_paraRef.log) << "manifest enablerollback: " << m_config.enableRollback;
    Log_Info(m_paraRef.log) << "manifest enableclone: " << m_config.enableClone;
}

//
//
void PkgMgr::storeConfig() const
{
    OtaPersistence::setEnableClone(m_paraRef.persistence, static_cast<UInt16>(m_config.enableClone));
    OtaPersistence::setEnableRollback(m_paraRef.persistence, static_cast<UInt16>(m_config.enableRollback));
}

//
//
Bool PkgMgr::checkSpace() const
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
Bool PkgMgr::getEnableRollback() const
{
    if (m_parsed) {
        return m_config.enableRollback;
    }
    UInt16 enableRollback = 0;
    enableRollback = OtaPersistence::getEnableRollback(m_paraRef.persistence, 0);
#ifdef TEST_ENABLE_ROLLBACK
    enableRollback = 1;
#endif
    return static_cast<Bool>(enableRollback);
}

bool PkgMgr::readFilesHashFromList(const String& listFilePath, Map<String, String>& fileHashMap) const
{
    try {
        std::ifstream fileStream(listFilePath.c_str());
        if (!fileStream.is_open()) {
            Log_Error(m_paraRef.log) << "Failed to open file: " + listFilePath;
            return false;
        }

        std::string jsonContent((std::istreambuf_iterator<char>(fileStream)), std::istreambuf_iterator<char>());
        fileStream.close();

        Poco::JSON::Parser parser;
        Poco::Dynamic::Var result = parser.parse(jsonContent);
        Poco::JSON::Array::Ptr jsonArray = result.extract<Poco::JSON::Array::Ptr>();

        String root_path = swupdate::utl::fileGetDir(listFilePath);

        for (const auto& item : *jsonArray) {
            Poco::JSON::Object::Ptr jsonObj = swupdate::util::json::extract(item);
            String type = swupdate::util::json::get(jsonObj, "type");
            if (type == "file") {
                String name = swupdate::util::json::get(jsonObj, "name");
                swupdate::utl::replaceStr(name, bosch::bsw::String("$ROOT"), root_path);

                String hash = swupdate::util::json::get(jsonObj, "hash");

                Log_Info(m_paraRef.log) << "Filename : " << name << " \tHashValue : " << hash;
                fileHashMap[name] = hash;
            }
        }
        return true;
    }
    catch (const std::exception& e) {
        Log_Error(m_paraRef.log) << "Caught an exception: " << e.what();
        fileHashMap.clear();
        return false;
    }
    catch (...) {
        Log_Error(m_paraRef.log) << "Caught an unknown exception";
        fileHashMap.clear();
        return false;
    }
}

Bool PkgMgr::extractInstallParamPackage() const
{
    // check root package exists
    Log_Info(m_paraRef.log) << "Checking package exists...";
    if (!packageExists()) {
        Log_Error(m_paraRef.log) << getPackagePath() << " not exist";
        return false;
    }

    if (!workPathExists()) {
        Log_Warn(m_paraRef.log) << getPackageWorkPath() << " not exist";
        std::ignore = swupdate::utl::createDir(getPackageWorkPath());
    }

    // check disk space
    if (!checkSpace()) {
        return false;
    }
    // extract root package
    Log_Info(m_paraRef.log) << "Extracting package...";
    if (!extractPackage()) {
        Log_Error(m_paraRef.log) << "can not extract package";
        return false;
    }
    return true;
}

Bool PkgMgr::checkListFileJson(const String& jsonPath) const
{
    Log_Info(m_paraRef.log) << "check ListFileJson exist...";
    if (swupdate::utl::fileExists(jsonPath)) {
        Log_Info(m_paraRef.log) << "check ListFileJson exist if include files";
        // To do
        if (validateListFileJsonContent(jsonPath)) {
            return true;
        }
    }
    return false;
}
Bool PkgMgr::validateListFileJsonContent(const String& jsonPath) const
{
    std::ifstream fileStream(jsonPath.c_str());
    if (!fileStream.is_open()) {
        Log_Error(m_paraRef.log) << "Failed to open file: " + jsonPath;
        return false;
    }

    std::string jsonContent((std::istreambuf_iterator<char>(fileStream)), std::istreambuf_iterator<char>());
    fileStream.close();

    Poco::JSON::Parser parser;
    Poco::Dynamic::Var result = parser.parse(jsonContent);
    if (!result) {
        Log_Error(m_paraRef.log) << "json parse error, not a json file";
        return false;
    }
    Poco::JSON::Array::Ptr jsonArray = result.extract<Poco::JSON::Array::Ptr>();
    if (!jsonArray) {
        Log_Error(m_paraRef.log) << "json parse error, no array in json file";
        return false;
    }

    return true;
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
UInt64 PkgMgr::getAvailableSpace(const String& path) const
{
    UInt64 diskSpace = bosch::bsw::swupdate::utl::getDiskSpace(path);  // bytes

    UInt64 availableSpace = diskSpace - ota_const::EXTRA_SPACE;
    return availableSpace;
}
Bool PkgMgr::deleteParamPackage() const
{
    if (swupdate::utl::dirExists(param_paths::PARAM_ASW_DIR)) {
        Log_Info(m_paraRef.log) << "deleteParamPackage " << param_paths::PARAM_ASW_DIR;
        swupdate::utl::deleteAllFiles(param_paths::PARAM_ASW_DIR);
    }
    return true;
}

String PkgMgr::getValFromBuildInfo(const String& key) const
{
    std::ifstream in(param_paths::PARAM_ASW_VERSION.c_str());
    if (!in.good()) {
        Log_Error(m_paraRef.log) << "can not open buildinfo " << param_paths::PARAM_ASW_VERSION;
        return "";
    }
    std::regex pattern("([^=\\s]+)=([^=\\s]+)?");
    std::string line;
    while (std::getline(in, line)) {
        Log_Info(m_paraRef.log) << "read from buildinfo: " << line;
        std::smatch result;
        std::ignore = std::regex_search(line, result, pattern);
        if (key == String(result[1])) {
            return String(result[2]);
        }
    }
    return "";
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
