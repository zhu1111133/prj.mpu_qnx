#include "libfs.h"
#include <iostream>
#include <cstdio>  /* PRQA S 5188 EOF #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <sys/statvfs.h>
#include <dirent.h>
#include <sys/stat.h>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include "FileOperation.h"

#if defined(__VARIANT_SERVICE_UT__)
int mock_MY_S_ISREG = 0;
bool MY_S_ISREG(uint32_t mode)
{
    if (mock_MY_S_ISREG == 1)
    {
        mock_MY_S_ISREG = 0;
        return false;
    }
    return true;
}

#undef S_ISREG
#define S_ISREG MY_S_ISREG
#endif

namespace LIBFS{

FileOperResult Init(const char* ModuleName)
{
    char path[128] = ""; /*PRQA S 3137,2839 EOF*/
    static_cast<void>(snprintf(&path[0],sizeof(path),"%s%s", WORKING_DIRECTORY, ModuleName));
    std::cout << "init path: " << &path[0] << std::endl;
    if(0 != mkdir(&path[0], S_IRWXU | S_IRWXG | S_IRWXO))   /* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */
    {
        if(errno == EEXIST){    /* PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224 */
            return FileOperResult::File_Already_Initialized;
        }
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult Open(const char* ModuleName, const char* FileName, FileOpenMode Mode)
{
    return FileOperation::Open(ModuleName, FileName, Mode);
}

FileOperResult Close(const char* ModuleName, const char* FileName)
{
    return FileOperation::Close(ModuleName, FileName);
}

FileOperResult FileExist(const char* filePath)
{
    char path[128] = "";
    static_cast<void>(snprintf(&path[0],sizeof(path),"%s%s", WORKING_DIRECTORY, filePath));
    if (access(&path[0], F_OK) == 0)
    {
        return FileOperResult::FILE_OPERATION_SUCCESS;
    }
    return FileOperResult::FILE_OPERATION_FAIL;
}

FileOperResult CreateFolder(const char* ModuleName, const char* FolderName)
{
    char path[128] = "";
    static_cast<void>(snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FolderName));
    // std::string path = WORKING_DIRECTORY + ModuleName + "/" + FolderName;
    std::cout << "path: " << &path[0] << std::endl;

    if(0 != mkdir(&path[0], S_IRWXU | S_IRWXG | S_IRWXO))
    {
        if(errno == EEXIST){
            return FileOperResult::File_Already_Initialized;
        }
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult getTotalCount(const char* FolderName, uint32_t& count, bool isRecursive)
{
    char path[128] = "";
    static_cast<void>(snprintf(&path[0],sizeof(path),"%s%s", WORKING_DIRECTORY, FolderName));

    struct stat fileStat;
    if (stat(&path[0], &fileStat) == -1) {
        std::cerr <<"fail to stat file:" << &path[0] << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    if (S_ISDIR(fileStat.st_mode)) {
        return FileOperation::getInstance().getTotalFileAndDirCount(&path[0], count, isRecursive);
    }

    std::cout << "fail: it is not directory "  << &path[0] << std::endl;
    return FileOperResult::FILE_OPERATION_FAIL;
}

FileOperResult Query(const char* ModuleName, struct FilesInfo* finfo, uint32_t& count)
{
    return FileOperation::getInstance().Query(ModuleName, finfo, count);
}

FileOperResult QueryFolder(const char* ModuleName, const char* FolderName, struct FilesInfo* finfo, uint32_t& count)
{
    std::ignore = FileOperation::getInstance().Query(ModuleName, FolderName, finfo, count);
    for (uint32_t i = 0; i < count; i++)
    {
        // char * name = const_cast<char*>(strrchr(finfo[i].Name, '/'));
        char * const name = strrchr(&(finfo[i].Name[0]), '/');   /* PRQA S 5029 EOF #RB_DEVIATION_PJ-W3_certcppcm_5029 */
        if (name != nullptr)
        {
            /*PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705*/
            std::ignore = std::copy_n(name + 1, strlen(name)-1,  &finfo[i].Name[0]);
            // std::ignore = strncpy(&(finfo[i].Name[0]), name + 1, strlen(name)-1);  /* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705 */
            finfo[i].Name[strlen(name)-1] = '\0';
        }
    }

    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult Delete(const char* ModuleName, const char* FileName)
{
    if (ModuleName == nullptr)
    {
        std::cout << "no ModuleName to delete" << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    char filePath[128] = "";
    if (FileName == nullptr || FileName[0] == '\0')
    {
        std::cout << "delete ModuleName:"<< ModuleName << std::endl;
        static_cast<void>(snprintf(&filePath[0],sizeof(filePath),"%s%s", WORKING_DIRECTORY, ModuleName));
    }
    else
    {
        static_cast<void>(snprintf(&filePath[0],sizeof(filePath),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileName));
    }
    char cmd[135] = "rm -rf ";
    std::ignore = strcat(&cmd[0], &filePath[0]);
    if(system(&cmd[0]) == -1) /*PRQA S 5031 EOF*/
    {
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    return FileOperResult::FILE_OPERATION_SUCCESS;
}


FileOperResult Read(const char* ModuleName,const char* FileName, uint8_t * pBuffer, uint32_t Size)
{
    return FileOperation::getInstance().Read(ModuleName, FileName, pBuffer, Size);
}

void WriteAsync(const char* ModuleName, const char* FileName, WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size, void (*callback)(FileOperResult))
{
    return FileOperation::getInstance().WriteAsync(ModuleName, FileName, Ctl, pBuffer, Size, callback);
}

FileOperResult WriteSync(const char* ModuleName, const char* FileName, WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size)
{
    return FileOperation::getInstance().WriteSync(ModuleName, FileName, Ctl, pBuffer, Size);
}

FileOperResult Rename(const char* ModuleName, const char* FileNameOld, const char* FileNameNew)
{
    char fileNamePathOld[128] = "";
    char fileNamePathNew[128] = "";
    static_cast<void>(snprintf(&fileNamePathOld[0],sizeof(fileNamePathOld),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileNameOld));
    static_cast<void>(snprintf(&fileNamePathNew[0],sizeof(fileNamePathNew),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileNameNew));
    if(0 != rename(&fileNamePathOld[0], &fileNamePathNew[0]))  /* PRQA S 5009 EOF #RB_DEVIATION_PJ-W3_certcppcm_5009 */
    {
        std::cerr <<"fail to rename file:" << &fileNamePathOld[0] << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

uint64_t GetAvailableDiskSize()
{
    //char path[] = "/usr/data/map";
    struct statvfs stats;
    if (statvfs(WORKING_DIRECTORY, &stats) == -1) {
        std::cerr << "can not gather filesystem info\n";
        return 0;
    }
    const uint64_t leftSize = stats.f_frsize  * stats.f_bavail;
    return leftSize;
}

uint64_t GetFileContentSize(const char* ModuleName, const char* FileName)
{
    char path[128] = "";
    static_cast<void>(snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileName));
    // std::string path = WORKING_DIRECTORY + ModuleName + "/" + FileName;
    struct stat stat_buf;
    if (stat(&path[0], &stat_buf) != 0) {
        return 0;
    }

    if (S_ISDIR(stat_buf.st_mode)) {
        return 4096;
    } else if (S_ISREG(stat_buf.st_mode)) {
        if(stat_buf.st_size > 4)
        {
            return static_cast<uint64_t>(stat_buf.st_size - 4); // PRQA S 3135 # this transaction is safe
        }
        else
        {
            return 0;
        }
    }else
    {
        return 0;
    }
}

FileOperResult Read2(const char* ModuleName,const char* FileName, uint32_t Offset, uint8_t * pBuffer, uint32_t Size)
{
    int64_t fileSize = 0;
    char path[128] = "";
    static_cast<void>(snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileName));
    std::cout <<"file:" << &path[0] << std::endl;

    struct stat stat_buf;
    if (stat(&path[0], &stat_buf) != 0) {
        std::cout <<"fail to stat file:" << &path[0] << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    if(S_ISREG(stat_buf.st_mode))
    {
        fileSize = stat_buf.st_size - 4;
        if(fileSize > 0)
        {
            return FileOperation::getInstance().ReadOffset(&path[0],Offset,pBuffer,Size,fileSize);
        }
        else
        {
            std::cout <<"empty file:" << &path[0] << std::endl;
            return FileOperResult::FILE_OPERATION_FAIL;
        }
    }
    std::cout <<"not a file or others:" << &path[0] << std::endl;
    return FileOperResult::FILE_OPERATION_FAIL;
}

FileOperResult checkCrcValid(const char* ModuleName,const char* FileName)
{
    char path[128] = "";
    static_cast<void>(snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileName));
    return FileOperation::getInstance().checkCrc(&path[0]);
}

}//namespace LIBFS
