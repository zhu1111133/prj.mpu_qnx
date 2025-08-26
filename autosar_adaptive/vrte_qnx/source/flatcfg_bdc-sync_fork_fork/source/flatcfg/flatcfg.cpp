/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <algorithm>
#include <cctype>
#include <iostream>
#include <iterator>
#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <glob.h>

#include <ara/core/optional.h>

#include "flatcfg/flatcfg.h"
#include "make_shared.h"

#include "flatbuffers/flatbuffers.h"

using ara::core::Map;
using ara::core::Optional;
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
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static Result<void>
    // RULECHECKER_comment(1, 1, check_max_parameters, "Four parameters is reasonable here.", true);
    verifyBinary(StringView binData, StringView fcName, int32_t versionMajor, int32_t versionMinor) noexcept
    {
        // verify we can parse buffer and its fields
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "Implementations that don't use cast affect memory
         * usage and performance degradation.", true) */
        flatbuffers::Verifier verifier { reinterpret_cast<const unsigned char*>(binData.data()), binData.size() };
        if (!verifier.VerifyBuffer<RequiredVrteFields>())
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kInvalidBinaryFormat);
        }

        // now we can get root of buffer
        const RequiredVrteFields* self { flatbuffers::GetRoot<RequiredVrteFields>(binData.data()) };

        // Every type has a default value (string is "", integers is 0, etc.).
        // If a field has the default value it's (usually) not written to the binary file.
        // So we must interpret absence of a field as if the field had the default value when written.

        // verify functionCluster field is present and has correct value
        const flatbuffers::String* readFcName { self->GetPointer<const flatbuffers::String*>(VT_FUNCTIONCLUSTER) };
        if ((!readFcName && !fcName.empty()) || fcName.compare(readFcName->str()))
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kBadName);
        }

        // verify versionMajor field is present and has correct value
        int32_t readVersionMajor { self->GetField<int32_t>(VT_VERSIONMAJOR, 0) };
        if (readVersionMajor != versionMajor)
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kBadVersionMajor);
        }

        // verify versionMinor field is present and has correct value
        int32_t readVersionMinor { self->GetField<int32_t>(VT_VERSIONMINOR, 0) };
        if (readVersionMinor != versionMinor)
        {
            return Result<void>::FromError(flatcfg::FlatCfgErrorCode::kBadVersionMinor);
        }

        // success
        return Result<void>::FromValue();
    }

private:
    // RULECHECKER_comment(1, 1, check_friend_declaration, "This is how flatbuffers is designed", true);
    friend flatbuffers::Verifier;

    /// @brief Verify that we can parse required fields.
    /// @note  Required by flatbuffers::Verifier::VerifyBuffer(...).
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] bool Verify(flatbuffers::Verifier& verifier) const
    {
        return VerifyTableStart(verifier) && VerifyOffset(verifier, VT_FUNCTIONCLUSTER)
            && verifier.VerifyString(GetPointer<const flatbuffers::String*>(VT_FUNCTIONCLUSTER))
            && VerifyField<int32_t>(verifier, VT_VERSIONMAJOR) && VerifyField<int32_t>(verifier, VT_VERSIONMINOR)
            && verifier.EndTable();
    }

    /// @brief Convert offset from .fbs file to VTable offset.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static constexpr flatbuffers::voffset_t schemaIdToVTableOffset(int id) noexcept
    {
        using type = flatbuffers::voffset_t;
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        return static_cast<type>((static_cast<type>(id) + static_cast<type>(2)) * sizeof(type));
    }

    /// @brief VTable offset for each required field in table.
    /// @note  Use variables rather than enum so we don't need to cast.
    static const flatbuffers::voffset_t VT_FUNCTIONCLUSTER;
    static const flatbuffers::voffset_t VT_VERSIONMAJOR;
    static const flatbuffers::voffset_t VT_VERSIONMINOR;
};

// out of line definition because inline variables are a C++17 feature
constexpr flatbuffers::voffset_t RequiredVrteFields::VT_FUNCTIONCLUSTER { schemaIdToVTableOffset(0) };
constexpr flatbuffers::voffset_t RequiredVrteFields::VT_VERSIONMAJOR { schemaIdToVTableOffset(1) };
constexpr flatbuffers::voffset_t RequiredVrteFields::VT_VERSIONMINOR { schemaIdToVTableOffset(2) };

/// @brief Helper type to hold result of parsing file name.
struct ParseResult
{
    String swclName;
    Optional<StringView> processName;
};

/// @brief Parse mandatory swclName and optional processName from file path.
/// @error FlatCfgErrorCode::kInvalidFileName Returned if the config file's name is invalid.
Result<ParseResult>
parseSwclProcFromFilePath(StringView path, StringView fcName) noexcept
{
    using flatcfg::FlatCfgErrorCode;
    using ResT = Result<ParseResult>;
    ParseResult pr;

    // remove everything before (and including) final '/'
    // can't use path.rfind('/'), PWI #68184
    const StringView slash { "/" };
    auto lastSlashIt = std::find_end(path.begin(), path.end(), slash.begin(), slash.end());
    auto lastSlashPos = std::distance(path.begin(), lastSlashIt);
    if (lastSlashIt == path.end())
    {
        lastSlashPos = -1;
    }
    // coverity[autosar_cpp14_a4_7_1_violation] Will not overflow, params will never be large enough.
    path.remove_prefix(static_cast<std::size_t>(lastSlashPos + 1));

    // check and remove '_flatcfg.bin' suffix
    const StringView binSuffix { "_flatcfg.bin" };
    if (path.size() < binSuffix.size() || path.substr(path.size() - binSuffix.size()) != binSuffix)
    {
        return ResT::FromError(FlatCfgErrorCode::kInvalidFileName);
    }
    path.remove_suffix(binSuffix.size());

    // check and remove fcName prefix
    if (path.size() < fcName.size() || path.substr(0U, fcName.size()) != fcName)
    {
        return ResT::FromError(FlatCfgErrorCode::kInvalidFileName);
    }
    path.remove_prefix(fcName.size());

    // check and remove swclName suffix (and leading double underscore)
    // can't use path.rfind("__"), PWI #68184
    const StringView doubleUnderscore { "__" };
    auto lastDoubleUnderscoreIt = std::find_end(path.begin(), path.end(), doubleUnderscore.begin(), doubleUnderscore.end());
    auto lastDoubleUnderscorePos = std::distance(path.begin(), lastDoubleUnderscoreIt);
    if (lastDoubleUnderscoreIt == path.end())
    {
        return ResT::FromError(FlatCfgErrorCode::kInvalidFileName);
    }
    // coverity[autosar_cpp14_a4_7_1_violation] Will not overflow, params will never be large enough.
    pr.swclName = path.substr(static_cast<std::size_t>(lastDoubleUnderscorePos + 2));
    // coverity[autosar_cpp14_a4_7_1_violation] Will not overflow, params will never be large enough.
    path.remove_suffix(path.size() - static_cast<std::size_t>(lastDoubleUnderscorePos));

    // ensure that swclName is not empty
    if (pr.swclName.empty())
    {
        return ResT::FromError(FlatCfgErrorCode::kInvalidFileName);
    }

    // parse processName if anything is left in the path
    if (!path.empty())
    {
        // check (but DO NOT remove) leading underscore
        // don't remove so that our trailing underscore check works if path == '_'
        if (path[0U] != '_')
        {
            return ResT::FromError(FlatCfgErrorCode::kInvalidFileName);
        }

        // check that there are no double or trailing underscores
        // this also doubles as a check that processName is not empty (except for the leading underscore)
        if (path.find("__") != StringView::npos || path.back() == '_')
        {
            return ResT::FromError(FlatCfgErrorCode::kInvalidFileName);
        }

        // check that all characters are in [a-z0-9_]
        for (char c : path)
        {
            if (!std::islower(c) && !std::isdigit(c) && c != '_')
            {
                return ResT::FromError(FlatCfgErrorCode::kInvalidFileName);
            }
        }

        // save existing processName
        path.remove_prefix(1U);  // get rid of leading underscore
        pr.processName = path;
    }

    // return parsed data
    return pr;
}

namespace flatcfg
{

Result<std::shared_ptr<void>> FlatCfg::load(const String& SwClusterName) noexcept
{
    std::ifstream infile {};
    String filePath { "" };

    {
        // Smart lock for the Map
        std::unique_lock<std::mutex> lock { m_SwClusterPathMapLock };

        // Get the path to the configuration file for the requested SWCluster
        // clang-format off
        // coverity[autosar_cpp14_a23_0_1_violation:FALSE] #54112: An iterator shall not be implicitly converted to const_iterator.
        std::map<String, String>::const_iterator it { static_cast<std::map<String, String>::const_iterator>(m_SwClusterPathMap.find(SwClusterName)) };
        // clang-format on
        if (it == m_SwClusterPathMap.cend())
        {
            return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kInvalidSWCLName);
        }

        // Create copy because map iterator is locked only in this scope
        filePath = it->second;
    }

    // Open binary file as input with AtTheEnd flag, to easily get the file size
    // RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false)
    infile.open(filePath.data(), std::ios::binary | std::ios::in | std::ifstream::ate);
    if (!infile.is_open())
    {
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileNotFound);
    }

    // Get the file size
    const size_t fileSize { static_cast<size_t>(infile.tellg()) };
    if (infile.bad())
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileAccessError);
    }
    if (0U == fileSize)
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
    /* RULECHECKER_comment(2, 1, check_stdlib_use_alloc, "The allocated memory is managed by shared_ptr and cannot use
     * std::make_shared. This implementation does not violate the RAII concept.", true) */
    char* ptr { static_cast<char*>(malloc(fileSize)) };
    if (!ptr)
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kMemoryAllocationFailed);
    }
    // Shared pointer is used to simplify releasing of the allocated memory for the clients
    // custom delete ("free") needed for shared pointer because memory was allocated by "malloc"
    // on failure, makeSharedNothrow calls free(ptr) and returns nullptr
    /* RULECHECKER_comment(2, 1, check_stdlib_use_alloc, "This is necessary for shared_ptr to free the allocated
     * memory.", true) */
    std::shared_ptr<char> buffer { memory::makeSharedNothrow<char>(ptr, free) };
    if (!buffer)
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kMemoryAllocationFailed);
    }

    infile.read(buffer.get(), static_cast<ptrdiff_t>(fileSize));
    if (infile.bad())
    {
        infile.close();
        return Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kFileAccessError);
    }

    // Ignore error handling for close(), we got what we need
    infile.close();

    // Verify fields required by VRTE are in binary
    Result<void> verifyRes { RequiredVrteFields::verifyBinary(StringView(buffer.get(), fileSize),
                                                              m_functionClusterName,
                                                              m_functionClusterMajorVersion,
                                                              m_functionClusterMinorVersion) };
    if (!verifyRes)
    {
        return Result<std::shared_ptr<void>>::FromError(verifyRes.Error());
    }

    return Result<std::shared_ptr<void>>::FromValue(buffer);
}

Result<Vector<String>> FlatCfg::getSwClusterList(void) noexcept
{
    // Check if config path exists
    Result<String> cfgPath { getConfigPath() };

    if (!cfgPath)
    {
        return Result<Vector<String>>::FromError(cfgPath.Error());
    }

    // Get the list of the fc configuration files in the folder
    Result<Vector<String>> cfgFileList { getConfigFiles(cfgPath.Value()) };
    if (!cfgFileList)
    {
        return Result<Vector<String>>::FromError(cfgFileList.Error());
    }

    // Check that only one process name used in the path
    return checkFilesAndGetSwClusterList(cfgFileList.Value());
}

Result<String> FlatCfg::getConfigPath(void) const noexcept
{
    String configPath {};

    // Read the environment variable containing the rootFolder for the config for this application
    const char* configPathEnv { getenv(envVar_configPath.data()) };
    if (configPathEnv == nullptr)
    {
        return Result<String>::FromError(FlatCfgErrorCode::kInvalidConfigPath);
    }

    // Check if path exists
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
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
    Vector<String> fileList {};
    String globPattern { configPath };
    globPattern += m_functionClusterNameLowerCase;
    globPattern += configFileGlobPattern;

    // Get all files matching the pattern (path/filepattern)
    glob_t glob_result;
    int glob_ret { glob(globPattern.data(), GLOB_TILDE, NULL, &glob_result) };
    if (glob_ret == 0)
    {
        for (size_t i { 0U }; i < glob_result.gl_pathc; ++i)
        {
            // check that the path points to a regular file (rather than e.g. a directory)
            /* RULECHECKER_comment(2, 1, check_union_object, "This is the definition provided by the external library.
             * ", true) */
            struct stat path_stat;
            // *std::next(it, n) is equivalent to it[n] and doesn't trigger an SCA violation
            int stat_result { stat(*std::next(glob_result.gl_pathv, static_cast<long>(i)), &path_stat) };
            /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the
             * external library.", true) */
            if (stat_result != 0 || !S_ISREG(path_stat.st_mode))
            {
                continue;
            }

            // *std::next(it, n) is equivalent to it[n] and doesn't trigger an SCA violation
            fileList.push_back(String(*std::next(glob_result.gl_pathv, static_cast<long>(i))));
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
    Vector<String> swclList {};

    // Smart lock for the Map
    std::unique_lock<std::mutex> lock { m_SwClusterPathMapLock };

    // Clear the map as we are getting new list of files
    m_SwClusterPathMap.clear();

    // Iterate over all filenames in the fileList and get the process name and SWCL
    Optional<StringView> lastProcName;
    for (const String& fileName : fileList)
    {
        // parse file name
        Result<ParseResult> prRes = parseSwclProcFromFilePath(fileName, m_functionClusterNameLowerCase);
        if (!prRes.HasValue())
        {
            return Result<Vector<String>>::FromError(prRes.Error());
        }

        // check processName
        if (!lastProcName)
        {
            lastProcName = prRes->processName;
        }
        if (prRes->processName != lastProcName)
        {
            // two files with different process names (or one has a process name and one doesn't)
            return Result<Vector<String>>::FromError(FlatCfgErrorCode::kMultipleProcessesInPath);
        }

        // save swcl if not seen before
        if (swclList.end() == std::find(swclList.begin(), swclList.end(), prRes->swclName))
        {
            swclList.push_back(prRes->swclName);
        }
        m_SwClusterPathMap[std::move(prRes)->swclName] = fileName;
    }

    // Success
    return swclList;
}

// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Trivial types do not cause issues here", true)
const StringView FlatCfg::configFileGlobPattern = "_*_*_flatcfg[.]bin";
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Trivial types do not cause issues here", true)
const StringView FlatCfg::envVar_configPath = "ECUCFG_ENV_VAR_ROOTFOLDER";

} // namespace flatcfg
