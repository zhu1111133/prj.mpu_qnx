/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COMMON_FILE_STORAGE_HELPER_H
#define COMMON_FILE_STORAGE_HELPER_H

#include "TestUtils.h"

#include "ara/per/file_storage.h"

#include <gtest/gtest.h>

#include <string>

/// @brief Helper for handling files through persistency APIs
class FileStorageHelper
{
public:
    /// @brief Removes all data from a file, turning it into an empty file. File must already exist.
    [[nodiscard]] static testing::AssertionResult
    TruncateFile(ara::per::FileStorage& fs, ara::core::StringView fileName) noexcept
    {
        auto ar = testing::AssertionSuccess();

        // check file exists
        if (!(ar = TestUtils::isResultValueEqual(fs.FileExists(fileName), true)))
        {
            return ar;
        }

        // open file for reading and writing (get read-write accessor)
        auto rwaRes = fs.OpenFileReadWrite(fileName);
        if (!(ar = TestUtils::isResultSuccess(rwaRes)))
        {
            return ar;
        }
        auto rwa = std::move(rwaRes).Value();

        // truncate file and sync
        if (!(ar = TestUtils::isResultSuccess(rwa->SetFileSize(0))))
        {
            return ar;
        }
        if (!(ar = TestUtils::isResultSuccess(rwa->SyncToFile())))
        {
            return ar;
        }

        // check file size
        if (!(ar = TestUtils::isResultValueEqual(rwa->GetSize(), 0)))
        {
            return ar;
        }

        // success
        return ar;
    }

    /// @brief Removes all data from a file, turning it into an empty file. File must already exist.
    [[nodiscard]] static testing::AssertionResult
    TruncateFile(ara::per::FileStorage& fs, const std::string& fileName) noexcept
    {
        ara::core::StringView araFileName(fileName.c_str(), fileName.size());
        return TruncateFile(fs, araFileName);
    }

    /// @brief Writes data to file, ensuring it is synced. File is created if it does not exist.
    /// @note The default OpenMode (kAtTheBeginning) overwrites the existing data from the start of the file.
    [[nodiscard]] static testing::AssertionResult
    WriteToFileWithCreation(ara::per::FileStorage& fs,
                            ara::core::StringView fileName,
                            ara::core::StringView data,
                            ara::per::OpenMode mode = ara::per::OpenMode::kAtTheBeginning) noexcept
    {
        auto ar = testing::AssertionSuccess();

        // open file for reading and writing (get read-write accessor)
        auto rwaRes = fs.OpenFileReadWrite(fileName, mode);
        if (!(ar = TestUtils::isResultSuccess(rwaRes)))
        {
            return ar;
        }
        auto rwa = std::move(rwaRes).Value();

        // write data to file and sync
        if (!(ar = TestUtils::isResultSuccess(rwa->WriteText())))
        {
            return ar;
        }
        if (!(ar = TestUtils::isResultSuccess(rwa->SyncToFile())))
        {
            return ar;
        }

        // check file contents
        if (!(ar = TestUtils::isResultValueEqual(rwa->ReadText(), data)))
        {
            return ar;
        }

        // success
        return ar;
    }

    /// @brief Writes data to file, ensuring it is synced. File is created if it does not exist.
    /// @note The default OpenMode (kAtTheBeginning) overwrites the existing data from the start of the file.
    [[nodiscard]] static testing::AssertionResult
    WriteToFileWithCreation(ara::per::FileStorage& fs,
                            const std::string& fileName,
                            const std::string& data,
                            ara::per::OpenMode mode = ara::per::OpenMode::kAtTheBeginning) noexcept
    {
        ara::core::StringView araFileName(fileName.c_str(), fileName.size());
        ara::core::StringView araData(data.c_str(), data.size());
        return WriteToFileWithCreation(fs, araFileName, araData, mode);
    }

    /// @brief Writes data to file, ensuring it is synced. File must already exist.
    /// @note The default OpenMode (kAtTheBeginning) overwrites the existing data from the start of the file.
    [[nodiscard]] static testing::AssertionResult
    WriteToFile(ara::per::FileStorage& fs,
                ara::core::StringView fileName,
                ara::core::StringView data,
                ara::per::OpenMode mode = ara::per::OpenMode::kAtTheBeginning) noexcept
    {

        // check file exists
        auto ar = testing::AssertionSuccess();
        if (!(ar = TestUtils::isResultValueEqual(fs.FileExists(fileName), true)))
        {
            return ar;
        }

        // defer to WithCreation variant
        return WriteToFileWithCreation(fs, fileName, data, mode);
    }

    /// @brief Writes data to file, ensuring it is synced. File must already exist.
    /// @note The default OpenMode (kAtTheBeginning) overwrites the existing data from the start of the file.
    [[nodiscard]] static testing::AssertionResult
    WriteToFile(ara::per::FileStorage& fs,
                ara::core::StringView fileName,
                ara::core::StringView data,
                ara::per::OpenMode mode = ara::per::OpenMode::kAtTheBeginning) noexcept
    {
        ara::core::StringView araFileName(fileName.c_str(), fileName.size());
        ara::core::StringView araData(data.c_str(), data.size());
        return WriteToFile(fs, araFileName, araData, mode);
    }

    /// @brief Reads all data from file. File must already exist.
    /// @note This will overwrite any existing data in dataOut.
    [[nodiscard]] static testing::AssertionResult
    ReadFile(ara::per::FileStorage& fs, ara::core::StringView fileName, ara::core::String& dataOut) noexcept
    {
        auto ar = testing::AssertionSuccess();

        // check file exists
        if (!(ar = TestUtils::isResultValueEqual(fs.FileExists(fileName), true)))
        {
            return ar;
        }

        // open file for reading (get read-only accessor)
        auto raRes = fs.OpenFileReadOnly(fileName);
        if (!(ar = TestUtils::isResultSuccess(raRes)))
        {
            return ar;
        }
        auto ra = std::move(ra).Value();

        // read data from file
        auto contentRes = ra->ReadText();
        if (!(ar = TestUtils::isResultSuccess(contentRes)))
        {
            return ar;
        }
        dataOut = std::move(std::move(contentRes).Value());

        // success
        return ar;
    }

    /// @brief Reads all data from file. File must already exist.
    /// @note This will overwrite any existing data in dataOut.
    [[nodiscard]] static testing::AssertionResult
    ReadFile(ara::per::FileStorage& fs, const std::string& fileName, std::string& dataOut) noexcept
    {
        ara::core::StringView araFileName(fileName.c_str(), fileName.size());
        ara::core::String araDataOut;
        auto ar = ReadFile(fs, araFileName, araDataOut);
        dataOut = araDataOut;
        return ar;
    }

    /// @brief Checks data from file matches given data. File must already exist.
    [[nodiscard]] static testing::AssertionResult
    CompareFileContentsEq(ara::per::FileStorage& fs, ara::core::StringView fileName, ara::core::StringView expected) noexcept
    {
        auto ar = testing::AssertionSuccess();

        // check file exists
        if (!(ar = TestUtils::isResultValueEqual(fs.FileExists(fileName), true)))
        {
            return ar;
        }

        // open file for reading (get read-only accessor)
        auto raRes = fs.OpenFileReadOnly(fileName);
        if (!(ar = TestUtils::isResultSuccess(raRes)))
        {
            return ar;
        }
        auto ra = std::move(ra).Value();

        // check file contents
        if (!(ar = TestUtils::isResultValueEqual(ra->ReadText(), expected)))
        {
            return ar;
        }

        // success
        return ar;
    }

    /// @brief Checks data from file matches given data. File must already exist.
    [[nodiscard]] static testing::AssertionResult
    CompareFileContentsEq(ara::per::FileStorage& fs, const std::string& fileName, const std::string& expected) noexcept
    {
        ara::core::StringView araFileName(fileName.c_str(), fileName.size());
        ara::core::StringView araExpected(expected.c_str(), expected.size());
        return CompareFileContentsEq(fs, araFileName, araExpected);
    }
};

// helper EXPECT macros
#define EXPECT_FILE_STORAGE_TRUNCATE (fs, fileName) EXPECT_TRUE(FileStorageHelper::TruncateFile((fs), (fileName)))
#define EXPECT_FILE_STORAGE_WRITE \
    (fs, fileName, data) EXPECT_TRUE(FileStorageHelper::WriteToFile((fs), (fileName), (data)))
#define EXPECT_FILE_STORAGE_WRITE_MODE \
    (fs, fileName, data, mode) EXPECT_TRUE(FileStorageHelper::WriteToFile((fs), (fileName), (data), (mode)))
#define EXPECT_FILE_STORAGE_WRITE_CREATE \
    (fs, fileName, data) EXPECT_TRUE(FileStorageHelper::WriteToFileWithCreation((fs), (fileName), (data)))
#define EXPECT_FILE_STORAGE_WRITE_CREATE_MODE \
    (fs, fileName, data, mode) EXPECT_TRUE(FileStorageHelper::WriteToFileWithCreation((fs), (fileName), (data), (mode)))
#define EXPECT_FILE_STORAGE_READ \
    (fs, fileName, dataOut) EXPECT_TRUE(FileStorageHelper::ReadFile((fs), (fileName), (dataOut)))
#define EXPECT_FILE_STORAGE_CONTENTS_EQ \
    (fs, fileName, expected) EXPECT_TRUE(FileStorageHelper::CompareFileContentsEq((fs), (fileName), (expected)))

// helper ASSERT macros
#define ASSERT_FILE_STORAGE_TRUNCATE (fs, fileName) ASSERT_TRUE(FileStorageHelper::TruncateFile((fs), (fileName)))
#define ASSERT_FILE_STORAGE_WRITE \
    (fs, fileName, data) ASSERT_TRUE(FileStorageHelper::WriteToFile((fs), (fileName), (data)))
#define ASSERT_FILE_STORAGE_WRITE_MODE \
    (fs, fileName, data, mode) ASSERT_TRUE(FileStorageHelper::WriteToFile((fs), (fileName), (data), (mode)))
#define ASSERT_FILE_STORAGE_WRITE_CREATE \
    (fs, fileName, data) ASSERT_TRUE(FileStorageHelper::WriteToFileWithCreation((fs), (fileName), (data)))
#define ASSERT_FILE_STORAGE_WRITE_CREATE_MODE \
    (fs, fileName, data, mode) ASSERT_TRUE(FileStorageHelper::WriteToFileWithCreation((fs), (fileName), (data), (mode)))
#define ASSERT_FILE_STORAGE_READ \
    (fs, fileName, dataOut) ASSERT_TRUE(FileStorageHelper::ReadFile((fs), (fileName), (dataOut)))
#define ASSERT_FILE_STORAGE_CONTENTS_EQ \
    (fs, fileName, expected) ASSERT_TRUE(FileStorageHelper::CompareFileContentsEq((fs), (fileName), (expected)))

#endif  // COMMON_FILE_STORAGE_HELPER_H
