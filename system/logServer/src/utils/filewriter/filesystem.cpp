/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/utils/filewriter/filesystem.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#include "filesystem.hpp"
#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>

namespace bosch
{

namespace bsw
{

bool FileSystem::exists(const String& path)
{
    struct stat buffer
    {
    };

    return stat(path.c_str(), &buffer) == 0;
}

bool FileSystem::is_file(const String& path)
{
    struct stat buffer
    {
    };

    if (stat(path.c_str(), &buffer) != 0) {
        return false;
    }
    return S_ISREG(buffer.st_mode);
}

bool FileSystem::is_directory(const String& path)
{
    struct stat buffer
    {
    };
    if (stat(path.c_str(), &buffer) != 0) {
        return false;
    }
    return S_ISDIR(buffer.st_mode);
}

bool FileSystem::create_directory(const String& path)
{
    return mkdir(path.c_str(), 0755) == 0;
}

bool FileSystem::remove_file(const String& path)
{
    return remove(path.c_str()) == 0;
}

bosch::bsw::Vector<String> FileSystem::list_directory(const String& path)
{
    Vector<String> contents{};
    DIR* const dir = opendir(path.c_str());
    if (nullptr == dir) {
        std::cerr << "Failed to open directory: " << path << "\n";
        return contents;
    }
    struct dirent* entry = readdir(dir);
    while (entry != nullptr) {
        String const name(&entry->d_name[0]);
        if (name != "." && name != "..") {
            contents.push_back(name);
        }
        entry = readdir(dir);
    }
    closedir(dir);
    return contents;
}

bool FileSystem::read_file(const String& path, String& content)
{
    std::ifstream file(path.c_str());
    if (!file) {
        std::cerr << "Failed to open file: " << path << "\n";
        return false;
    }
    content.assign((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    return true;
}

bool FileSystem::write_file(const String& path, const String& content)
{
    std::ofstream file(path.c_str());
    if (!file) {
        std::cerr << "Failed to open file: " << path.c_str() << "\n";
        return false;
    }
    file << content;
    return true;
}

bool FileSystem::current_path(String& path)
{
    char buffer[PATH_MAX] = {0};
    buffer[PATH_MAX-1] = '\0';/*qac for  qacpp-6.2.0:3137*/
    if (getcwd(&buffer[0], sizeof(buffer)) == nullptr) {
        std::cerr << "Failed to get current directory\n";
        return false;
    }
    path = String(&buffer[0]);
    return true;
}
}  // namespace bsw
}  // namespace bosch
