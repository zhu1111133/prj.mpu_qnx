// Copyright(c) 2015-present, Gabi Melman & spdlog contributors.
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#ifndef FILEWRITER_H
#define FILEWRITER_H

#include <string>
#include <vector>
/*PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400*/
class FileWriter
{
public:
    explicit FileWriter(const std::string& file_abs_name,
                        std::size_t file_size = 5 * 1024 * 1024,
                        std::size_t file_num = 10,
                        bool is_compress = false);

    FileWriter(const FileWriter&) = delete;
    FileWriter& operator=(const FileWriter&) = delete;
    virtual ~FileWriter();

    void init();
    void openFile(const std::string& fname, bool truncate = false);
    void reopen(bool truncate);
    static void flushFile();
    static void syncFile();
    void closeFile() noexcept;
    void writeFile(const void* buf, size_t msg_size);
    size_t size() const;

private:
    void updateFileVec();
    const std::string calc_filename(uint32_t index);
    void rotate();
    void compress_file(const std::string& filename);

private:
    const int32_t open_tries_{5};
    const uint32_t open_interval_{10};
    std::FILE* fd_{nullptr};
    int32_t mFd;
    std::string filename_;
    std::size_t mCurrentSize;
    std::size_t mMaxFileSize;
    std::size_t mMaxFileNum;
    std::string mBaseName;
    uint32_t mFileIndex;
    std::string mDir;
    std::string mFilePrefix;
    std::vector<std::string> mFileVec;
    bool mIsCompress;
    std::string mFileSuffix;
};
#endif
