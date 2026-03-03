
/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/fileUtility.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef FILEUTILITIES_HPP
#define FILEUTILITIES_HPP

#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1052, 2214 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2214 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
/// Get the size of a file
std::size_t fileGetSize(const String& fileName);

/// Get all files size of a folder, including the folders size
std::size_t dirGetSize(const String& dir);

/// Get the file content in a buffer
void fileGetBuffer(const String& fileName, char* buffer, std::size_t size);

void copyFile(const Char* fromFileName, const Char* toFileName);

Bool fileExists(const String& fileName);
Bool dirExists(const String& dir);
Bool createDir(const String& dir);

String fileGetDir(const String& fileName);
String fileGetName(const String& fileName);

void printFile(std::ostream& ostr, const String& filename);

// Create multi-level directories
bool createPath(const Char* file);

bool tryLockFile(Int32 fd, Int32 timeoutMs);
void unLockFile(Int32 fd);

/// Enum class that holds the type of the file
enum class FileType : UInt8
{
    kFile = 1,  /// enum value 1 kFile
    kDir = 2,   /// enum value 2 kDir
};

/// Class for utility methods using files
class File final
{
public:
    /// Default constructor deleted.
    File() = delete;
    /// Copy constructor.
    File(const File& obj) = default;
    /// Move constructor.
    File(File&& obj) /*PRQA S 2634 EOF*/
        : m_Path(std::move(obj.m_Path))
        , m_Type{std::move(obj.m_Type)}
        , m_nestCount{std::move(obj.m_nestCount)}
    {
    }
    /// Copy assignment.
    File& operator=(const File&) = delete;
    /// Move assignment.
    /* RULECHECKER_comment(1,1, check_member_function_missing_const, "false positive, see PWI #35782", false); */
    File& operator=(File&&) = default;
    /// Default destructor.
    ~File() = default;

    /// Explicit parameterized constructor.
    explicit File(const String& path, FileType type);

    /// Getter for the path of the file
    String getPath() const;

    /// Gets the nested count for the file or directory
    std::uint64_t getNestCount() const;

    /// Verify if it is directory
    bool isDirectory() const;

    /// Verify if it is file
    bool isFile() const;

private:
    String m_Path;          /// variable that holds the path
    FileType m_Type;        /// variable that holds the type[directyroy or file]
    UInt64 m_nestCount{0};  /// variable that holds the nest count
};

/// Get the All Files And Dirs object
Vector<File> getAllFilesAndDirs(const String& rootPath);
void copyAllFiles(const String& fromDir, const String& toDir);
void deleteAllFiles(const String& dir);
void deleteFile(const String& fileName);
void renameFile(const String& oldName, const String& newName);
String getCurrentPath();

UInt64 getDiskSpace(const String& path);

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
#endif
