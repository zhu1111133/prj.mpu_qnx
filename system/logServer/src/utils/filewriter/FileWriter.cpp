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
#include <cstdlib>
#include <fcntl.h>
#ifdef UNITTEST
#include "gmock/system_mock.h"
#else
#include <unistd.h>
#endif
#include <sys/stat.h>

#include <fstream>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <iomanip>

#include "FileWriter.h"
#include "LogFileHelper.h"
#include "zip.h"

/*PRQA S 2300 EOF #RB_DEVIATION_PJ-W3_qacpp_2300*/
/*PRQA S 3804 EOF #RB_DEVIATION_PJ-W3_qacpp_3804*/
/*PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803*/
static const std::string k_compress_suffix = ".zip";

FileWriter::FileWriter(const std::string& file_abs_name,
                       std::size_t file_size,
                       std::size_t file_num,
                       bool is_compress)
    : mFd(0)
    , filename_("")
    , mCurrentSize(0)
    , mMaxFileSize(file_size)
    , mMaxFileNum(file_num)
    , mBaseName("")
    , mFileIndex(0)
    , mDir("")
    , mFilePrefix("")
    , mFileVec()
    , mIsCompress(is_compress)
    , mFileSuffix("")
{
    std::tie(mBaseName, mFileSuffix) = file_helper::split_by_extension(file_abs_name);
    printf("mBaseName is %s, mFileSuffix is %s\n", mBaseName.c_str(), mFileSuffix.c_str());
    std::string file_name;
    std::tie(mDir, file_name) = file_helper::split_by_last_path(file_abs_name);
    printf("mDir is %s, file_name is %s\n", mDir.c_str(), file_name.c_str());
}

void FileWriter::init()
{
    updateFileVec();
    openFile(calc_filename(mFileIndex));
}

FileWriter::~FileWriter()
{
    closeFile();
}

/*PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600*/
/*PRQA S 3003 EOF #RB_DEVIATION_PJ-W3_qacpp_3003*/
void FileWriter::openFile(const std::string& fname, bool truncate)
{
    printf("enter openfile\n");
    closeFile();
    filename_ = fname;
    auto flag = O_RDWR | O_CREAT;
    if (truncate) {
        flag |= O_TRUNC;
    }
    for (int32_t tries = 0; tries < open_tries_; ++tries) {
        file_helper::create_dir(file_helper::dir_name(filename_));
        printf("open file name is %s\n", fname.c_str());
        mFd = open(fname.c_str(), flag, 0777);
        if (mFd > 0) {
            printf("open file[%s] success\n", fname.c_str());
            /*PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
            mCurrentSize = lseek(mFd, 0, SEEK_CUR);
            break;
        }
        else {
            printf("open file[%s] failed\n", fname.c_str());
        }
        file_helper::sleep_for_millis(open_interval_);
    }
}

void FileWriter::reopen(bool truncate)
{
    if (filename_.empty()) {
        printf("Failed re opening file - was not opened before");
    }
    this->openFile(filename_, truncate);
}

void FileWriter::flushFile()
{
    // if (fd_ != nullptr && std::fflush(fd_) != 0)
    // {
    //     printf("Failed flush to file %s, %s" , file_helper::filename_to_str(filename_).c_str(), strerror(errno));
    // }
}

void FileWriter::syncFile()
{
    sync();
}

void FileWriter::closeFile() noexcept
{
    try{
        if (mFd > 0) {
            std::ignore = printf("close file\n");
            std::ignore = close(mFd);
            mFd = 0;
        }
    }
    catch(...){
        /*do nothing for qac qacpp-6.2.0:4632*/
    }
}

void FileWriter::rotate()
{
    flushFile();
    closeFile();

    mFileVec.push_back(filename_);
    updateFileVec();

    /*PRQA S 3360 EOF #RB_DEVIATION_PJ-W3_qacpp_3360*/
    openFile(calc_filename(++mFileIndex), true);
    if (!file_helper::path_exists(filename_)) {
        printf("[%s-%d] file:%s not exists, impossiable, reopen", __func__, __LINE__, filename_.c_str());
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        reopen(true);
    }
}

void FileWriter::writeFile(const void* buf, size_t msg_size)
{
    if (nullptr == buf || msg_size <= 0) {
        return;
    }

    if (mFd == 0) {
        reopen(false);
        file_helper::sleep_for_millis(50);
    }

    auto new_size = mCurrentSize + msg_size;
    printf("new_size is %ld\n", new_size);

    if (new_size > mMaxFileSize) {
        rotate();
        new_size = msg_size;
    }
    //printf("going to fwrite, fd is %p, buffer is %s, length is %zd\n", fd_, (char*)buf, msg_size);
    // if ((nullptr == fd_) || (std::fwrite(buf, 1, msg_size, fd_) != msg_size))
    /*PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
    if (write(mFd, buf, msg_size) != static_cast<ssize_t>(msg_size)) {
        /*PRQA S 3151 EOF #RB_DEVIATION_PJ-W3_qacpp_3151*/
        /*PRQA S 3152 EOF #RB_DEVIATION_PJ-W3_qacpp_3152*/
        /*PRQA S 3154 EOF #RB_DEVIATION_PJ-W3_qacpp_3154*/
        /*PRQA S 4751 EOF #RB_DEVIATION_PJ-W3_qacpp_4751*/
        /*PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224*/
        printf("[%s-%d] fd_: %d, filename_: %s, buf: %p, size: %zd. Failed writing to file, fail reason: %s.\n",
               __func__,
               __LINE__,
               fd_ != nullptr,
               file_helper::filename_to_str(filename_).c_str(),
               buf,
               msg_size,
               strerror(errno));
        flushFile();
    }
    else {
        printf("fwrite success!\n");
    }
    mCurrentSize = new_size;
}

size_t FileWriter::size() const
{
    if (fd_ == nullptr) {
        printf("Cannot use size() on closed file");
    }
    return file_helper::filesize(fd_);
}

void FileWriter::updateFileVec()
{
    /*PRQA S 4107 EOF #RB_DEVIATION_PJ-W3_qacpp_4107*/
    if (mFileIndex == 0) {
        file_helper::get_cur_folder_file(mDir, mFileVec);
        /*PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442*/
        /*PRQA S 3881 EOF #RB_DEVIATION_PJ-W3_qacpp_3881*/
        /*PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009*/
        /*PRQA S 4283 EOF #RB_DEVIATION_PJ-W3_qacpp_4283*/
        /*PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
        mFileVec.erase(std::remove_if(mFileVec.begin(), mFileVec.end(), [&](const std::string item) {
                           return (item.compare(0, mBaseName.size(), mBaseName));
                       }),
                       mFileVec.end());
        std::for_each(mFileVec.begin(), mFileVec.end(), [&](std::string& item) {
            std::string x_adspathname, x_filename;
            std::tie(x_adspathname, x_filename) = file_helper::split_by_last_path(item);
            // x_filename.erase(std::remove_if(x_filename.begin(), x_filename.end(),
            //                                 [](char const &c) -> bool { return !std::isdigit(c); }),
            //                 x_filename.end());
            auto const index1 = x_filename.find_first_of("_");
            auto const index2 = x_filename.find_last_of("_");
            x_filename = x_filename.substr(index1 + 1, index2 - index1 - 1);
            printf("x_filename is %s\n", x_filename.c_str());
            mFileIndex = std::max(std::atoi(x_filename.c_str()), static_cast<int32_t>(mFileIndex));
        });
        std::sort(mFileVec.begin(), mFileVec.end(), [](const std::string& s1, const std::string& s2) {
            size_t const index1 = s1.find('_') + 1;
            size_t const index2 = s1.find('_', index1) + 1;
            size_t const index3 = s2.find('_') + 1;
            size_t const index4 = s2.find('_', index3) + 1;

            uint32_t const num1 = static_cast<uint32_t>(std::stoul(s1.substr(index1, index2 - index1 - 1))); /*PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010*/
            uint32_t const num2 = static_cast<uint32_t>(std::stoul(s2.substr(index3, index4 - index3 - 1)));

            if (num1 > num2 && num1 - num2 > (1U << 30))  //which means number exceed limit of uint32, e.g. compare 0 and 2^32-1, 0 shall be greater than 2^32-1
            {
                return true;
            }
            else if (num2 > num1 && num2 - num1 > (1U << 30)) {
                return false;
            }
            else {
                return num1 < num2;
            }
        });

        ++mFileIndex;
    }

    while (mFileVec.size() >= mMaxFileNum) {
        if (0 != file_helper::remove(mFileVec.front())) {
            /* code */
        }
        mFileVec.erase(mFileVec.begin());
    }

    if (mIsCompress) {
        std::for_each(mFileVec.begin(), mFileVec.end(), [&](std::string& item) {
            std::string basename, ext;
            std::tie(basename, ext) = file_helper::split_by_extension(item);
            if (ext != k_compress_suffix) /*PRQA S 1208 EOF*/
            {
                compress_file(item);
            }
            item = basename + k_compress_suffix;
        });
    }
}

/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
/*PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211*/
const std::string FileWriter::calc_filename(uint32_t index)
{
    std::chrono::system_clock::time_point const now = std::chrono::system_clock::now();
    std::time_t const currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm* const localTime = std::localtime(&currentTime);
    std::ostringstream oss;
    oss << std::put_time(localTime, "%Y%m%d-%H%M%S");
    std::string const formattedDate = oss.str();
    return mBaseName + "_" + std::to_string(index) + "_" + formattedDate + mFileSuffix;
}

void FileWriter::compress_file(const std::string& filename)
{
    std::thread(
        [=]() {
            printf("compress %s", filename.c_str());
            std::string basename, ext;
            std::tie(basename, ext) = file_helper::split_by_extension(filename);
            std::string adspathname, file_name;
            std::tie(adspathname, file_name) = file_helper::split_by_last_path(filename);
            pthread_setname_np(pthread_self(), (file_name + "_compress").c_str());
            /*PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741*/
            zip_t*const zip = zip_open((basename + k_compress_suffix).c_str(), ZIP_DEFAULT_COMPRESSION_LEVEL, 'w');
            if (zip == nullptr) {
                printf("%s zip null", __func__);
                return;
            }

            if (0 != zip_entry_open(zip, filename.c_str())) {
                printf("%s zip entry fail", __func__);
                zip_close(zip);
                return;
            }

            zip_entry_fwrite(zip, file_name.c_str());
            zip_entry_close(zip);
            zip_close(zip);

            if (0 != file_helper::remove(filename)) {
                /* code */
            }
        })
        .detach();
}
