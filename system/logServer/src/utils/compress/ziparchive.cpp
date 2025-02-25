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

/// @file         src/utils/compress/ziparchive.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#include "ziparchive.hpp"
#include "filesystem.hpp"
#include <cstdio>
#include <cstring>
#include <string>
#include <queue>

extern "C" {
#include "zip.h"
}

namespace bosch
{
namespace bsw
{

namespace fs = std::filesystem;

bool ZipArchive::open(const String& file_path, const Char& mode)
{
    m_archive = zip_open(file_path.c_str(), ZIP_DEFAULT_COMPRESSION_LEVEL, mode);
    if (!m_archive) { /*PRQA S 3145 EOF*/
        std::cout << "error create zip file:" << file_path << std::endl;
        return false;
    }
    return true;
}

void ZipArchive::close()
{
    zip_close(m_archive); /*PRQA S 4741 EOF*/
}

bool ZipArchive::add_folder_to_archive(const bosch::bsw::String& folder_path)
{
    if (!FileSystem::exists(folder_path) || !FileSystem::is_directory(folder_path)) {
        return false;
    }

    Vector<String> directories{};
    directories.push_back(folder_path);

    while (!directories.empty()) {
        String const current_dir = directories.back();
        directories.pop_back();

        Vector<String> entries = FileSystem::list_directory(current_dir);

        for (const auto& entry : entries) {
            String const full_path = current_dir + "/" + entry;

            if (FileSystem::is_directory(full_path)) {
                directories.push_back(full_path);
            }
            else if (FileSystem::is_file(full_path)) {
                if (zip_entry_open(m_archive, full_path.substr(1).c_str()) != 0) {
                    perror("entry open fail");
                    return false;
                }
#ifdef __LOG_SERVER_UT__
                zip_entry_close(m_archive);
#endif
                if (zip_entry_fwrite(m_archive, full_path.c_str()) != 0) {
                    perror("Failed to write entry to archive");
                    zip_entry_close(m_archive);
                    return false;
                }
                zip_entry_close(m_archive);
            }            
            else{
                //donothing
            }
        }
    }

    return true;
}

}  // namespace bsw
}  // namespace bosch
