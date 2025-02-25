// Copyright(c) 2015-present, Gabi Melman & spdlog contributors.
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#ifndef LOG_FILE_HELPER_H
#define LOG_FILE_HELPER_H

#include <tuple>
#include <string>
#include <functional>
#include <sys/types.h>
#include <dirent.h>
#include <vector>

// Helper class for file sinks.
// When failing to open a file, retry several times(5) with a delay interval(10 ms).
// Throw spdlog_ex exception on errors.
/*PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400*/
using filename_t = std::string;

// folder separator
#if !defined(SPDLOG_FOLDER_SEPS)
#ifdef _WIN32
#define SPDLOG_FOLDER_SEPS "\\/"
#else
#define SPDLOG_FOLDER_SEPS "/"
#endif
#endif

class file_helper
{
public:
    static bool path_exists(const filename_t& filename);
    static std::tuple<filename_t, filename_t> split_by_extension(const filename_t& fname);
    static std::tuple<filename_t, filename_t> split_by_last_path(const filename_t& fname);
    static int32_t rename(const filename_t& filename1, const filename_t& filename2);
    static int32_t remove(const filename_t filename);  // not use reference, in bind function
    static bool create_dir(const filename_t& path);
    static filename_t dir_name(const filename_t& path);
    static bool fopen_s(FILE** fp, const filename_t& filename, const filename_t& mode);
    static std::string filename_to_str(const filename_t& filename);
    static void sleep_for_millis(uint32_t milliseconds);
    static bool mkdir_(const filename_t& path);
    static bool fsync(FILE* fp);
    static size_t fileSize(const char* fileName);
    static void get_folder_file(const std::string& path, std::vector<std::string>& path_vec);
    static int32_t isDir(const filename_t& path);
    static void get_all_folder(const std::string& path, std::vector<std::string>& path_vec);
    static void get_cur_folder_file(const std::string& path, std::vector<std::string>& path_vec);
    static void copyFile(const std::string source_file,
                         const std::string target_file);  // not use reference, in bind function
    static int64_t GetDirectorySize(const char* dir);
    static size_t filesize(FILE* f);
};
#endif
