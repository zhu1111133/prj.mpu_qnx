#ifndef FILE_OPERATION_H
#define FILE_OPERATION_H

#include "libfs.h"
#include <tuple>
#include <algorithm>

#if defined(__VARIANT_SERVICE_UT__)
extern int mock_FileOperation_read;
extern int mock_FileOperation_MY_S_ISREG;
#endif
/*PRQA S 2300 EOF #RB_DEVIATION_PJ-W3_qacpp_2300*/
/*PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400*/
constexpr int32_t READ_BUFFER_SIZE = 1024*1024*1;
constexpr int32_t WRITE_BUFFER_SIZE = 1024*1024*2;

#define LAST_BYTES 4


class FileOperation{
public:
    ~FileOperation() = default;
    static FileOperation& getInstance();
    static LIBFS::FileOperResult Open(const char* ModuleName, const char* FileName, LIBFS::FileOpenMode Mode);
    static LIBFS::FileOperResult Close(const char* ModuleName, const char* FileName);

    LIBFS::FileOperResult Query(const char* ModuleName, struct LIBFS::FilesInfo* finfo, uint32_t& count);
    LIBFS::FileOperResult Query(const char* ModuleName, const char* FolderName, struct LIBFS::FilesInfo* finfo, uint32_t& count);
    ////////////////////////
    LIBFS::FileOperResult checkCrc(const char* filePath);
    LIBFS::FileOperResult ReadOffset(const char* filePath, uint32_t Offset, uint8_t * pBuffer, uint32_t Size,int64_t fileSize);
    LIBFS::FileOperResult Read(const char* ModuleName,const char* FileName, uint8_t * pBuffer, uint32_t Size);
    void WriteAsync(const char* ModuleName, const char* FileName, LIBFS::WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size, void (*callback)(LIBFS::FileOperResult));
    LIBFS::FileOperResult WriteSync(const char* ModuleName, const char* FileName, LIBFS::WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size);
    void thread_write(const char* ModuleName, const char* FileName, LIBFS::WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size, void (*callback)(LIBFS::FileOperResult));
    LIBFS::FileOperResult getTotalFileAndDirCount(const char* path, uint32_t& contentCount, bool isRecursive = true);

private:
    LIBFS::FileOperResult queryFolder(const char* path, struct LIBFS::FilesInfo* finfo, uint32_t& count, bool isRecursive = true);
    //FileOperResult queryFolder(const char* path, struct FilesInfo* finfo, bool isRecursive = true);
    // FileOperResult queryFolder(const char* path, std::vector<FilesInfo> & Info, bool isRecursive = true);
    FileOperation();
    int m_Async_wfd;  /* PRQA S 2427 EOF #RB_DEVIATION_PJ-W3_qacpp_2427 */
    int m_Sync_wfd;
    uint32_t m_crc_asyncWrite;
    uint32_t m_crc_syncWrite;
    uint8_t readBuffer[READ_BUFFER_SIZE]{0};
};


#endif
