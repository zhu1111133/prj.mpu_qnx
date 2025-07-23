/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COMMON_FS_HELPER_H
#define COMMON_FS_HELPER_H

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <errno.h>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

/// @brief Helper for handling filesystem operations in the tests
class FileSystemHelper
{
public:
    static std::string GetTestDataDirectoryPath()
    {
        // get cwd
        char buf[PATH_MAX + 1];
        const char *cwdPtr = ::getcwd(buf, sizeof(buf));
        if (cwdPtr == nullptr)
        {
            return "";
        }
        std::string dataDir = cwdPtr;
        if (dataDir.empty())
        {
            return dataDir;
        }

        // resolve data directory from relative path
        // we want "../data/output"
        // gets installed there even though source directory is "../../data/output"
        if (dataDir.back() == '/')
        {
            dataDir.pop_back();
        }
        auto lastSlashPos = dataDir.find_last_of('/');
        dataDir = dataDir.substr(0, lastSlashPos) + "/data/output";
        return dataDir;
    }

    static void CreateFile(const std::string& filename)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::trunc);
        file.close();
    }

    static void DeleteFile(const std::string& filename) { remove(filename.c_str()); }

    static void WriteToFile(const std::string& filename, const std::string& content)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::trunc);
        file << content;
        file.close();
    }

    static std::string ReadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        std::noskipws(file); // no skipping of whitespace !!
        std::string contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }
    static std::string ReadWithWsFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        std::noskipws(file); // no skipping of whitespace !!
        std::string contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }

    static void CreateFolder(const std::string& folder) { mkdir(folder.c_str(), S_IRWXU | S_IRWXG | S_IRWXO); }

    static void DeleteFolder(const std::string& folder) { DeleteFolderImpl(folder); }

    static std::vector<std::string> ListFilesInFolder(const std::string& folder)
    {
        std::vector<std::string> ret;
        DIR *dir = opendir(folder.c_str());
        if (dir != nullptr)
        {
            struct dirent *ent;
            while ((ent = readdir(dir)) != nullptr)
            {
                ret.push_back(ent->d_name);
            }
            closedir(dir);
        }
        return ret;
    }

    static bool PathExists(const std::string& path)
    {
        bool pathExists = false;
        struct stat fileStat;
        auto ret = stat(path.c_str(), &fileStat);
        if (ret == 0)
        {
            pathExists = true;
        }
        return pathExists;
    }

    static intmax_t FileSize(const std::string& path)
    {
        intmax_t fileSz = -1;
        struct stat fileStat;
        auto ret = stat(path.c_str(), &fileStat);
        if (ret == 0)
        {
            fileSz = static_cast<intmax_t>(fileStat.st_size);
        }
        return fileSz;
    }

    // Move a file or folder from source to destination
    static bool Move(const std::string& source, const std::string& destination)
    {
        std::ostringstream cmdline;
        cmdline << "mv -f " << source << " " << destination;
        int ret = system(cmdline.str().c_str());

        if (WIFEXITED(ret))
        {
            return (0 == WEXITSTATUS(ret));
        }
        return false;
    }

    // Copy a file or folder from source to destination
    static bool Copy(const std::string& source, const std::string& destination)
    {
        std::ostringstream cmdline;
        // the -r flag also works for files, the same command can be used for file as well as folder
        cmdline << "cp -rf " << source << " " << destination;
        int ret = system(cmdline.str().c_str());

        if (WIFEXITED(ret))
        {
            return (0 == WEXITSTATUS(ret));
        }
        return false;
    }

private:
    static void DeleteFolderImpl(const std::string& folder)
    {
        DIR* dirp = opendir(folder.c_str());
        if (dirp != NULL)
        {
            dirent* dirEnt_p = NULL;
            do
            {
                dirEnt_p = readdir(dirp);
                // list the childs in directory
                if ((dirEnt_p != NULL) && (strcmp(dirEnt_p->d_name, ".") != 0) && (strcmp(dirEnt_p->d_name, "..") != 0))
                {
                    // check if it is a file or directory
                    auto childPath = folder + "/" + dirEnt_p->d_name;
                    struct stat childStat;
                    auto statRet = stat(childPath.c_str(), &childStat);
                    if (statRet == 0)
                    {
                        if (S_ISDIR(childStat.st_mode))
                        {
                            // sub directory - make a recursive call
                            DeleteFolderImpl(childPath);
                        }
                        else
                        {
                            DeleteFile(childPath);
                        }
                    }
                }
            } while (dirEnt_p != NULL);
            // close the directory
            closedir(dirp);
        }
        // delete the now empty dir
        rmdir(folder.c_str());
    }
};

#endif // COMMON_FS_HELPER_H
