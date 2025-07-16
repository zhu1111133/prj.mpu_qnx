/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef COMMON_FILE_HELPER_H
#define COMMON_FILE_HELPER_H

#include <dirent.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <utime.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

/// @brief Helper for handling files and folders in the tests
class Filesystem
{
public:
    static void
    CreateFile(const std::string& filename)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::trunc);
        file.close();
    }

    static void
    DeleteFile(const std::string& filename)
    {
        remove(filename.c_str());
    }

    static void
    WriteToFile(const std::string& filename, const std::string& content)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::trunc);
        file << content;
        file.close();
    }

    static void
    AppendToFile(const std::string& filename, const std::string& content)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::app);
        file << content;
        file.close();
    }

    static std::string
    ReadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        std::noskipws(file);  // no skipping of whitespace !!
        std::string contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }

    static std::string
    ReadWithWsFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        std::noskipws(file);  // no skipping of whitespace !!
        std::string contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }

    static void
    CorruptFile(const std::string& filename)
    {
        auto contents = ReadFromFile(filename);
        std::random_shuffle(contents.begin(), contents.end());
        WriteToFile(filename, contents);
    }

    static bool
    CreateFolder(const std::string& folder)
    {
        // If mkdir returns -1 it failed
        return -1 != mkdir(folder.c_str(), static_cast<mode_t>(S_IRWXU));
    }

    static bool
    CreateFolderRecursive(const std::string& folder)
    {
        bool result = true;
        std::size_t matchPos = 0;
        do {
            ++matchPos;
            matchPos = folder.find("/", matchPos);

            auto tmpDir = folder.substr(0, matchPos);

            struct stat sb;
            if (stat(tmpDir.c_str(), &sb) == -1)
            {
                // folder does not exist
                result = CreateFolder(tmpDir);
                if (result == false)
                {
                    // creating the directory failed
                    break;
                }
            }
        }
        while (matchPos != std::string::npos);

        return result;
    }

    static void
    DeleteFolder(const std::string& folder)
    {
        DeleteFolderImpl(folder);
    }

    static bool
    PathExists(const std::string& path)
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

    static intmax_t
    FileSize(const std::string& path)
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

    static intmax_t
    DirSize(const std::string& path)
    {
        intmax_t dirSz = -1;
        struct stat fileStat;
        auto ret = stat(path.c_str(), &fileStat);
        if (ret == 0)
        {
            dirSz = static_cast<intmax_t>(fileStat.st_blocks * SIZE_OF_BLOCK);
        }
        return dirSz;
    }

    // Move a file or folder from source to destination
    static bool
    Move(const std::string& source, const std::string& destination)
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
    static bool
    Copy(const std::string& source, const std::string& destination)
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

    // Force atime to be updated if marked for update
    // Necessary because:
    // - filesystems might be mounted as relatime
    // - this means that if a file is read, atime might be marked for update but not immediately updated
    // - this could cause a call to stat to not display the latest access time
    // - in this case, atime is updated under the following conditions:
    //   - mtime >= atime
    //   - ctime >= atime
    //   - atime + 1day < now()
    // - this function provides a workaround to this behaviour
    static bool
    ForceAtimeUpdate(const std::string& path)
    {
        // get current mtime
        struct stat st;
        if (stat(path.c_str(), &st) != 0)
        {
            return false;
        }
        auto mtime = st.st_mtime;

        // set mtime to now
        struct utimbuf tim;
        tim.actime = st.st_atime;
        tim.modtime = std::time(nullptr);
        if (utime(path.c_str(), &tim) != 0)
        {
            return false;
        }

        // force atime to update by calling stat (and because mtime was set to now)
        if (stat(path.c_str(), &st) != 0)
        {
            return false;
        }
        auto atime = st.st_atime;

        // set mtime back to old value
        tim.actime = atime;
        tim.modtime = mtime;
        return utime(path.c_str(), &tim) == 0;
    }

private:
    /**
     * @brief number of bytes in a block
     */
    static constexpr const uint32_t SIZE_OF_BLOCK = 512U;

    static void
    DeleteFolderImpl(const std::string& folder)
    {
        DIR* dirp = opendir(folder.c_str());
        if (dirp != NULL)
        {
            dirent* dirEnt_p = NULL;
            do {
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
            }
            while (dirEnt_p != NULL);
            // close the directory
            closedir(dirp);
        }
        // delete the now empty dir
        rmdir(folder.c_str());
    }
};

class BinaryHelper
{
public:
    static void
    WriteToFile(const std::string& filename, const std::vector<char>& content)
    {
        std::fstream file(filename, std::fstream::out | std::fstream::trunc | std::fstream::binary);
        file.write(content.data(), content.size());
        file.close();
    }

    static std::vector<char>
    ReadFromFile(const std::string& filename)
    {
        std::ifstream file(filename, std::fstream::in | std::fstream::binary);
        std::noskipws(file);  // no skipping of whitespace !!
        std::vector<char> contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }

    static void
    CorruptFile(const std::string& filename)
    {
        auto contents = ReadFromFile(filename);
        std::random_shuffle(contents.begin(), contents.end());
        WriteToFile(filename, contents);
    }

    static void
    PrintContent(const std::vector<char>& content, const unsigned int align = 16)
    {
        unsigned int aligner = align - 1;
        for (auto it : content)
        {
            std::cout << "0x" << std::hex << static_cast<unsigned int>(static_cast<unsigned char>(it)) << " ";
            if (aligner == 0)
            {
                std::cout << std::endl;
                aligner = align;
            }
            --aligner;
        }
        std::cout << std::endl;
    }
};

#endif  // COMMON_FILE_HELPER_H
