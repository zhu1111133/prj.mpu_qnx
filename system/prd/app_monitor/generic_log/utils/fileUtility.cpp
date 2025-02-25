#include "fileUtility.hpp"

#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <algorithm>
#include <iostream>
#include <cstring>
#include <sys/statvfs.h>
#include "logcontextcapturer.hpp"

namespace generic
{
namespace utl
{
std::size_t fileGetSize(const String& fileName)
{
    std::size_t size = 0;

    std::ifstream ifs(fileName.c_str(), std::ios::in | std::ios::binary);

    if (!ifs.good()) {
        ifs.close();
        return size;
    }

    std::streambuf* pbuf = ifs.rdbuf();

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
    struct stat statbuf;
    std::size_t totalSize = 0;
    DIR* dp = opendir(dir.c_str());
    if (dp == nullptr) {
        return 0;
    }
    //folder itself size
    int32_t r = lstat(dir.c_str(), &statbuf);
    if (r != 0) {
        const auto ignored = closedir(dp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        static_cast<void>(ignored);
        return 0;
    }
    totalSize += static_cast<std::size_t>(statbuf.st_size);
    for (auto entry = readdir(dp); entry != nullptr; entry = readdir(dp)) { /*PRQA S 4295 ++ #RB_DEVIATION_PJ-W3_qacpp_4295*/ /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        const String subdir = dir + "/" + &entry->d_name[0];
        r = lstat(subdir.c_str(), &statbuf);
        if (r != 0) {
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        if (S_ISDIR(statbuf.st_mode)) {
            if (strcmp(".", &entry->d_name[0]) == 0 || /*PRQA S 2839 ++ #RB_DEVIATION_PJ-W3_qacpp_2839*/ /*PRQA S 5017 ++ #RB_DEVIATION_PJ-W3_certcppcm_5017*/
                strcmp("..", &entry->d_name[0]) == 0) { /*PRQA S 2839 ++ #RB_DEVIATION_PJ-W3_qacpp_2839*/ /*PRQA S 5017 ++ #RB_DEVIATION_PJ-W3_certcppcm_5017*/
                continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
            }
            const std::size_t subDirSize = dirGetSize(subdir.c_str()); /*PRQA S 1521 ++ #RB_DEVIATION_PJ-W3_rcma_1521*/
            totalSize += subDirSize;
        }
        else {
            totalSize += static_cast<std::size_t>(statbuf.st_size);
        }
    }
    const auto ignored = closedir(dp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
    static_cast<void>(ignored);
    return totalSize;
}

void fileGetBuffer(const String& fileName, Char* buffer, std::size_t size)
{
    std::ifstream ifs(fileName.c_str(), std::ios::in | std::ios::binary);

    if (!ifs.good()) {
        ifs.close();
        return;
    }

    std::streambuf* pbuf = ifs.rdbuf();

    if (pbuf == nullptr) {
        ifs.close();
        return;
    }

    auto ignored = pbuf->sgetn(buffer, static_cast<std::streamsize>(size));
    static_cast<void>(ignored);

    ifs.close();
}

void copyFile(const Char* fromFileName, const Char* toFileName)
{
    const std::ifstream ifs(fromFileName, std::ios::in | std::ios::binary);
    std::ofstream ofs(toFileName, std::ios::out | std::ios::binary);

    ofs << ifs.rdbuf();
    ofs.close();
    const int32_t r = chmod(fromFileName, static_cast<mode_t>(511));
    static_cast<void>(r);
}

Bool fileExists(const String& fileName)
{
    if (fileName.length() == 0) {
        return false;
    }

    std::ifstream ifs(fileName.c_str());
    return ifs.good();
}

Bool dirExists(const String& dir)
{
    DIR* dp = opendir(dir.c_str());
    if (dp != nullptr) {
        auto ignored = closedir(dp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        static_cast<void>(ignored);
        return true;
    }
    return false;
}

Bool createDir(const String& dir)
{
    return mkdir(dir.c_str(), 0777) == 0; /*PRQA S 3600 ++ #RB_DEVIATION_PJ-W3_qacpp_3600*/
}

String fileGetDir(const String& fileName)
{
    if (fileName.empty() || fileName.at(fileName.size() - 1) == '/') {
        return fileName;
    }
    const size_t pos = fileName.rfind('/');
    if (pos == String::npos) {
        return fileName;
    } else if (pos == 0) {
        return "/";
    } else {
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
    } else {
        return fileName.substr(pos + 1, fileName.size() - pos);
    }
}

File::File(const String& path, FileType type)
    : m_Path(path)
    , m_Type(type)
{
    for (uint32_t i = 0; i < path.size(); i++) { /*PRQA S 4687 ++ #RB_DEVIATION_PJ-W3_qacpp_4687*/
        if (path[i] == '/') {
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
    int32_t result;
    Vector<File> retval;
    DIR* dp = opendir(rootPath.c_str());
    if (dp != nullptr) {
        struct dirent* dent;
        do {
            dent = readdir(dp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
            if (dent != nullptr) {
                if (((strcmp(&dent->d_name[0], ".") != 0UL) && (strcmp(&dent->d_name[0], "..")) != 0UL)) { /*PRQA S 5017 ++ #RB_DEVIATION_PJ-W3_certcppcm_5017*/
                    struct stat sub_st;
                    const String file_path{rootPath + "/" + &dent->d_name[0]};
                    result = stat(file_path.c_str(), &sub_st);
                    if (result == 0) {
                        if (S_ISDIR(sub_st.st_mode)) {
                            File dir(rootPath + "/" + &dent->d_name[0], FileType::kDir);
                            retval.emplace_back(dir);
                            Vector<File> files = getAllFilesAndDirs(dir.getPath());  /*PRQA S 1521 ++ #RB_DEVIATION_PJ-W3_rcma_1521*/
                            for (auto& file : files) {
                                retval.emplace_back(file);
                            }
                        } else if (S_ISREG(sub_st.st_mode)) {
                            File file(rootPath + "/" + String(&dent->d_name[0]), FileType::kFile);
                            retval.emplace_back(file);
                        } else {
                        }
                    }
                }
            }
        } while (dent != nullptr);
        const auto ignored = closedir(dp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        static_cast<void>(ignored);
    }
    return retval;
}

void copyAllFiles(const String& fromDir, const String& toDir)
{
    Vector<File> files = getAllFilesAndDirs(fromDir);
    std::sort(files.begin(), files.end(), [](File const& a, File const& b) -> UInt64 { return a.getNestCount() < b.getNestCount(); }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    for (auto& file : files) {
        const String fromPath = file.getPath();
        String toPath = fromPath.substr(fromDir.size() + 1);
        toPath = toDir + "/" + toPath;
        if (file.isDirectory()) {
            const int32_t r = mkdir(toPath.c_str(), static_cast<mode_t>(511));
            static_cast<void>(r);
        } else if (file.isFile()) {
            copyFile(fromPath.c_str(), toPath.c_str());
        } else {
        }
    }
}

void deleteAllFiles(const String& dir)
{
    Vector<File> files = getAllFilesAndDirs(dir);

    std::sort(files.begin(), files.end(), [](File const& a, File const& b) -> UInt64 { return a.getNestCount() > b.getNestCount(); }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    for (auto& file : files) {
        const auto ignored = remove(file.getPath().c_str());
        static_cast<void>(ignored);
    }
    const int32_t r = remove(dir.c_str());
    static_cast<void>(r);
}

void deleteFile(const String& fileName)
{
    const int32_t r = remove(fileName.c_str());
    static_cast<void>(r);
}

UInt64 getDiskSpace(const String& path)
{
    struct statvfs diskInfo;
    UInt64 blockSize = 0;
    UInt64 availableSize = 0;
    if (statvfs(path.c_str(), &diskInfo) == -1) {
        return 0;
    }
    blockSize = diskInfo.f_frsize;
    availableSize = diskInfo.f_bavail * blockSize;
    return availableSize;  // bytes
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
                return false;
            }
        }
    }
    return true;
}

}  // namespace utl
}  // namespace generic
