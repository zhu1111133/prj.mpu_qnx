#ifndef COMMON_REDUNDANCY_HELPER_H
#define COMMON_REDUNDANCY_HELPER_H

#include "filesystem.h"

#include "ara/core/string_view.h"

#include <gtest/gtest.h>

#include <string>

namespace tests
{

/// @brief Helper for accessing, corrupting, and overwriting implementation files used for redundancy handling.
class RedundancyHelper
{
public:
    /// @brief Constructor accepting FileStorage or KeyValueStorage path and File shortName (if using FS).
    RedundancyHelper(const std::string& storagePath, const std::string& fileName)
    {
        m_pathBase += storagePath;
        if (!m_pathBase.empty() && m_pathBase.back() != '/')
        {
            m_pathBase += '/';
        }

        if (!fileName.empty())
        {
            m_pathBase += fileName;
            if (!m_pathBase.empty() && m_pathBase.back() != '/')
            {
                m_pathBase += '/';
            }
        }
    }

    /// @brief Constructor accepting FileStorage path and File shortName.
    RedundancyHelper(ara::core::StringView fsPath, ara::core::StringView fileName)
        : RedundancyHelper(std::string(fsPath.data(), fsPath.size()), std::string(fileName.data(), fileName.size()))
    { }

    /// @brief Get the full path for the master file.
    [[nodiscard]] std::string
    GetPathMaster() const
    {
        return m_pathBase + "master";
    }

    /// @brief Get the full path for the CRC file.
    /// @note This does not check that the path is valid and points to an existing file.
    [[nodiscard]] std::string
    GetPathCRC() const
    {
        return m_pathBase + "crc";
    }

    /// @brief Get the full path for a given MOutOfN backup file.
    /// @note This does not check that the path is valid and points to an existing file.
    [[nodiscard]] std::string
    GetPathMOutOfN(int x) const
    {
        return m_pathBase + std::to_string(x);
    }

    /// @brief Truncate master file.
    [[nodiscard]] testing::AssertionResult
    TruncateMaster() const
    {
        return TruncateFileIfExists(GetPathMaster());
    }

    /// @brief Truncate CRC file.
    [[nodiscard]] testing::AssertionResult
    TruncateCRC() const
    {
        return TruncateFileIfExists(GetPathCRC());
    }

    /// @brief Truncate a given MOutOfN backup file.
    [[nodiscard]] testing::AssertionResult
    TruncateMOutOfNSingle(int x) const
    {
        return TruncateFileIfExists(GetPathMOutOfN(x));
    }

    /// @brief Truncate an inclusive range of MOutOfN backup files.
    [[nodiscard]] testing::AssertionResult
    TruncateMOutOfNRange(int first, int last) const
    {
        auto ar = testing::AssertionSuccess();

        // check preconditions are met
        if (first > last)
        {
            ar = testing::AssertionFailure() << "Invalid range passed to function; pre-condition first(" << first
                                             << ") <= last(" << last << ") failed";
        }
        else if (first <= 0)
        {
            ar = testing::AssertionFailure() << "Invalid value for start of range passed to function; precondition "
                                                "first ("
                                             << first << ") > 0 failed";
        }

        // loop over exclusive range (i.e. not including last, so as not to cause UB if last == INT_MAX)
        for (; static_cast<bool>(ar) && first < last; ++first)
        {
            ar = TruncateMOutOfNSingle(first);
        }

        // truncate last separately
        if (ar)
        {
            ar = TruncateMOutOfNSingle(first);
        }

        return ar;
    }

    /// @brief Corrupt master file.
    [[nodiscard]] testing::AssertionResult
    CorruptMaster() const
    {
        return CorruptFileIfExists(GetPathMaster());
    }

    /// @brief Corrupt CRC file.
    [[nodiscard]] testing::AssertionResult
    CorruptCRC() const
    {
        return CorruptFileIfExists(GetPathCRC());
    }

    /// @brief Corrupt a given MOutOfN backup file.
    [[nodiscard]] testing::AssertionResult
    CorruptMOutOfNSingle(int x) const
    {
        return CorruptFileIfExists(GetPathMOutOfN(x));
    }

    /// @brief Corrupt an inclusive range of MOutOfN backup files.
    [[nodiscard]] testing::AssertionResult
    CorruptMOutOfNRange(int first, int last) const
    {
        auto ar = testing::AssertionSuccess();

        // check preconditions are met
        if (first > last)
        {
            ar = testing::AssertionFailure() << "Invalid range passed to function; pre-condition first(" << first
                                             << ") <= last(" << last << ") failed";
        }
        else if (first <= 0)
        {
            ar = testing::AssertionFailure() << "Invalid value for start of range passed to function; precondition "
                                                "first ("
                                             << first << ") > 0 failed";
        }

        // loop over exclusive range (i.e. not including last, so as not to cause UB if last == INT_MAX)
        for (; static_cast<bool>(ar) && first < last; ++first)
        {
            ar = CorruptMOutOfNSingle(first);
        }

        // corrupt last separately
        if (ar)
        {
            ar = CorruptMOutOfNSingle(first);
        }

        return ar;
    }

    /// @brief Overwrite master file from the start of the file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteMaster(const std::string& data) const
    {
        return OverwriteFileIfExists(GetPathMaster(), data);
    }

    /// @brief Overwrite master file from the start of the file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteMaster(ara::core::StringView data) const
    {
        std::string str(data.data(), data.size());
        return OverwriteMaster(str);
    }

    /// @brief Overwrite CRC file from the start of the file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteCRC(const std::string& data) const
    {
        return OverwriteFileIfExists(GetPathCRC(), data);
    }

    /// @brief Overwrite CRC file from the start of the file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteCRC(ara::core::StringView data) const
    {
        std::string str(data.data(), data.size());
        return OverwriteCRC(str);
    }

    /// @brief Overwrite a given MOutOfN backup file from the start of the file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteMOutOfNSingle(int x, const std::string& data) const
    {
        return OverwriteFileIfExists(GetPathMOutOfN(x), data);
    }

    /// @brief Overwrite a given MOutOfN backup file from the start of the file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteMOutOfNSingle(int x, ara::core::StringView data) const
    {
        std::string str(data.data(), data.size());
        return OverwriteMOutOfNSingle(x, str);
    }

    /// @brief Overwrite an inclusive range of MOutOfN backup files from the start of each file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteMOutOfNRange(int first, int last, const std::string& data) const
    {
        auto ar = testing::AssertionSuccess();

        // check preconditions are met
        if (first > last)
        {
            ar = testing::AssertionFailure() << "Invalid range passed to function; pre-condition first(" << first
                                             << ") <= last(" << last << ") failed";
        }
        else if (first <= 0)
        {
            ar = testing::AssertionFailure() << "Invalid value for start of range passed to function; precondition "
                                                "first ("
                                             << first << ") > 0 failed";
        }

        // loop over exclusive range (i.e. not including last, so as not to cause UB if last == INT_MAX)
        for (; static_cast<bool>(ar) && first < last; ++first)
        {
            ar = OverwriteMOutOfNSingle(first, data);
        }

        // corrupt last separately
        if (ar)
        {
            ar = OverwriteMOutOfNSingle(first, data);
        }

        return ar;
    }

    /// @brief Overwrite an inclusive range of MOutOfN backup files from the start of each file with provided data.
    [[nodiscard]] testing::AssertionResult
    OverwriteMOutOfNRange(int first, int last, ara::core::StringView data) const
    {
        std::string str(data.data(), data.size());
        return OverwriteMOutOfNRange(first, last, str);
    }

private:
    /// @brief Truncate a given file if it exists.
    [[nodiscard]] static testing::AssertionResult
    TruncateFileIfExists(const std::string& path)
    {
        if (!Filesystem::PathExists(path))
        {
            return testing::AssertionFailure() << "Failed to truncate file at path " << path << " (file does not exist)";
        }
        else
        {
            Filesystem::WriteToFile(path, "");
            if ("" != Filesystem::ReadFromFile(path))
            {
                return testing::AssertionFailure() << "Failed to truncate file at path " << path << " (write failed)";
            }
            else
            {
                return testing::AssertionSuccess();
            }
        }
    }

    /// @brief Corrupt a given file if it exists.
    [[nodiscard]] static testing::AssertionResult
    CorruptFileIfExists(const std::string& path)
    {
        if (!Filesystem::PathExists(path))
        {
            return testing::AssertionFailure() << "Failed to corrupt file at path " << path << " (file does not exist)";
        }
        else
        {
            auto oldData = Filesystem::ReadFromFile(path);
            Filesystem::CorruptFile(path);
            if (oldData == Filesystem::ReadFromFile(path))
            {
                return testing::AssertionFailure() << "Failed to corrupt file at path " << path
                                                   << " (write failed or random value was same as original value)";
            }
            else
            {
                return testing::AssertionSuccess();
            }
        }
    }

    /// @brief Overwrite a given file from the start of the file with provided data if the file exists.
    [[nodiscard]] static testing::AssertionResult
    OverwriteFileIfExists(const std::string& path, const std::string& data)
    {
        if (!Filesystem::PathExists(path))
        {
            return testing::AssertionFailure() << "Failed to overwrite file at path " << path << " (file does not exist)";
        }
        else
        {
            Filesystem::WriteToFile(path, data);
            if (data != Filesystem::ReadFromFile(path))
            {
                return testing::AssertionFailure() << "Failed to overwrite file at path " << path << " (write failed)";
            }
            else
            {
                return testing::AssertionSuccess();
            }
        }
    }

    // data member
    std::string m_pathBase;
};

}  // namespace tests

// helper EXPECT truncate macros
#define EXPECT_REDUNDANCY_TRUNCATE_MASTER (rh) EXPECT_TRUE((rh).TruncateMaster())
#define EXPECT_REDUNDANCY_TRUNCATE_CRC (rh) EXPECT_TRUE((rh).TruncateCRC())
#define EXPECT_REDUNDANCY_TRUNCATE_MOUTOFN_SINGLE (rh, x) EXPECT_TRUE((rh).TruncateMOutOfNSingle((x)))
#define EXPECT_REDUNDANCY_TRUNCATE_MOUTOFN_RANGE \
    (rh, first, last) EXPECT_TRUE((rh).TruncateMOutOfNRange((first), (last)))

// helper EXPECT corrupt macros
#define EXPECT_REDUNDANCY_CORRUPT_MASTER (rh) EXPECT_TRUE((rh).CorruptMaster())
#define EXPECT_REDUNDANCY_CORRUPT_CRC (rh) EXPECT_TRUE((rh).CorruptCRC())
#define EXPECT_REDUNDANCY_CORRUPT_MOUTOFN_SINGLE (rh, x) EXPECT_TRUE((rh).CorruptMOutOfNSingle((x)))
#define EXPECT_REDUNDANCY_CORRUPT_MOUTOFN_RANGE (rh, first, last) EXPECT_TRUE((rh).CorruptMOutOfNRange((first), (last)))

// helper EXPECT overwrite macros
#define EXPECT_REDUNDANCY_OVERWRITE_MASTER (rh, data) EXPECT_TRUE((rh).OverwriteMaster((data)))
#define EXPECT_REDUNDANCY_OVERWRITE_CRC (rh, data) EXPECT_TRUE((rh).OverwriteCRC((data)))
#define EXPECT_REDUNDANCY_OVERWRITE_MOUTOFN_SINGLE (rh, x, data) EXPECT_TRUE((rh).OverwriteMOutOfNSingle((x), (data)))
#define EXPECT_REDUNDANCY_OVERWRITE_MOUTOFN_RANGE \
    (rh, first, last, data) EXPECT_TRUE((rh).OverwriteMOutOfNRange((first), (last), (data)))

// helper ASSERT truncate macros
#define ASSERT_REDUNDANCY_TRUNCATE_MASTER (rh) ASSERT_TRUE((rh).TruncateMaster())
#define ASSERT_REDUNDANCY_TRUNCATE_CRC (rh) ASSERT_TRUE((rh).TruncateCRC())
#define ASSERT_REDUNDANCY_TRUNCATE_MOUTOFN_SINGLE (rh, x) ASSERT_TRUE((rh).TruncateMOutOfNSingle((x)))
#define ASSERT_REDUNDANCY_TRUNCATE_MOUTOFN_RANGE \
    (rh, first, last) ASSERT_TRUE((rh).TruncateMOutOfNRange((first), (last)))

// helper ASSERT corrupt macros
#define ASSERT_REDUNDANCY_CORRUPT_MASTER (rh) ASSERT_TRUE((rh).CorruptMaster())
#define ASSERT_REDUNDANCY_CORRUPT_CRC (rh) ASSERT_TRUE((rh).CorruptCRC())
#define ASSERT_REDUNDANCY_CORRUPT_MOUTOFN_SINGLE (rh, x) ASSERT_TRUE((rh).CorruptMOutOfNSingle((x)))
#define ASSERT_REDUNDANCY_CORRUPT_MOUTOFN_RANGE (rh, first, last) ASSERT_TRUE((rh).CorruptMOutOfNRange((first), (last)))

// helper ASSERT overwrite macros
#define ASSERT_REDUNDANCY_OVERWRITE_MASTER (rh, data) ASSERT_TRUE((rh).OverwriteMaster((data)))
#define ASSERT_REDUNDANCY_OVERWRITE_CRC (rh, data) ASSERT_TRUE((rh).OverwriteCRC((data)))
#define ASSERT_REDUNDANCY_OVERWRITE_MOUTOFN_SINGLE (rh, x, data) ASSERT_TRUE((rh).OverwriteMOutOfNSingle((x), (data)))
#define ASSERT_REDUNDANCY_OVERWRITE_MOUTOFN_RANGE \
    (rh, first, last, data) ASSERT_TRUE((rh).OverwriteMOutOfNRange((first), (last), (data)))

#endif  // COMMON_REDUNDANCY_HELPER_H
