/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <glob.h>
#include <regex>

#include "flatcfg/flatcfg.h"
#include "memory/make_shared.h"

#include "flatbuffers/flatbuffers.h"

using ara::core::Map;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;


/// @brief Helper class to check for fields required by VRTE in binary.
class RequiredVrteFields final : private flatbuffers::Table
{
public:

    /// @brief Verify that required fields are present and contain correct values.
    /// @details This checks that the first 3 fields of binary data can be parsed successfully into the types that we
    ///          expect, that they are present, and that their values match what we expected.
    [[nodiscard]] static Result<void>
    verifyBinary(StringView binData, StringView fcName, int32_t versionMajor, int32_t versionMinor) noexcept
    {
        // verify we can parse buffer and its fields
        flatbuffers::Verifier verifier(reinterpret_cast<const unsigned char *>(binData.data()), binData.size());
        if (!verifier.VerifyBuffer<RequiredVrteFields>())
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kInvalidBinaryFormat);
        }

        // now we can get root of buffer
        auto *self = flatbuffers::GetRoot<RequiredVrteFields>(binData.data());

        // Every type has a default value (string is "", integers is 0, etc.).
        // If a field has the default value it's (usually) not written to the binary file.
        // So we must interpret absence of a field as if the field had the default value when written.

        // verify functionCluster field is present and has correct value
        auto *readFcName = self->GetPointer<const flatbuffers::String *>(VT_FUNCTIONCLUSTER);
        if ( (!readFcName && !fcName.empty()) || readFcName->c_str() != fcName )
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kBadName);
        }

        // verify versionMajor field is present and has correct value
        auto readVersionMajor = self->GetField<int32_t>(VT_VERSIONMAJOR, 0);
        if (readVersionMajor != versionMajor)
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kBadVersionMajor);
        }

        // verify versionMinor field is present and has correct value
        auto readVersionMinor = self->GetField<int32_t>(VT_VERSIONMINOR, 0);
        if (readVersionMinor != versionMinor)
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kBadVersionMinor);
        }

        // success
        return Result<void>::FromValue();
    }

private:

    friend flatbuffers::Verifier;

    /// @brief Verify that we can parse required fields.
    /// @note  Required by flatbuffers::Verifier::VerifyBuffer(...).
    [[nodiscard]] bool
    Verify(flatbuffers::Verifier& verifier) const
    {
        return VerifyTableStart(verifier)                      &&
               VerifyOffset(verifier, VT_FUNCTIONCLUSTER)      &&
               verifier.VerifyString(GetPointer<const flatbuffers::String *>(VT_FUNCTIONCLUSTER)) &&
               VerifyField<int32_t>(verifier, VT_VERSIONMAJOR) &&
               VerifyField<int32_t>(verifier, VT_VERSIONMINOR) &&
               verifier.EndTable();
    }

    /// @brief Convert offset from .fbs file to VTable offset.
    [[nodiscard]] static constexpr flatbuffers::voffset_t
    schemaIdToVTableOffset(int id) noexcept
    {
        using type = flatbuffers::voffset_t;
        return static_cast<type>((id + 2) * sizeof(type));
    }

    /// @brief VTable offset for each required field in table.
    /// @note  Use variables rather than enum so we don't need to cast.
    static const flatbuffers::voffset_t VT_FUNCTIONCLUSTER;
    static const flatbuffers::voffset_t VT_VERSIONMAJOR;
    static const flatbuffers::voffset_t VT_VERSIONMINOR;
};

// out of line definition because inline variables are a C++17 feature
constexpr flatbuffers::voffset_t RequiredVrteFields::VT_FUNCTIONCLUSTER = schemaIdToVTableOffset(0);
constexpr flatbuffers::voffset_t RequiredVrteFields::VT_VERSIONMAJOR    = schemaIdToVTableOffset(1);
constexpr flatbuffers::voffset_t RequiredVrteFields::VT_VERSIONMINOR    = schemaIdToVTableOffset(2);


namespace flatcfg
{

Result<std::shared_ptr<void>> FlatCfg::load(const String& SwClusterName) noexcept
{
    std::ifstream infile;
    String filePath = "";

    {
        // Smart lock for the Map
        std::unique_lock<std::mutex> lock(m_SwClusterPathMapLock);

        // Get the path to the configuration file for the requested SWCluster
        std::map<String, String>::const_iterator it = m_SwClusterPathMap.find(SwClusterName);
        if (it == m_SwClusterPathMap.end())
        {
            return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kInvalidSWCLName);
        }

        // Create copy because map iterator is locked only in this scope
        filePath = it->second;
    }

    // Open binary file as input with AtTheEnd flag, to easily get the file size
    infile.open(filePath.data(), std::ios::binary | std::ios::in | std::ifstream::ate);
    if (!infile.is_open())
    {
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileNotFound);
    }

    // Get the file size
    const size_t fileSize = infile.tellg();
    if (infile.bad())
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileAccessError);
    }
    if (0 == fileSize)
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileEmpty);
    }

    // Seek to beginning prior to read
    infile.seekg(0, std::ios::beg);
    if (infile.bad())
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileAccessError);
    }

    // use malloc to get a memory management function that can fail without throwing exceptions
    char* ptr = reinterpret_cast<char*>(malloc(fileSize));
    if (!ptr)
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kMemoryAllocationFailed);
    }
    // Shared pointer is used to simplify releasing of the allocated memory for the clients
    // custom delete ("free") needed for shared pointer because memory was allocated by "malloc"
    // on failure, makeSharedNothrow calls free(ptr) and returns nullptr
    std::shared_ptr<char> buffer = memory::makeSharedNothrow<char>(ptr, free);
    if (!buffer)
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kMemoryAllocationFailed);
    }

    infile.read(buffer.get(), fileSize);
    if (infile.bad())
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileAccessError);
    }

    // Ignore error handling for close(), we got what we need
    infile.close();

    // Verify fields required by VRTE are in binary
    auto verifyRes = RequiredVrteFields::verifyBinary(
        StringView(buffer.get(), fileSize),
        m_functionClusterName,
        m_functionClusterMajorVersion,
        m_functionClusterMinorVersion
    );
    if (!verifyRes)
    {
        return Result<std::shared_ptr<void>>::FromError(verifyRes.Error());
    }

    return Result<std::shared_ptr<void>>::FromValue(buffer);
}

Result<Vector<String>> FlatCfg::getSwClusterList(void) noexcept
{
    // Check if config path exists
    Result<String> cfgPath = getConfigPath();

    if (!cfgPath)
    {
        return Result<Vector<String>>::FromError(cfgPath.Error());
    }

    // Get the list of the fc configuration files in the folder
    Result<Vector<String>> cfgFileList = getConfigFiles(cfgPath.Value());
    if (!cfgFileList)
    {
        return Result<Vector<String>>::FromError(cfgFileList.Error());
    }

    // Check that only one process name used in the path
    return checkFilesAndGetSwClusterList(cfgFileList.Value());
}

Result<String> FlatCfg::getConfigPath(void) const noexcept
{
    String configPath;

    // Read the environment variable containing the rootFolder for the config for this application
    const char* configPathEnv = getenv(envVar_configPath);
    if (configPathEnv == nullptr)
    {
        return Result<String>::FromError(FlatCfgErrorCode::kInvalidConfigPath);
    }

    // Check if path exists
    struct stat buffer;
    if (stat(configPathEnv, &buffer) != 0)
    {
        return Result<String>::FromError(FlatCfgErrorCode::kInvalidConfigPath);
    }

    configPath = String { configPathEnv };

    // Append a / if it is not there
    if (configPath.back() != '/')
    {
        configPath += "/";
    }

    return Result<String>::FromValue(configPath);
}

Result<Vector<String>> FlatCfg::getConfigFiles(const String& configPath) const noexcept
{
    Vector<String> fileList;
    String globPattern(configPath);
    globPattern += m_functionClusterNameLowerCase;
    globPattern += configFileGlobPattern;

    // Get all files matching the pattern (path/filepattern)
    glob_t glob_result;
    int glob_ret = glob(globPattern.data(), GLOB_TILDE, NULL, &glob_result);
    if (glob_ret == 0)
    {
        for (size_t i = 0U; i < glob_result.gl_pathc; ++i)
        {
            // check that the path points to a regular file (rather than e.g. a directory)
            struct stat path_stat;
            int stat_result = stat(glob_result.gl_pathv[i], &path_stat);
            if (stat_result != 0 || !S_ISREG(path_stat.st_mode))
            {
                continue;
            }

            fileList.push_back(String(glob_result.gl_pathv[i]));
        }
        globfree(&glob_result);
    }
    else if (glob_ret == GLOB_NOMATCH)
    { // glob failed but don't return error, return empty vector
        return Result<Vector<String>>::FromValue({});
    }
    else
    { // glob failed
        return Result<Vector<String>>::FromError(FlatCfgErrorCode::kConfigFiles);
    }

    return Result<Vector<String>>::FromValue(fileList);
}

Result<Vector<String>> FlatCfg::checkFilesAndGetSwClusterList(const Vector<String>& fileList) noexcept
{
    Vector<String> swclList;
    std::smatch base_match;
    String fcProcName;
    bool fcProcNameEmpty = true;

    // Smart lock for the Map
    std::unique_lock<std::mutex> lock(m_SwClusterPathMapLock);

    // Clear the map as we are getting new list of files
    m_SwClusterPathMap.clear();

    String regexStr = ".*/";
    regexStr += m_functionClusterNameLowerCase;
    regexStr += configFileRegexProcName;
    std::regex base_regex(regexStr.data());

    // Iterate over all filenames in the fileList and get the process name
    for (const auto& fileName : fileList)
    {
        // begin()/end() notation is chosen as otherwise one would have to convert back to std::string
        if (std::regex_match(fileName.begin(), fileName.end(), base_match, base_regex))
        { // Regex matched
            // base_match[4].matched is always true as otherwise the regex will not match
            String foundSwcl = base_match[4].str();
            // base_match[2] is part of the optional part of the regex and needs to be checked with .matched
            String foundProcName = base_match[2].matched ? base_match[2].str() : "";

            // ------
            // Handle the process name: Check if multiple process names are in use

            // If this is the first run, just save the process name
            if (fcProcNameEmpty)
            { // No process name yet
                fcProcName = foundProcName;
                fcProcNameEmpty = false;
            }
            else
            { // Process name is already there
                // All subsequently found process names have to match this

                if (fcProcName.compare(foundProcName) != 0)
                { // Process names are different -> bad
                    return Result<Vector<String>>::FromError(FlatCfgErrorCode::kMultipleProcessesInPath);
                }
            }

            // ------
            // Handle the SWCL: Add it to the list if it is not yet there
            if (foundSwcl != "")
            {
                // Check if SWCluster is already part of the vector, add it if not
                if (swclList.end() == std::find(swclList.begin(), swclList.end(), foundSwcl))
                {
                    swclList.push_back(foundSwcl);
                }

                // Append path into the global map
                m_SwClusterPathMap.insert(std::pair<String, String>(foundSwcl, fileName));
            }
            else
            { // Empty SWCL is not allowed
                return Result<Vector<String>>::FromError(FlatCfgErrorCode::kInvalidFileName);
            }
        }
        else
        { // Regex did not match, filename seems to be illegal
            return Result<Vector<String>>::FromError(FlatCfgErrorCode::kInvalidFileName);
        }
    }

    return Result<Vector<String>>::FromValue(swclList);
}

} // namespace flatcfg
