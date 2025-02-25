#ifndef FILEUTILITIES_HPP
#define FILEUTILITIES_HPP

#include "typesdefine.hpp"

namespace generic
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

// Create multi-level directories
bool createPath(const Char* file);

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
    File(File&& obj) = default;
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
    String m_Path;           /// variable that holds the path
    FileType m_Type;         /// variable that holds the type[directyroy or file]
    UInt64 m_nestCount = 0;  /// variable that holds the nest count
};

/// Get the All Files And Dirs object
Vector<File> getAllFilesAndDirs(const String& rootPath);
void copyAllFiles(const String& fromDir, const String& toDir);
void deleteAllFiles(const String& dir);
void deleteFile(const String& fileName);

UInt64 getDiskSpace(const String& path);

}  // namespace utl
}  // namespace generic
#endif
