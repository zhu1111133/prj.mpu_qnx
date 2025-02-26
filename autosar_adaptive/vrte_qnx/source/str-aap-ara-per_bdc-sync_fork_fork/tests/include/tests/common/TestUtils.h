/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

/// This file contains extensions for googletest that help write maintainable tests

#ifndef TESTING_H
#define TESTING_H

#include "filesystem.h"
#include "result_helper.h"

#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/unique_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/utility.h>
#include <ara/core/vector.h>

#include <gtest/gtest.h>

#include <dirent.h>

#include <cmath>
#include <cstring>
#include <fstream>
#include <string>
#include <type_traits>

using namespace ara::per;
using namespace ara::core;

namespace TestUtils
{

/** ---------------------------------------------------------------------------------------------------------------- **/
/** -------------------------------- Common utility functions used in various tests -------------------------------- **/
/** ---------------------------------------------------------------------------------------------------------------- **/

/// @brief Write output to the file fileName in the FileStorage fs
/// @param[in]  fs          filestorage to write to
/// @param[in]  fileName    name of the file to write to
/// @param[in] content     content to write to the file
/// @retval true if write was successful, otherwise false
bool
writeToFileUsingPersistency(SharedHandle<FileStorage>& fs, const std::string& fileName, const std::string& content)
{
    if (!fs)
    {
        std::cout << "DEBUG: " << __func__ << " invalid fs" << std::endl;
        return false;
    }

    Result<UniqueHandle<ReadWriteAccessor>> fileRwRes = fs->OpenFileReadWrite(fileName, OpenMode::kTruncate);
    if (!fileRwRes)
    {
        std::cout << "DEBUG: " << __func__ << " OpenFileReadWrite failed" << std::endl;
        return false;
    }

    UniqueHandle<ReadWriteAccessor> fileRw = std::move(fileRwRes).Value();

    *(fileRw) << content;

    return true;
}

/// @brief Read the content of the file fileName in the FileStorage fs
/// @param[in]  fs          filestorage to read from
/// @param[in]  fileName    name of the file to read
/// @param[out] content     content of the file that was read
/// @retval true if read was successful, otherwise false
bool
readFromFileUsingPersistency(SharedHandle<FileStorage> fs, const std::string& fileName, std::string& content)
{
    if (!fs)
    {
        std::cout << "DEBUG: " << __func__ << " invalid fs" << std::endl;
        return false;
    }

    Result<UniqueHandle<ReadAccessor>> fileRwRes = fs->OpenFileReadOnly(fileName);
    if (!fileRwRes)
    {
        std::cout << "DEBUG: " << __func__ << " OpenFileReadOnly failed with error " << fileRwRes.Error() << std::endl;
        return false;
    }

    UniqueHandle<ReadAccessor> fileRw = std::move(fileRwRes).Value();

    Result<String> contentRes = fileRw->ReadText();

    if (contentRes)
    {
        content = contentRes.Value().c_str();

        return true;
    }
    else
    {
        std::cout << "DEBUG: " << __func__ << " ReadText failed with error " << contentRes.Error() << std::endl;
        return false;
    }
}

/// @brief Sets environment variables for logging parameters
/// @param[in]  btName      name of the BT whose logging data shall be set
void
setBtLoggingParameters(const std::string& btName)
{
    static constexpr int overwriteExisting = 1;
    setenv("LOGTRACEDEFAULTLOGLEVEL", "info", overwriteExisting);
    setenv("LOGTRACELOGMODE", "console", overwriteExisting);
    setenv("LOGTRACEPROCESSDESC", btName.c_str(), overwriteExisting);
    setenv("LOGTRACEPROCESSID", "IN-I", overwriteExisting);
}

/// @brief Deletes existing BT app data
/// @param[in]  btName      name of the BT whose data shall be deleted
void
deleteExistingBtData(const std::string& btName)
{
    const std::initializer_list<std::string> foldersToDelete { { "/opt/vrte/apps/" + btName + "/var" },
                                                               { "/opt/vrte/apps/" + btName + "/per" },
                                                               { "/opt/vrte/dynamic/apps/" + btName },
                                                               { "/opt/vrte/str-aap-ara-per/var/" + btName } };

    for (const auto& folder : foldersToDelete)
    {
        Filesystem::DeleteFolder(folder);
    }
}

/** ---------------------------------------------------------------------------------------------------------------- **/
/** -------------- Comparison functions used in preprocessor macros defined at the bottom of the file -------------- **/
/** ---------------------------------------------------------------------------------------------------------------- **/

/// @brief Helper comparison function for isKeyValueEqual
/// @param[in]  value1      value to compare
/// @param[in]  value2      value to compare
/// @retval true if values are equal, otherwise false
template <typename T, typename U = T>
bool
areValuesEqual(const T& value1, const U& value2)
{
    return (value1 == value2);
}

/// @brief Helper comparison function for isKeyValueEqual
/// @param[in]  value1      value to compare
/// @param[in]  value2      value to compare
/// @retval true if values are equal, otherwise false
bool
areValuesEqual(const float& value1, const float& value2)
{
    const ::testing::internal::FloatingPoint<float> lhs(value1), rhs(value2);
    return lhs.AlmostEquals(rhs);
}

/// @brief Helper comparison function for isKeyValueEqual
/// @param[in]  value1      value to compare
/// @param[in]  value2      value to compare
/// @retval true if values are equal, otherwise false
bool
areValuesEqual(const double& value1, const double& value2)
{
    const ::testing::internal::FloatingPoint<double> lhs(value1), rhs(value2);
    return lhs.AlmostEquals(rhs);
}

/// @brief Checks that the given result is successful
/// @param[in]  result      result to check
/// @retval assertion success if result was successful, otherwise assertion failure
template <typename T>
testing::AssertionResult
isResultSuccess(const Result<T>& result)
{
    // Check if execution result is ok or not
    if (result)
    {
        return testing::AssertionSuccess() << "Function was executed successfully";
    }
    else
    {
        return testing::AssertionFailure()
               << "Function failed with: '" << result.Error().Message() << "' (Error code: " << result.Error() << ")";
    }
}

/// @brief Checks whether the Result<> of a function is error and has a given error code
/// @param[in]  result      result to check
/// @param[in]  errorCode   expected error code
/// @retval assertion success if result failed with the given error code, otherwise assertion failure
template <typename T>
testing::AssertionResult
isResultFailedWithCode(const Result<T>& result, PerErrc errorCode)
{
    // Check if execution result is an error
    if (result)
    {
        return testing::AssertionFailure() << "Function was successful while an error was expected";
    }
    else
    {
        if (errorCode == result.Error())
        {
            return testing::AssertionSuccess() << "Function failed and returned the requested error";
        }
        else
        {
            return testing::AssertionFailure() << "Function failed but with wrong error code: " << result.Error()
                                               << " expected: " << Result<T>::FromError(errorCode).Error();
        }
    }
}

/// @brief Checks whether the value of the Result<T> of a function is equal to the given value
/// @param[in]  result      result to check
/// @param[in]  value       expected value
/// @retval assertion success if result succeeded with the given value, otherwise assertion failure
template <typename T, typename U = T>
testing::AssertionResult
isResultValueEqual(const Result<T>& result, const U& value)
{
    // Check if execution result is ok or not
    if (result)
    {
        if (areValuesEqual(value, result.Value()))
        {
            return testing::AssertionSuccess() << "Function succeeded and returned the requested value";
        }
        else
        {
            return testing::AssertionFailure()
                   << "Function succeeded with wrong value: " << result.Value() << " expected: " << value;
        }
    }
    else
    {
        return testing::AssertionFailure()
               << "Function failed with: '" << result.Error().Message() << "' (Error code: " << result.Error() << ")";
    }
}

/// @brief Compares the given byte vector in string format to the comparison string
/// @param[in]  byteVector      byte vector
/// @param[in]  expectedData    expected string data
/// @retval assertion success if converted byte vector is equal to expected string, otherwise assertion failure
testing::AssertionResult
isByteVectorEqualToString(const Vector<Byte>& byteVector, const std::string& expectedData)
{
    // Convert the byte vector to a string
    const std::string comparisonString(reinterpret_cast<const char*>(&byteVector[0]), byteVector.size());

    // Return true if the input string and converted byte vector are the same
    if (comparisonString == expectedData)
    {
        return testing::AssertionSuccess() << "Vector<Byte> equals string";
    }
    else
    {
        return testing::AssertionFailure() << "Vector<Byte> is not identical to string: '" << comparisonString
                                           << "' expected: '" << expectedData << "'";
    }
}

/// @brief Checks if the content of a file is equal to a given string
/// @param[in]  filePath        path to the file to read from
/// @param[in]  expectedData    expected string data
/// @retval assertion success if read content is equal to the expected string data, otherwise assertion failure
testing::AssertionResult
isDataInFileEqualToString(const std::string& filePath, const std::string& expectedData)
{
    // read entire file into string
    std::ifstream verifyIfs(filePath.c_str(), std::ifstream::in | std::ifstream::binary | std::ifstream::ate);
    if (!verifyIfs)
    {
        return testing::AssertionFailure() << "open failed";
    }

    // Opened with "ate", so current pos is the end of the file/stream
    auto fileSize = verifyIfs.tellg();
    if (fileSize < 0)
    {
        return testing::AssertionFailure() << "Getting size failed (tellg)";
    }

    // Go to start of the stream
    verifyIfs.seekg(0);

    // String with the size of the file
    std::string verifyData(static_cast<unsigned long>(fileSize), '\0');

    // Read the data
    if (verifyIfs.read(&verifyData[0], fileSize))
    {
        if (verifyData == expectedData)
        {
            return testing::AssertionSuccess() << "File content equals string";
        }
        else
        {
            return testing::AssertionFailure() << "File content '" << verifyData
                                               << "' is not identical to the expected data '" << expectedData << "'";
        }
    }
    else
    {
        // Read failed
        return testing::AssertionFailure() << "Reading the file failed";
    }
}

/// @brief Checks if the content of a file is equal to a given byte vector
/// @param[in]  filePath        path to the file to read from
/// @param[in]  expectedData    expected byte vector data
/// @retval assertion success if read content is equal to the expected byte data, otherwise assertion failure
testing::AssertionResult
isDataInFileEqualToByteVector(const std::string& filePath, const Vector<Byte>& expectedData)
{
    
    // read entire file into string
    std::ifstream verifyIfs(filePath.c_str(), std::ifstream::in | std::ifstream::binary | std::ifstream::ate);
    if (!verifyIfs)
    {
        return testing::AssertionFailure() << "open failed";
    }

    // Opened with "ate", so current pos is the end of the file/stream
    auto fileSize = verifyIfs.tellg();
    if (fileSize < 0)
    {
        return testing::AssertionFailure() << "Getting size failed (tellg)";
    }

    // Go to start of the stream
    verifyIfs.seekg(0);

    // copies all data into buffer
    std::vector<Byte> fileData(std::istreambuf_iterator<char>(verifyIfs), {});

    // Check for size mismatch first
    if (fileData.size() != expectedData.size())
    {
        return testing::AssertionFailure() << "Size of file (" << fileData.size()
                                           << ") does not match that of the expected binary data (" << expectedData.size()
                                           << ").";
    }

    if (fileData == expectedData)
    {
        return testing::AssertionSuccess() << "File content equals expected data";
    }
    else
    {
        return testing::AssertionFailure() << "File content does not match the expected binary data.";
    }
}

/// @brief Function to check whether a key has the given value
/// @param[in]  kvs             handle to the KeyValueStorage to check
/// @param[in]  key             name of the key to read for comparison
/// @param[in]  expectedData    string data expected to be read from the key
/// @retval assertion success if read content is equal to the expected string data, otherwise assertion failure
template <typename T>
testing::AssertionResult
isKeyValueEqual(const SharedHandle<KeyValueStorage>& kvs, const String& key, const T& expectedData)
{
    auto result { kvs->GetValue<T>(key) };
    if (!result)
    {
        return testing::AssertionFailure() << "Reading Key '" << key << "' failed with: " << result.Error().Message();
    }

    const auto keyValue = result.Value();
    if (areValuesEqual(keyValue, expectedData))
    {
        return testing::AssertionSuccess() << "Value of key matches the expected data";
    }
    else
    {
        return testing::AssertionFailure()
               << "Key '" << key << "' value '" << keyValue << "' does not match expected '" << expectedData << "'";
    }
}

/// @brief Check if the file state in a FileInfo is equal to the given state(creationstate, modificationstate)
/// @param[in] fileInfo FileInfo as ara::core::Result
/// @param[in] expectedCreState value of information on how and by whom the file was created
/// @param[in] expectedModState value of information on how and by whom the file was last modified
/// @retval assertion success if read content is equal to the expected string data, otherwise assertion failure
testing::AssertionResult
isStateInFileInfoEqual(const Result<FileInfo>& fileInfo,
                       FileCreationState expectedCreState,
                       FileModificationState expectedModState)
{
    // Check result from API
    if (!fileInfo)
    {
        // API(GetFileInfo) failed
        return testing::AssertionFailure() << "API(GetFileInfo) failed";
    }
    // Check FileCreationState
    auto actualCreState = fileInfo.Value().fileCreationState;
    if (actualCreState != expectedCreState)
    {
        // FileCreationState failed
        return testing::AssertionFailure() << "FileCreationState failed: " << static_cast<std::uint32_t>(actualCreState)
                                           << "' expected: '" << static_cast<std::uint32_t>(expectedCreState) << "'";
    }
    // Check FileModificationState
    auto actualModState = fileInfo.Value().fileModificationState;
    if (actualModState != expectedModState)
    {
        // FileModificationState failed
        return testing::AssertionFailure()
               << "FileModificationState failed: " << static_cast<std::uint32_t>(actualModState) << "' expected: '"
               << static_cast<std::uint32_t>(expectedModState) << "'";
    }

    return testing::AssertionSuccess() << "file state in a FileInfo is correct";
}

/// @brief Check if the time in a FileInfo is correct
/// @param[in] beforeFInfo FileInfo as ara::core::Result before access
/// @param[in] afterFInfo FileInfo as ara::core::Result after access
/// @param[in] modFlg flag to indicate whether the file was modified (True if modified)
/// @retval assertion success if read content is equal to the expected string data, otherwise assertion failure
testing::AssertionResult
isTimeInFileInfoCorrect(Result<FileInfo> beforeFInfo, Result<FileInfo> afterFInfo, bool modFlg)
{
    // Check result from API
    {
        if (!beforeFInfo)
        {
            // API(GetFileInfo) failed
            return testing::AssertionFailure() << "API(GetFileInfo) as before failed";
        }
        if (!afterFInfo)
        {
            // API(GetFileInfo) failed
            return testing::AssertionFailure() << "API(GetFileInfo) as after failed";
        }
    }
    // Check creationTime
    {
        if (beforeFInfo.Value().creationTime != 0)
        {
            // creationTime is not correct.
            return testing::AssertionFailure() << "creationTime as before is not correct";
        }
        if (afterFInfo.Value().creationTime != 0)
        {
            // creationTime is not correct.
            return testing::AssertionFailure() << "creationTime as after is not correct";
        }
    }
    // Check accessTime
    {
        if (modFlg)
        {
            auto beforeTime = beforeFInfo.Value().accessTime;
            auto afterTime = afterFInfo.Value().accessTime;
            if (beforeTime == afterTime)
            {
                // accessTime is not correct.
                return testing::AssertionFailure()
                       << "accessTime is not correct: before" << beforeTime << "' after: '" << afterTime << "'";
            }
        }
    }
    // Check modificationTime
    {
        auto beforeTime = beforeFInfo.Value().modificationTime;
        auto afterTime = afterFInfo.Value().modificationTime;
        if ((beforeTime != afterTime) ^ modFlg)
        {
            // modificationTime is not correct.
            return testing::AssertionFailure()
                   << "modificationTime is not correct: before" << beforeTime << "' after: '" << afterTime << "'";
        }
    }

    return testing::AssertionSuccess() << "time in a FileInfo is correct";
}

// Test implementation of utils::FileSystemHelper::getOccupiedSize(...).
// Only need REAL_SIZE so the SizeKind parameter is ommitted.
// Gets either the full size of the file or the file size of the directory recursively, in bytes.
static ara::core::Result<uint64_t>
getOccupiedSize(std::string path)
{
    // get the size of the directory itself
    struct ::stat statBuf;
    if (::stat(path.c_str(), &statBuf) < 0)
    {
        return ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound);
    }
    auto calculatedSize = static_cast<uint64_t>(statBuf.st_size);

    // need to get size of all directory elements if path points to a directory
    bool isDir = (statBuf.st_mode & static_cast<uint32_t>(S_IFDIR)) == static_cast<uint32_t>(S_IFDIR);
    if (isDir)
    {
        DIR* dir = ::opendir(path.c_str());
        if (dir == nullptr)
        {
            return Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure);
        }

        struct dirent* entry;
        // iterate through all directory elements
        while ((entry = ::readdir(dir)) != nullptr)
        {
            // skip special files (. and ..)
            if (std::strcmp(entry->d_name, ".") == 0 || std::strcmp(entry->d_name, "..") == 0)
            {
                continue;
            }

            // create element path
            std::string elemPath = path + "/" + entry->d_name;

            // get size of element
            auto elemSizeRes = getOccupiedSize(elemPath);
            if (elemSizeRes.HasValue())
            {
                calculatedSize += elemSizeRes.Value();
            }
            else
            {
                static_cast<void>(::closedir(dir));
                return elemSizeRes;
            }
        }
    }

    return Result<uint64_t>::FromValue(calculatedSize);
}

// Check if the storage size managed by Resource Managemant is equal to the storage size from file system
testing::AssertionResult
isStorageSizeCorrect(const std::string& storagePath, Result<std::uint64_t> size)
{
    // Check result from API
    if (!size)
    {
        // API(GetCurrentKeyValueStorageSize/GetCurrentFileStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentKeyValueStorageSize/GetCurrentFileStorageSize) failed";
    }
    // Get value of result from API
    auto verifyData = size.Value();

    auto fSize = getOccupiedSize(storagePath.c_str());
    // Check result from file system
    if (!fSize)
    {
        // getOccupiedSize failed
        return testing::AssertionFailure() << "getOccupiedSize failed for storage";
    }
    // Get value of result from file system
    auto expectedData = fSize.Value();

    // If the storage contains the work_transaction directory, we need to exclude that from the size
    std::string workTransactionPath = storagePath + "/work_transaction/";
    auto workTransactionSize = getOccupiedSize(workTransactionPath.c_str());
    if (workTransactionSize.HasValue())
    {
        expectedData -= workTransactionSize.Value();
    }
    else if (workTransactionSize.Error() != PerErrc::kFileNotFound)
    {
        // getOccupiedSize failed
        return testing::AssertionFailure() << "getOccupiedSize failed for work_transaction";
    }

    if (verifyData == expectedData)
    {
        return testing::AssertionSuccess() << "Storage size from API equals storage size from file system";
    }
    else
    {
        return testing::AssertionFailure() << "Storage size from API does not match storage size from file system: '"
                                           << verifyData << "' expected: '" << expectedData << "'";
    }
}

testing::AssertionResult
isKeyValueStorageSizeCorrect(const std::string& storagePath, const InstanceSpecifier& instspec)
{
    return isStorageSizeCorrect(storagePath, GetCurrentKeyValueStorageSize(instspec));
}

testing::AssertionResult
isFileStorageSizeCorrect(const std::string& storagePath, const InstanceSpecifier& instspec)
{
    return isStorageSizeCorrect(storagePath, GetCurrentFileStorageSize(instspec));
}

// Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is expectSize
testing::AssertionResult
isExpectSizeEqKVStorageSize(const InstanceSpecifier& instspec, uint64_t expectSize)
{
    auto result = GetCurrentKeyValueStorageSize(instspec);
    if (!result)
    {
        // API(GetCurrentKeyValueStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentKeyValueStorageSize) failed";
    }

    auto storageSize = result.Value();
    if (expectSize == storageSize)
    {
        return testing::AssertionSuccess() << "Storage size from API equals expect storage size";
    }
    else
    {
        return testing::AssertionFailure() << "Storage size from API does not match expect storage size: API: '"
                                           << storageSize << "' expected: '" << expectSize << "'";
    }
}

// Get the size of KeyValueStorage and Confirm that the expectSize is greater than the size of KeyValueStorage
testing::AssertionResult
isExpectSizeGtKVStorageSize(const InstanceSpecifier& instspec, uint64_t expectSize)
{
    auto result = GetCurrentKeyValueStorageSize(instspec);
    if (!result)
    {
        // API(GetCurrentKeyValueStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentKeyValueStorageSize) failed";
    }

    auto storageSize = result.Value();
    if (expectSize > storageSize)
    {
        return testing::AssertionSuccess() << "Expect storage size is greater than storage size from API";
    }
    else
    {
        return testing::AssertionFailure() << "Expect storage size is not greater than storage size from API: '"
                                           << storageSize << "' expected: '" << expectSize << "'";
    }
}

// Get the sizes of KeyValueStorage and Confirm that the size of instspec1 is greater than the size of instspec2
testing::AssertionResult
isKVStorageSizeGt(const InstanceSpecifier& instspec1, const InstanceSpecifier& instspec2)
{
    auto result = GetCurrentKeyValueStorageSize(instspec1);
    if (!result)
    {
        // API(GetCurrentKeyValueStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentKeyValueStorageSize) failed";
    }
    auto storageSize = result.Value();

    auto result2 = GetCurrentKeyValueStorageSize(instspec2);
    if (!result2)
    {
        // API(GetCurrentKeyValueStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentKeyValueStorageSize) failed";
    }
    auto storageSize2 = result2.Value();

    if (storageSize > storageSize2)
    {
        return testing::AssertionSuccess() << "Storage1 size from API is greater than Storage2 size from API";
    }
    else
    {
        return testing::AssertionFailure() << "Storage1 size from API is not greater than Storage2 size from API: "
                                              "Storage1: '"
                                           << storageSize << "' Storage2: '" << storageSize2 << "'";
    }
}

// Get the size of FileStorage and Confirm that the size of FileStorage is expectSize
testing::AssertionResult
isExpectSizeEqFStorageSize(const InstanceSpecifier& instspec, uint64_t expectSize)
{
    auto result = GetCurrentFileStorageSize(instspec);
    if (!result)
    {
        // API(GetCurrentFileStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentFileStorageSize) failed";
    }
    auto storageSize = result.Value();

    if (expectSize == storageSize)
    {
        return testing::AssertionSuccess() << "Storage size from API equals expect storage size";
    }
    else
    {
        return testing::AssertionFailure() << "Storage size from API does not match expect storage size: API: '"
                                           << storageSize << "' expected: '" << expectSize << "'";
    }
}

// Get the size of FileStorage and Confirm that the expectSize is greater than the size of FileStorage
testing::AssertionResult
isExpectSizeGtFStorageSize(const InstanceSpecifier& instspec, uint64_t expectSize)
{
    auto result = GetCurrentFileStorageSize(instspec);
    if (!result)
    {
        // API(GetCurrentFileStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentFileStorageSize) failed";
    }
    auto storageSize = result.Value();

    if (expectSize > storageSize)
    {
        return testing::AssertionSuccess() << "Expect storage size is greater than storage size from API";
    }
    else
    {
        return testing::AssertionFailure() << "Expect storage size is not greater than storage size from API: '"
                                           << storageSize << "' expected: '" << expectSize << "'";
    }
}

// Get the sizes of FileStorage and Confirm that the size of instspec1 is greater than the size of instspec2
testing::AssertionResult
isFStorageSizeGt(const InstanceSpecifier& instspec1, const InstanceSpecifier& instspec2)
{
    auto result = GetCurrentFileStorageSize(instspec1);
    if (!result)
    {
        // API(GetCurrentFileStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentFileStorageSize) failed";
    }
    auto storageSize = result.Value();

    auto result2 = GetCurrentFileStorageSize(instspec2);
    if (!result2)
    {
        // API(GetCurrentFileStorageSize) failed
        return testing::AssertionFailure() << "API(GetCurrentFileStorageSize) failed";
    }
    auto storageSize2 = result2.Value();

    if (storageSize > storageSize2)
    {
        return testing::AssertionSuccess() << "Storage1 size from API is greater than Storage2 size from API";
    }
    else
    {
        return testing::AssertionFailure() << "Storage1 size from API is not greater than Storage2 size from API: "
                                              "Storage1: '"
                                           << storageSize << "' Storage2: '" << storageSize2 << "'";
    }
}

// Check if the given path has the correct permissions () and is of the correct type (file or directory)
testing::AssertionResult
arePermissionsCorrect(const std::string& filePath, const bool isDirectory)
{
    // Get the stat struct for the path:
    struct ::stat statBuf;
    if (::stat(filePath.c_str(), &statBuf) < 0)
    {
        return testing::AssertionFailure() << "'" << filePath << "' is not accessible";
    }

    // Check that the path is a directory:
    if (isDirectory && !S_ISDIR(statBuf.st_mode))
    {
        return testing::AssertionFailure() << "'" << filePath << "' is not a directory";
    }

    // Check that the path is a regular file:
    if (!isDirectory && !S_ISREG(statBuf.st_mode))
    {
        return testing::AssertionFailure() << "'" << filePath << "' is not a regular file";
    }

    // For the permissions we need to only check the last 9 bits -- "rwxrwxrwx"
    int realPerm = (statBuf.st_mode & 0777);
    int expectedPerm = isDirectory ? S_IRWXU : (S_IRUSR | S_IWUSR);
    if (realPerm != expectedPerm)
    {
        std::stringstream ss;
        ss << "File permission " << std::oct << realPerm << " for '" << filePath << "' is incorrect, expected "
           << std::oct << expectedPerm;
        return testing::AssertionFailure() << ss.str();
    }

    return testing::AssertionSuccess() << "File permission is correct: '" << filePath << "'";
}

// Sets environmental variables for binary tests
void
setBtEnvVar(const std::string& btName,
            const std::string& relative_config_path = "./gen",
            const std::string& version = "1.0.0-0")
{
    char path[PATH_MAX];
    realpath(relative_config_path.c_str(), path);

    setenv("PROCESSIDENTIFIER", btName.c_str(), 1);
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", path, 1);
    setenv("EXECUTABLE_VERSION", version.c_str(), 1);
}

// Checks that a file exists before deleting, and ensures that it's deleted the call to delete the file
testing::AssertionResult
deleteFileAndVerify(const std::string& path)
{
    // If the file to be deleted does not exist, return failure
    if (!Filesystem::PathExists(path))
    {
        return testing::AssertionFailure() << "file " << path << " not found for deleting";
    }

    Filesystem::DeleteFile(path);

    // If the file still exists after deleting, return failure
    if (Filesystem::PathExists(path))
    {
        return testing::AssertionFailure() << "file " << path << " still exists on the filesystem after deleting";
    }

    return testing::AssertionSuccess() << "file " << path << "deleted successfully";
}

// Checks that a directory exists before deleting, and ensures that it's deleted the call to delete the directory
testing::AssertionResult
deleteDirAndVerify(const std::string& path)
{
    // If the directory to be deleted does not exist, return failure
    if (!Filesystem::PathExists(path))
    {
        return testing::AssertionFailure() << "directory " << path << " not found for deleting";
    }

    Filesystem::DeleteFolder(path);

    // If the directory still exists after deleting, return failure
    if (Filesystem::PathExists(path))
    {
        return testing::AssertionFailure() << "directory " << path << " still exists on the filesystem after deleting";
    }

    return testing::AssertionSuccess() << "directory " << path << "deleted successfully";
}

}  // namespace TestUtils

/// @brief Implements operator << for Byte so values of that type can be printed out via ostream
/// @param[in]  os      output stream to insert into
/// @param[in]  obj     Byte object to insert into the output stream
/// @retval reference to the modified output stream
std::ostream&
operator<<(std::ostream& os, const Byte& obj)
{
    os << static_cast<unsigned char>(obj);
    return os;
}

/// @brief Implements operator << for ara::core::Vector<T> so values of that type can be printed out via ostream
/// @param[in]  os      output stream to insert into
/// @param[in]  obj     Vector<T> object to insert into the output stream
/// @retval reference to the modified output stream
template <typename T>
std::ostream&
operator<<(std::ostream& os, const Vector<T>& obj)
{
    os << "{ ";

    for (auto it = obj.begin(); it != obj.end(); ++it)
    {
        if (it != obj.begin())
        {
            os << ", ";
        }
        os << *it;
    }

    os << " }";
    return os;
}

// EXPECT/ASSERT that the value of a Vector<Byte> type object is equivalent to a specific string
#define EXPECT_BYTE_VECTOR_AND_STRING_EQ(vec, str) EXPECT_TRUE(TestUtils::isByteVectorEqualToString((vec), (str)))
#define ASSERT_BYTE_VECTOR_AND_STRING_EQ(vec, str) ASSERT_TRUE(TestUtils::isByteVectorEqualToString((vec), (str)))

// EXPECT/ASSERT that the data in a file is equal to the given string
#define EXPECT_FILE_CONTENT_AND_STRING_EQ(file, str) EXPECT_TRUE(TestUtils::isDataInFileEqualToString((file), (str)))
#define ASSERT_FILE_CONTENT_AND_STRING_EQ(file, str) ASSERT_TRUE(TestUtils::isDataInFileEqualToString((file), (str)))

// EXPECT/ASSERT that the data in a file is equal to the given byte vector
#define EXPECT_FILE_CONTENT_AND_BYTEVEC_EQ(file, vec) EXPECT_TRUE(TestUtils::isDataInFileEqualToByteVector((file), (vec)))
#define ASSERT_FILE_CONTENT_AND_BYTEVEC_EQ(file, vec) ASSERT_TRUE(TestUtils::isDataInFileEqualToByteVector((file), (vec)))

// EXPECT/ASSERT that the value of a key is equal to the given value
#define EXPECT_KEY_VALUE_EQ(kvs, key, data) EXPECT_TRUE(TestUtils::isKeyValueEqual((kvs), (key), (data)))
#define ASSERT_KEY_VALUE_EQ(kvs, key, data) ASSERT_TRUE(TestUtils::isKeyValueEqual((kvs), (key), (data)))

// EXPECT/ASSERT that the file state in a FileInfo is equal to the given state(creationstate, modificationstate)
#define EXPECT_FILE_STATE_EQ(fileInfo, creState, modState) \
    EXPECT_TRUE(TestUtils::isStateInFileInfoEqual(fileInfo, creState, modState))
#define ASSERT_FILE_STATE_EQ(fileInfo, creState, modState) \
    ASSERT_TRUE(TestUtils::isStateInFileInfoEqual(fileInfo, creState, modState))

// EXPECT/ASSERT that the time in a FileInfo is correct
#define EXPECT_FILE_TIME_CMP(beforeFInfo, afterFInfo, modFlg) \
    EXPECT_TRUE(TestUtils::isTimeInFileInfoCorrect(beforeFInfo, afterFInfo, modFlg))
#define ASSERT_FILE_TIME_CMP(beforeFInfo, afterFInfo, modFlg) \
    ASSERT_TRUE(TestUtils::isTimeInFileInfoCorrect(beforeFInfo, afterFInfo, modFlg))

// EXPECT/ASSERT that the storage size managed by Resource Management is correct
#define EXPECT_KEYVALUE_STORAGE_SIZE_EQ(storage, instspec) \
    EXPECT_TRUE(TestUtils::isKeyValueStorageSizeCorrect(storage, instspec))
#define ASSERT_KEYVALUE_STORAGE_SIZE_EQ(storage, instspec) \
    ASSERT_TRUE(TestUtils::isKeyValueStorageSizeCorrect(storage, instspec))
#define EXPECT_FILE_STORAGE_SIZE_EQ(storage, instspec) \
    EXPECT_TRUE(TestUtils::isFileStorageSizeCorrect(storage, instspec))
#define ASSERT_FILE_STORAGE_SIZE_EQ(storage, instspec) \
    ASSERT_TRUE(TestUtils::isFileStorageSizeCorrect(storage, instspec))

// EXPECT/ASSERT that the size of KeyValueStorage managed by Resource Management and expected size match.
#define EXPECT_KEYVALUE_STORAGE_SIZE_EXPECT_EQ(instspec, expectSize) \
    EXPECT_TRUE(TestUtils::isExpectSizeEqKVStorageSize(instspec, expectSize))
#define ASSERT_KEYVALUE_STORAGE_SIZE_EXPECT_EQ(instspec, expectSize) \
    ASSERT_TRUE(TestUtils::isExpectSizeEqKVStorageSize(instspec, expectSize))

// EXPECT/ASSERT that the expected size is greater than the size of KeyValueStorage managed by Resource Management
#define EXPECT_KEYVALUE_STORAGE_SIZE_EXPECT_GT(instspec, expectSize) \
    EXPECT_TRUE(TestUtils::isExpectSizeGtKVStorageSize(instspec, expectSize))
#define ASSERT_KEYVALUE_STORAGE_SIZE_EXPECT_GT(instspec, expectSize) \
    ASSERT_TRUE(TestUtils::isExpectSizeGtKVStorageSize(instspec, expectSize))

// EXPECT/ASSERT that the KeyValueStorage size of instspec1 managed by Resource Management is greater than the
// KeyValueStorage size of instspec2 managed by Resource Management
#define EXPECT_KEYVALUE_STORAGE_SIZE_GT(instspec1, instspec2) \
    EXPECT_TRUE(TestUtils::isKVStorageSizeGt(instspec1, instspec2))
#define ASSERT_KEYVALUE_STORAGE_SIZE_GT(instspec1, instspec2) \
    ASSERT_TRUE(TestUtils::isKVStorageSizeGt(instspec1, instspec2))

// EXPECT/ASSERT that the size of FileStorage managed by Resource Management and expected size match.
#define EXPECT_FILE_STORAGE_SIZE_EXPECT_EQ(instspec, expectSize) \
    EXPECT_TRUE(TestUtils::isExpectSizeEqFStorageSize(instspec, expectSize))
#define ASSERT_FILE_STORAGE_SIZE_EXPECT_EQ(instspec, expectSize) \
    ASSERT_TRUE(TestUtils::isExpectSizeEqFStorageSize(instspec, expectSize))

// EXPECT/ASSERT that the expectSize is greater than the size of FileStorage managed by Resource Management
#define EXPECT_FILE_STORAGE_SIZE_EXPECT_GT(instspec, expectSize) \
    EXPECT_TRUE(TestUtils::isExpectSizeGtFStorageSize(instspec, expectSize))
#define ASSERT_FILE_STORAGE_SIZE_EXPECT_GT(instspec, expectSize) \
    ASSERT_TRUE(TestUtils::isExpectSizeGtFStorageSize(instspec, expectSize))

// EXPECT/ASSERT that the FileStorage size of instspec1 managed by Resource Management is greater than the FileStorage
// size of instspec2  managed by Resource Management
#define EXPECT_FILE_STORAGE_SIZE_GT(instspec1, instspec2) EXPECT_TRUE(TestUtils::isFStorageSizeGt(instspec1, instspec2))
#define ASSERT_FILE_STORAGE_SIZE_GT(instspec1, instspec2) ASSERT_TRUE(TestUtils::isFStorageSizeGt(instspec1, instspec2))

#define EXPECT_FILE_PERMISSIONS_CORRECT(path) EXPECT_TRUE(TestUtils::arePermissionsCorrect(path, false))
#define EXPECT_DIR_PERMISSIONS_CORRECT(path) EXPECT_TRUE(TestUtils::arePermissionsCorrect(path, true))

#endif  // TESTING_H
