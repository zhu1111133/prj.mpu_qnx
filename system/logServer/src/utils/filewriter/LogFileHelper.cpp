// Copyright(c) 2015-present, Gabi Melman & spdlog contributors.
// Distributed under the MIT License (http://opensource.org/licenses/MIT)
#include <cerrno>
#include <chrono>
// #include <cstdio>
#include <string>
#include <thread>
#include <tuple>
#include <sys/types.h>
#include <dirent.h>
#ifdef UNITTEST
#include "gmock/system_mock.h"
#else
#include <unistd.h>
#endif
#include <sys/stat.h>

#include <fstream>
#include <iostream>

#include "LogFileHelper.h"
#include <string.h>

#define LOGE printf
#define LOGW printf
#define LOGI printf
#define LOGD printf
#define LOGV printf

#ifdef __LOG_SERVER_UT__
    extern int mock_remove_flag;
#endif
/**
*************************************************************************************************************
* @brief       <b> isDir </b>
* @details     static function.
*              test input is a file or a directory.
*
* @param[in]   const filename_t &filename
* @return      1: input is a directory.
*              0: input is a file.
*              Return value must be handled wherever this function is called.
*              http://www.qnx.com/developers/docs/7.1/index.html#com.qnx.doc.neutrino.lib_ref/topic/s/stat_struct.html
*
* @pre  <pre-condition N/A>
* @post <post-condition N/A>
* @bug  <N/A>
*************************************************************************************************************
**/

/*PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803*/
/*PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600*/

int32_t file_helper::isDir(const filename_t& path)
{
    if (path.empty()) {
        return 0;
    }
    struct stat st;
    if (0 != stat(path.c_str(), &st)) {
        return 0;
    }
    if (S_ISDIR(st.st_mode)) {
        return 1;
    }
    else {
        return 0;
    }
}

/*PRQA S 4751 EOF #RB_DEVIATION_PJ-W3_qacpp_4751*/
/*PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009*/
/*PRQA S 3804 EOF #RB_DEVIATION_PJ-W3_qacpp_3804*/
void file_helper::copyFile(const std::string source_file, const std::string target_file)
{
    LOGI("[%s-%d] copy %s->%s", __func__, __LINE__, source_file.c_str(), target_file.c_str());
    if (!file_helper::path_exists(source_file)) {
        LOGW("[%s-%d] copy fail %s->%s", __func__, __LINE__, source_file.c_str(), target_file.c_str());
        return;
    }

    std::string const cmd = "cp -crf " + source_file + " " + target_file;
    /* PRQA S 5031 EOF #RB_DEVIATION_PJ-W3_certcppcm_5031 */
    if (std::system(cmd.c_str()) < 0) {
        //char *mesg = strerror(errno);
        /*PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224*/
        LOGE("[%s-%d]cmd: %s error: %s", __func__, __LINE__, cmd.c_str(), strerror(errno));
    }
}

/// get all folder(include sub folder)
/*PRQA S 3840 EOF #RB_DEVIATION_PJ-W3_qacpp_3840*/
void file_helper::get_all_folder(const std::string& path, std::vector<std::string>& path_vec)
{
    std::string file_path = path;
    if (!file_path.empty() && file_path.back() != '/') {
        file_path += "/";
    }
    DIR* const dp = opendir(path.c_str());
    if (dp == nullptr) {
        return;
    }

    struct dirent* filename = nullptr;
    /*PRQA S 4074 EOF #RB_DEVIATION_PJ-W3_qacpp_4074*/
    /*PRQA S 4079 EOF #RB_DEVIATION_PJ-W3_qacpp_4079*/
    /*PRQA S 4290 EOF #RB_DEVIATION_PJ-W3_qacpp_4290*/
    /*PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741*/
    while ((filename = readdir(dp))) {
        std::string fileSourceFath = file_path;
        fileSourceFath += filename->d_name;
        if (isDir(fileSourceFath.c_str())) {
            /*PRQA S 2845 EOF #RB_DEVIATION_PJ-W3_qacpp_2845*/
            if ((0 != strncmp(filename->d_name, ".", 1)) && (0 != strncmp(filename->d_name, "..", 2))) {
                path_vec.push_back(fileSourceFath);
                /*PRQA S 1521 EOF #RB_DEVIATION_PJ-W3_rcma_1521 */
                get_all_folder(fileSourceFath, path_vec);
            }
        }
    }
    closedir(dp);
}

// not include sub folder
void file_helper::get_cur_folder_file(const std::string& path, std::vector<std::string>& path_vec)
{
    std::string file_path = path;
    if (!file_path.empty() && file_path.back() != '/') {
        file_path += "/";
    }
    DIR* const dp = opendir(path.c_str());
    if (dp == nullptr) {
        return;
    }

    struct dirent* filename = nullptr;
    while ((filename = readdir(dp))) {
        std::string fileSourceFath = file_path;
        fileSourceFath += filename->d_name;
        if (isDir(fileSourceFath.c_str())) {
            // if (strncmp(filename->d_name, ".", 1) && strncmp(filename->d_name, "..", 2))
            // {
            //     get_folder_file(fileSourceFath, path_vec);
            // }
        }
        else {
            path_vec.push_back(fileSourceFath);
        }
    }
    closedir(dp);
}

void file_helper::get_folder_file(const std::string& path, std::vector<std::string>& path_vec)
{
    std::string file_path = path;
    if (!file_path.empty() && file_path.back() != '/') {
        file_path += "/";
    }
    DIR* const dp = opendir(path.c_str());
    if (dp == nullptr) {
        return;
    }

    struct dirent* filename = nullptr;
    while ((filename = readdir(dp))) {
        std::string fileSourceFath = file_path;
        fileSourceFath += filename->d_name;
        if (isDir(fileSourceFath.c_str())) {
            if ((0 != strncmp(filename->d_name, ".", 1)) && (0 != strncmp(filename->d_name, "..", 2))) {
                get_folder_file(fileSourceFath, path_vec);
            }
        }
        else {
            path_vec.push_back(fileSourceFath);
        }
    }
    closedir(dp);
}

// Return true if path exists (file or directory)
bool file_helper::path_exists(const filename_t& filename)
{
#ifdef _WIN32
#ifdef SPDLOG_WCHAR_FILENAMES
    auto attribs = ::GetFileAttributesW(filename.c_str());
#else
    auto attribs = ::GetFileAttributesA(filename.c_str());
#endif
    return attribs != INVALID_FILE_ATTRIBUTES;
#else  // common linux/unix all have the stat system call
    struct stat buffer;
    return (::stat(filename.c_str(), &buffer) == 0);
#endif
}

// return true on success
bool file_helper::mkdir_(const filename_t& path)
{
    if (file_helper::path_exists(path)) {
        return true;
    }
#ifdef _WIN32
#ifdef SPDLOG_WCHAR_FILENAMES
    return ::_wmkdir(path.c_str()) == 0;
#else
    return ::_mkdir(path.c_str()) == 0;
#endif
#else
    /*PRQA S 3082 EOF #RB_DEVIATION_PJ-W3_qacpp_3082*/
    return ::mkdir(path.c_str(), mode_t(0777)) == 0;
#endif
}

bool file_helper::create_dir(const filename_t& path)
{
    if (file_helper::path_exists(path)) {
        return true;
    }

    if (path.empty()) {
        return false;
    }

    size_t search_offset = 0;
    do {
        auto token_pos = path.find_first_of(SPDLOG_FOLDER_SEPS, search_offset);
        // treat the entire path as a folder if no folder separator not found
        if (token_pos == filename_t::npos) {
            token_pos = path.size();
        }

        auto const subdir = path.substr(0, token_pos);

        if (!subdir.empty() && !file_helper::path_exists(subdir) && !mkdir_(subdir)) {
            return false;  // return error if failed creating dir
        }
        search_offset = token_pos + 1;
    } while (search_offset < path.size());

    return true;
}

// Return directory name from given path or empty string
// "abc/file" => "abc"
// "abc/" => "abc"
// "abc" => ""
// "abc///" => "abc//"
filename_t file_helper::dir_name(const filename_t& path)
{
    auto const pos = path.find_last_of(SPDLOG_FOLDER_SEPS);
    return pos != filename_t::npos ? path.substr(0, pos) : filename_t{};
}

// fopen_s on non windows for writing
bool file_helper::fopen_s(FILE** fp, const filename_t& filename, const filename_t& mode)
{
    if(nullptr == fp)
    {
        return false;
    }
#ifdef _WIN32
#ifdef SPDLOG_WCHAR_FILENAMES
    *fp = ::_wfsopen((filename.c_str()), mode.c_str(), _SH_DENYNO);
#else
    *fp = ::_fsopen((filename.c_str()), mode.c_str(), _SH_DENYNO);
#endif
#if defined(SPDLOG_PREVENT_CHILD_FD)
    if (*fp != nullptr) {
        auto file_handle = reinterpret_cast<HANDLE>(_get_osfhandle(::_fileno(*fp)));
        if (!::SetHandleInformation(file_handle, HANDLE_FLAG_INHERIT, 0)) {
            ::fclose(*fp);
            *fp = nullptr;
        }
    }
#endif
#else  // unix
#if defined(SPDLOG_PREVENT_CHILD_FD)
    const int mode_flag = mode == SPDLOG_FILENAME_T("ab") ? O_APPEND : O_TRUNC;
    const int fd = ::open((filename.c_str()), O_CREAT | O_WRONLY | O_CLOEXEC | mode_flag, mode_t(0644));
    if (fd == -1) {
        return true;
    }
    *fp = ::fdopen(fd, mode.c_str());
    if (*fp == nullptr) {
        ::close(fd);
    }
#else
    *fp = ::fopen((filename.c_str()), mode.c_str());
#endif
#endif

    return *fp == nullptr;
}

// wchar support for windows file names (SPDLOG_WCHAR_FILENAMES must be defined)
#if defined(_WIN32) && defined(SPDLOG_WCHAR_FILENAMES)
std::string file_helper::filename_to_str(const filename_t& filename)
{
    filename_t buf;
    wstr_to_utf8buf(filename, buf);
    return SPDLOG_BUF_TO_STRING(buf);
}
#else
std::string file_helper::filename_to_str(const filename_t& filename)
{
    return filename;
}
#endif

void file_helper::sleep_for_millis(uint32_t milliseconds)
{
#if defined(_WIN32)
    ::Sleep(milliseconds);
#else
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
#endif
}

// Do fsync by FILE handlerpointer
// Return true on success
bool file_helper::fsync(FILE* fp)
{
#ifdef _WIN32
    return FlushFileBuffers(reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(fp)))) != 0;
#else
    if (0 == ::fsync(fileno(fp))) {
        return true;
    }
    else {
        return false;
    }
    // return ::fsync(fileno(fp)) == 0;
#endif
}

// Return file size according to open FILE* object
size_t file_helper::filesize(FILE* f)
{
    if (nullptr == f) {
        LOGE("[%s-%d] input FILE *f = nullptr.", __func__, __LINE__);
        return 0;
    }
#if defined(_WIN32) && !defined(__CYGWIN__)
    int fd = ::_fileno(f);
#if defined(_WIN64)  // 64 bits
    __int64 ret = ::_filelengthi64(fd);
    if (ret >= 0) {
        return static_cast<size_t>(ret);
    }

#else  // windows 32 bits
    long ret = ::_filelength(fd);
    if (ret >= 0) {
        return static_cast<size_t>(ret);
    }
#endif

#else  // unix
// OpenBSD and AIX doesn't compile with :: before the fileno(..)
#if defined(__OpenBSD__) || defined(_AIX)
    int32_t fd = fileno(f);
#else
    int32_t const fd = fileno(f);
#endif
// 64 bits(but not in osx, linux/musl or cygwin, where fstat64 is deprecated)
#if ((defined(__linux__) && defined(__GLIBC__)) || defined(__sun) || defined(_AIX)) && (defined(__LP64__) || defined(_LP64))
    struct stat64 st;
    if (::fstat64(fd, &st) == 0) {
        return static_cast<size_t>(st.st_size);
    }
#else  // other unix or linux 32 bits or cygwin
    struct stat st;
    if (fstat(fd, &st) == 0) {
        return static_cast<size_t>(st.st_size);
    }
#endif
#endif
    LOGE("Failed getting file size from fd:%s", strerror(errno));
    return 0;  // will not be reached.
}

size_t file_helper::fileSize(const char* fileName)
{
    if (nullptr == fileName) {
        return 0;
    }
    struct stat statbuf;
    if (0 != stat(fileName, &statbuf)) {
        LOGE("[%s-%d] Get file stat failed. fileName:%s. fail reason: %s.", __func__, __LINE__, fileName, strerror(errno));
        return 0;
    }

    /*PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
    return statbuf.st_size;
}

//
// return file path and its extension:
//
// "mylog.txt" => ("mylog", ".txt")
// "mylog" => ("mylog", "")
// "mylog." => ("mylog.", "")
// "/dir1/dir2/mylog.txt" => ("/dir1/dir2/mylog", ".txt")
//
// the starting dot in filenames is ignored (hidden files):
//
// ".mylog" => (".mylog". "")
// "my_folder/.mylog" => ("my_folder/.mylog", "")
// "my_folder/.mylog.txt" => ("my_folder/.mylog", ".txt")
std::tuple<filename_t, filename_t> file_helper::split_by_extension(const filename_t& fname)
{
    auto const ext_index = fname.rfind('.');

    // no valid extension found - return whole path and empty string as
    // extension
    if (ext_index == filename_t::npos || ext_index == 0 || ext_index == fname.size() - 1) {
        return std::make_tuple(fname, filename_t());
    }

    // treat cases like "/etc/rc.d/somelogfile or "/abc/.hiddenfile"
    auto const folder_index = fname.find_last_of(SPDLOG_FOLDER_SEPS);
    if (folder_index != filename_t::npos && folder_index >= ext_index - 1) {
        return std::make_tuple(fname, filename_t());
    }

    // finally - return a valid base and extension tuple
    return std::make_tuple(fname.substr(0, ext_index), fname.substr(ext_index));
}

std::tuple<filename_t, filename_t> file_helper::split_by_last_path(const filename_t& fname)
{
    auto const ext_index = fname.rfind(SPDLOG_FOLDER_SEPS);

    // no valid extension found - return whole path and empty string as
    // extension
    if (ext_index == filename_t::npos || ext_index == 0 || ext_index == fname.size() - 1) {
        return std::make_tuple(fname, filename_t());
    }

    // finally - return a valid base and extension tuple
    return std::make_tuple(fname.substr(0, ext_index), fname.substr(ext_index + 1));
}

/**
*************************************************************************************************************
* @brief       <b> remove </b>
* @details     static function.
*              Remove a file or a directory.
*
* @param[in]   const filename_t &filename
* @return      0      : success.
*              Nonzero: operation failed.
*              Return value must be handled wherever this function is called. strerror(errno).
*              http://www.qnx.com/developers/docs/7.1/index.html#com.qnx.doc.neutrino.lib_ref/topic/r/rmdir.html
*              http://www.qnx.com/developers/docs/7.1/index.html#com.qnx.doc.neutrino.lib_ref/topic/r/remove.html
*
* @pre  <pre-condition N/A>
* @post <post-condition N/A>
* @bug  <N/A>
*************************************************************************************************************
**/
int32_t file_helper::remove(const filename_t filename)
{
#if defined(_WIN32) && defined(SPDLOG_WCHAR_FILENAMES)
    return ::_wremove(filename.c_str());
#else
    /* 0. input is const. */
    std::string path(filename);

    DIR* const dp = opendir(path.c_str());
    /* 1.1 input is a file or doesn't exist. */
    if (nullptr == dp) {
        LOGD("[%s-%d] remove:%s", __func__, __LINE__, path.c_str());
#ifdef __LOG_SERVER_UT__
        if(mock_remove_flag == 1){
            return 0;
        }
#endif
        return std::remove(path.c_str());
    }
    /* 1.2 input is a directory. */
    if (!path.empty() && path.back() != '/') {
        path += "/";
    }
    chdir(path.c_str());
    struct dirent* dir_ptr = nullptr;
    while ((dir_ptr = readdir(dp))) {
        filename_t subpath(path);
        subpath += dir_ptr->d_name;
        /* 2.1 subpath is a directory. recursive. */
        if (isDir(subpath.c_str())) {
            if ((0 != strncmp(dir_ptr->d_name, ".", 1)) && (0 != strncmp(dir_ptr->d_name, "..", 2))) {
                if (remove(subpath)) {
                    LOGE("[%s-%d] remove:%s failed. reason: %s.", __func__, __LINE__, subpath.c_str(), strerror(errno));
                    // don't return.
                }
            }
        }
        /* 2.2 subpath is a file. remove it. */
        else {
            if (std::remove(subpath.c_str())) {
                LOGE("[%s-%d] std::remove:%s failed. reason: %s.", __func__, __LINE__, subpath.c_str(), strerror(errno));
                // don't return.
            }
            else {
                // std::remove ok.
            }
        }
    }
    closedir(dp);
    chdir("..");
    return ::rmdir(path.c_str());
#endif
}
/* PRQA S 5009 EOF #RB_DEVIATION_PJ-W3_certcppcm_5009 */
int32_t file_helper::rename(const filename_t& filename1, const filename_t& filename2)
{
#if defined(_WIN32) && defined(SPDLOG_WCHAR_FILENAMES)
    return ::_wrename(filename1.c_str(), filename2.c_str());
#else
    return std::rename(filename1.c_str(), filename2.c_str());
#endif
}

int64_t file_helper::GetDirectorySize(const char* dir)
{
    DIR* dp = nullptr;
    struct dirent* entry = nullptr;
    struct stat statbuf;
    int64_t totalSize = 0;
    /*PRQA S 3902 EOF #RB_DEVIATION_PJ-W3_qacpp_3902*/
    if ((dp = opendir(dir)) == nullptr) {
        LOGE("Cannot open dir: %s. errno: %d.\n", dir, errno);
        return -1;
    }

    lstat(dir, &statbuf);
    totalSize += statbuf.st_size;
    while ((entry = readdir(dp)) != nullptr) {
        char subdir[1024] = {'\0'};
        sprintf(subdir, "%s/%s", dir, entry->d_name);
        lstat(subdir, &statbuf);
        if (S_ISDIR(statbuf.st_mode)) {
            /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
            /*PRQA S 2839 EOF #RB_DEVIATION_PJ-W3_qacpp_2839*/
            if (strcmp(".", entry->d_name) == 0 ||
                strcmp("..", entry->d_name) == 0) {
                continue;
            }
            int64_t const subDirSize = GetDirectorySize(subdir);
            totalSize += subDirSize;
        }
        else {
            totalSize += statbuf.st_size;
        }
    }
    closedir(dp);
    return totalSize;
}
