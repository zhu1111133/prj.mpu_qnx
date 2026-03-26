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

/// @file         src/lib/utl/fileUtility.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include "fileUtility.hpp"

#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <algorithm>
#include <iostream>
#include <sys/statvfs.h>
#include <unistd.h>
#include <fcntl.h>
#include <filesystem>
#include <system_error>
/* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
// PRQA S 2427 EOF # POSIX API (stat, open, S_ISDIR) requires fundamental types from system headers

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
std::size_t fileGetSize(const String& fileName)
{
    std::size_t size = 0;

    if(fileName.empty()){
        return size;
    }

    std::ifstream ifs;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    ifs.open(fileName.c_str(), static_cast<std::ios_base::openmode>(std::ios::in) |
                           static_cast<std::ios_base::openmode>(std::ios::binary));

    if (!ifs.good()) {
        ifs.close();
        return size;
    }

    std::streambuf* const pbuf = ifs.rdbuf();

    if (pbuf == nullptr) {
        ifs.close();
        return size;
    }

    size = pbuf->pubseekoff(0, ifs.end);

    ifs.close();

    return size;
}

std::size_t dirGetSize(const String& dir)
{
    struct dirent* entry{nullptr};
    struct stat statbuf
    {
    };
    std::size_t totalSize = 0;
    DIR* const dp = opendir(dir.c_str());
    if (dp == nullptr) {
        return 0;
    }
    //folder itself size
    if (lstat(dir.c_str(), &statbuf) != 0) {
        std::ignore = closedir(dp); /*PRQA S 4741, 4851 EOF*/
        return 0;
    }
    totalSize += static_cast<std::size_t>(statbuf.st_size);
    entry = readdir(dp);
    while (entry != nullptr) {
        const String dname{entry->d_name}; /*PRQA S 3840 ++*/
        const String subdir = dir + "/" + dname;
        if (lstat(subdir.c_str(), &statbuf) != 0) {
            totalSize = 0;
            break;
        }
        /* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */
        if (S_ISDIR(static_cast<unsigned int>(statbuf.st_mode))) { /* PRQA S 3008, 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 # S_IFMT constant is signed in POSIX headers */
            if (dname == "." || dname == "..") {
                entry = readdir(dp);
                continue;
            }
            /* PRQA S 1521 EOF #RB_DEVIATION_PJ-W3_rcma_1521 */
            const std::size_t subDirSize = dirGetSize(subdir.c_str());
            totalSize += subDirSize;
        }
        else {
            totalSize += static_cast<std::size_t>(statbuf.st_size);
        }
        entry = readdir(dp);
    }
    std::ignore = closedir(dp);
    return totalSize;
}

void fileGetBuffer(const String& fileName, Char* buffer, std::size_t size)
{

    if(fileName.empty()){
        return;
    }

    std::ifstream ifs;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    ifs.open(fileName.c_str(), static_cast<std::ios_base::openmode>(std::ios::in) |
                           static_cast<std::ios_base::openmode>(std::ios::binary));

    if (!ifs.good()) {
        ifs.close();
        return;
    }

    std::streambuf* const pbuf = ifs.rdbuf();

    if (pbuf == nullptr) {
        ifs.close();
        return;
    }

    std::ignore = pbuf->sgetn(buffer, size); /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/

    ifs.close();
}

void copyFile(const Char* fromFileName, const Char* toFileName)
{
    if (!fromFileName || !toFileName) {
        return; 
    }
    const std::ifstream ifs(fromFileName,
                            static_cast<std::ios_base::openmode>(std::ios::in) |
                                static_cast<std::ios_base::openmode>(std::ios::binary));
    if (!ifs.is_open()) {
        std::cerr << "copyFile: failed to open source file: " << fromFileName << std::endl;
        return;
    }
    std::ofstream ofs(toFileName,
                      static_cast<std::ios_base::openmode>(std::ios::out) |
                          static_cast<std::ios_base::openmode>(std::ios::binary));
    if (!ofs.is_open()) {
        std::cerr << "copyFile: failed to open destination file: " << toFileName << std::endl;
        return;
    }
    ofs << ifs.rdbuf();
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    ofs.close();
    const Int32 ret = chmod(fromFileName, static_cast<mode_t>(511));
    if (ret != 0) {
        /* PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224 */
        std::cerr << "copyFile: failed chmod: " << fromFileName << " error, errno: " << errno << std::endl;
    }
}

Bool fileExists(const String& fileName)
{
    if (fileName.length() == 0) {
        return false;
    }

    std::ifstream ifs;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    ifs.open(fileName.c_str());
    return ifs.is_open();
}

Bool dirExists(const String& dir)
{
    errno = 0;
    DIR* const dp = opendir(dir.c_str());
    if (nullptr != dp) {
        std::ignore = closedir(dp);
        return true;
    }
    std::cerr << "dirExists: opendir " << dir << " error, errno: " << errno << " (" << std::error_code(errno, std::generic_category()).message() << ")" << std::endl;
    return false;
}

Bool createDir(const String& dir)
{
    /* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */
    /* PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224 */
    errno = 0;
    if (mkdir(dir.c_str(), 0777) != 0) {
        std::cerr << "createDir: mkdir " << dir << " error, errno: " << errno << " (" << std::error_code(errno, std::generic_category()).message() << ")" << std::endl;
        if (errno == EEXIST) {
            std::cerr << "Directory already exists, continuing... " << dir << std::endl;
            return true;
        }
        return false;
    }
    return true;
}

String fileGetDir(const String& fileName)
{
    if (fileName.empty() || fileName.at(fileName.size() - 1) == '/') {
        return fileName;
    }
    const size_t pos = fileName.rfind('/');
    if (pos == String::npos) {
        return fileName;
    }
    else if (pos == 0) {
        return "/";
    }
    else {
        return fileName.substr(0, pos);
    }
}

String fileGetName(const String& fileName)
{
    if (fileName.empty() || fileName.at(fileName.size() - 1) == '/') {
        return "";
    }
    const size_t pos = fileName.rfind('/');
    if (pos == String::npos) {
        return fileName;
    }
    else {
        return fileName.substr(pos + 1, fileName.size() - pos);
    }
}

void printFile(std::ostream& ostr, const String& filename)
{
    std::ifstream file;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    file.open(filename.c_str());
    if (file.is_open()) {
        ostr << file.rdbuf();
        file.close();
    }
}

bool tryLockFile(Int32 fd, Int32 timeoutMs)
{
    if (fd < 0) {
        return false;
    }

    // Use a write lock (exclusive lock)
    struct flock fl
    {
    };
    fl.l_type = F_WRLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;
    fl.l_pid = 0;

    const Int32 count = timeoutMs / 100;
    Int32 i = 0;

    do {
        /* PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224 */
        errno = 0;
        const Int32 result = fcntl(fd, F_SETLK, &fl);
        if (result == 0) {
            return true;
        }
        else if (errno != EACCES && errno != EAGAIN) {
            std::cerr << "tryLockFile: fcntl error, errno: " << errno << " (" << std::error_code(errno, std::generic_category()).message() << ")" << std::endl;
            return false;
        }
        else {
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        i++;
    } while (i < count);

    return false;
}

void unLockFile(Int32 fd)
{
    if (fd > 0) {
        // this not work in Linux aarch
        // Int32 result = flock(fd, LOCK_UN);
        struct flock fl
        {
        };
        fl.l_type = F_UNLCK;
        fl.l_whence = SEEK_SET;
        fl.l_start = 0;
        fl.l_len = 0;
        fl.l_pid = 0;

        const Int32 result = fcntl(fd, F_SETLK, &fl);
        if (result != 0) {
            std::cerr << "unlock error " << result << std::endl;
            std::cerr << "unLockFile: fcntl unlock error, errno: " << errno << " (" << std::error_code(errno, std::generic_category()).message() << ")" << std::endl;
        }
    }
}

File::File(const String& path, FileType type)
    : m_Path(path)
    , m_Type{type}
{
    for (const auto ch : path) {
        if (ch == '/') {
            m_nestCount++;
        }
    }
    if (type == FileType::kFile) {
        m_nestCount++;
    }
}
UInt64 File::getNestCount() const
{
    return m_nestCount;
}
String File::getPath() const
{
    return m_Path;
}

bool File::isDirectory() const
{
    return (m_Type == FileType::kDir);
}

bool File::isFile() const
{
    return (m_Type == FileType::kFile);
}

Vector<File> getAllFilesAndDirs(const String& rootPath)
{
    Int32 result{0};
    Vector<File> retval;
    DIR* const dp = opendir(rootPath.c_str());
    if (dp != nullptr) {
        struct dirent* dent{nullptr};
        do {
            dent = readdir(dp);
            if (dent != nullptr) {
                    const String dentName{dent->d_name};
                    if ((dentName != ".") && (dentName != "..")) { /*PRQA S 3840 ++*/
                    struct stat sub_st
                    {
                    };
                    result = stat(String(rootPath + "/" + dentName).c_str(), &sub_st); /*PRQA S 3840 ++*/
                    if (result == 0) {
                        if (S_ISDIR(static_cast<unsigned int>(sub_st.st_mode))) { // PRQA S 3008 # S_IFMT constant is signed in POSIX headers
                            File dir(rootPath + "/" + dentName, FileType::kDir);
                            /* PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803 */
                            retval.emplace_back(std::move(dir));
                            /* PRQA S 1521 EOF #RB_DEVIATION_PJ-W3_rcma_1521 */
                            Vector<File> files = getAllFilesAndDirs(dir.getPath());
                            for (auto& file : files) {
                                retval.emplace_back(std::move(file));
                            }
                        }
                        else if (S_ISREG(static_cast<unsigned int>(sub_st.st_mode))) { // PRQA S 3008 # S_IFREG constant is signed in POSIX headers
                            File file(rootPath + "/" + String(dentName), FileType::kFile); /*PRQA S 3840 ++*/
                            retval.emplace_back(std::move(file));
                        }
                        else {
                            std::cerr << "is not dir or reg file" << std::endl;
                        }
                    }
                }
            }
        } while (dent != nullptr);
        std::ignore = closedir(dp);
    }
    return retval;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void copyAllFiles(const String& fromDir, const String& toDir)
{
    Vector<File> files = getAllFilesAndDirs(fromDir);
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
    std::sort(files.begin(), files.end(), [](File const& a, File const& b) -> Bool { return a.getNestCount() < b.getNestCount(); });
    for (auto& file : files) {
        const String fromPath = file.getPath();
        String toPath = fromPath.substr(fromDir.size() + 1);
        toPath = toDir + "/" + toPath;
        if (file.isDirectory()) {
            const Int32 ret = mkdir(toPath.c_str(), static_cast<mode_t>(511));
            if (ret != 0) {
                std::cerr << "copyAllFiles: mkdir failed: " << toPath.c_str() << std::endl;
            }
        }
        else if (file.isFile()) {
            copyFile(fromPath.c_str(), toPath.c_str());
        }
        else {
        }
    }
}

void deleteAllFiles(const String& dir)
{
    Vector<File> files = getAllFilesAndDirs(dir);

    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
    std::sort(files.begin(), files.end(), [](File const& a, File const& b) -> Bool { return a.getNestCount() > b.getNestCount(); });
    for (auto& file : files) {
        std::error_code ec;
        const std::filesystem::path p(file.getPath().c_str());
        const bool removed = std::filesystem::remove(p, ec);
        if (!removed) {
            std::cerr << "deleteAllFiles: remove file failed: " << file.getPath() << " error: " << ec.message() << std::endl;
        }
    }
    {
        std::error_code ec;
        const std::filesystem::path p(dir.c_str());
        const bool removed = std::filesystem::remove(p, ec);
        if (!removed) {
            std::cerr << "deleteFile: remove dir failed: " << dir << " error: " << ec.message() << std::endl;
        }
    }
}

void deleteFile(const String& fileName)
{
    {
        std::error_code ec;
        const std::filesystem::path p(fileName.c_str());
        const bool removed = std::filesystem::remove(p, ec);
        if (!removed) {
            std::cerr << "deleteFile: remove failed: " << fileName << " error: " << ec.message() << std::endl;
        }
    }
}

void renameFile(const String& oldName, const String& newName)
{
    /* PRQA S 5009 EOF #RB_DEVIATION_PJ-W3_certcppcm_5009 */
    {
        std::error_code ec;
        const std::filesystem::path from(oldName.c_str());
        const std::filesystem::path to(newName.c_str());
        std::filesystem::rename(from, to, ec);
        if (ec) {
            std::cerr << "renameFile: rename failed: old: " << oldName << ", new: " << newName << " error: " << ec.message() << std::endl;
        }
    }
}

UInt64 getDiskSpace(const String& path)
{
    struct statvfs diskInfo
    {
    };
    UInt64 blockSize = 0;
    UInt64 availableSize = 0;
    if (statvfs(path.c_str(), &diskInfo) == -1) {
        return 0;
    }
    blockSize = diskInfo.f_frsize;
    availableSize = static_cast<UInt64>(diskInfo.f_bavail) * blockSize;
    return availableSize;
}

bool createPath(const Char* file)
{
    const String path = file;
    String dir;
    size_t index = 1;
    while (true) {
        index = path.find('/', index) + 1;
        dir = path.substr(0, index);
        if (dir.length() == 0) {
            break;
        }
        if (!dirExists(dir.c_str())) {      //path not exist
            if (!createDir(dir.c_str())) {  //crate path
                std::cerr << dir << ": create failed" << std::endl;
                return false;
            }
        }
    }
    return true;
}
String getCurrentPath()
{
    String path{""};
    Char cwd[PATH_MAX] = {};                   /*PRQA S 2410 ++*/
    if (nullptr != getcwd(cwd, sizeof(cwd))) { /*PRQA S 3840 ++*/
        path = cwd;
    }
    else {
        std::cerr << "cannot get current directory" << std::endl;
        return path;
    }
    const std::string::size_type n = path.size();
    if (n > 0 && path[n - 1] != '/') {
        std::ignore = path.append("/");
    }
    return path;
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
