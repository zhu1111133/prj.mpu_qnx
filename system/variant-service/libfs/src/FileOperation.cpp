#include "FileOperation.h"
#include <iostream>
#include <cstdio>   /* PRQA S 5188 EOF #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <sys/statvfs.h>
#include <dirent.h>
#include <thread>
#include <sys/stat.h>

#include <cstdlib>
#include <unistd.h>
// #include <sys/time.h>
#include <fcntl.h>

#include "crc32.h"
#include <cstring>

#if defined(__VARIANT_SERVICE_UT__)
#include "mock_file.h"
#endif

using namespace LIBFS; /*PRQA S 2521, 2519 EOF*/


FileOperation::FileOperation()
{
    m_Async_wfd = 0;
    m_Sync_wfd = 0;
    m_crc_asyncWrite = 0;
    m_crc_syncWrite = 0;
}

FileOperation& FileOperation::getInstance()
{
    static FileOperation s_Instance;  /* PRQA S 2328 EOF #RB_DEVIATION_PJ-W3_qacpp_2328 */
    return s_Instance;
}

FileOperResult FileOperation::Open(const char* /*ModuleName*/, const char* /*FileName*/, FileOpenMode /*Mode*/)
{
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult FileOperation::Close(const char* /*ModuleName*/, const char* /*FileName*/)
{
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult FileOperation::getTotalFileAndDirCount(const char* path, uint32_t& contentCount, bool isRecursive)
{
    DIR* const dir = opendir(path);
    if (dir == nullptr) {
        std::cerr <<"fail to opendir:" << path << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    struct dirent* entry = readdir(dir);   // PRQA S 4101 # This is a false alarm
    while (entry != nullptr) { /*PRQA S 3840, 3902, 4074, 4741,2845,4290 EOF*/
        constexpr const char* const dot = ".";
        constexpr const char* const dotdot = "..";
        char* const entryName = entry->d_name;
        if (strncmp(entryName, dot, 1) == 0 || strncmp(entryName, dotdot, 2) == 0) {
            entry = readdir(dir);
            continue;
        }
        
        char subPath[128] = "";    /*PRQA S 3137,2839,1521 EOF*/
        std::ignore = snprintf(&subPath[0],sizeof(subPath),"%s/%s", path, entryName);
        struct stat fileStat;
        // if (stat(subPath, &fileStat) == -1) {
        //     continue;
        // }
        std::ignore = stat(&subPath[0], &fileStat);

        if (S_ISDIR(fileStat.st_mode)) {
            contentCount++;
            if (isRecursive) {
                std::ignore = getTotalFileAndDirCount(&subPath[0], contentCount);
            }
        } else if (S_ISREG(fileStat.st_mode)) {
            contentCount++;
        } /*PRQA S 4070 EOF*/
        else
        {

        }
        entry = readdir(dir);
    }
    std::ignore = closedir(dir);
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult FileOperation::Query(const char* ModuleName, struct FilesInfo* finfo, uint32_t& count)
{
    char path[128] = "";
    std::ignore = snprintf(&path[0],sizeof(path),"%s%s", WORKING_DIRECTORY, ModuleName);
    return queryFolder(&path[0], finfo, count, true);
}

FileOperResult FileOperation::Query(const char* ModuleName, const char* FolderName, struct FilesInfo* finfo, uint32_t& count)
{
    char path[128] = "";
    std::ignore = snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FolderName);
    return queryFolder(&path[0], finfo, count, false);
}

FileOperResult FileOperation::queryFolder(const char* path, struct FilesInfo* finfo, uint32_t& count, bool isRecursive)
{
    DIR* const dir = opendir(path);
    if (dir == nullptr) {
        std::cerr << "fail to open\n";
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    struct dirent* entry = readdir(dir);
    /*PRQA S 4290 EOF #RB_DEVIATION_PJ-W3_qacpp_4290*/
    
    while (entry != nullptr) {
        constexpr const char* const dot = ".";
        constexpr const char* const dotdot = "..";
        char* const entryName = entry->d_name;
        if (strncmp(entryName, dot, 1) == 0 || strncmp(entryName, dotdot, 2) == 0)
        {
            entry = readdir(dir);
            continue;
        }

        char full_path[128] = "";
        std::ignore = snprintf(&full_path[0], sizeof(full_path), "%s/%s", path, entryName);

        struct stat stat_buf;
        // if (stat(full_path, &stat_buf) != 0) {
        //     printf("b\n");
        //     continue;
        // }
        std::ignore = stat(&full_path[0], &stat_buf);

        if (count >= MAX_FILES)
        {
            std::cout << "Maximum number of files reached(MAX_FILES)" << std::endl;
            break;
        }

        char finfoName[128] = "";
        /* PRQA S 5029 EOF #RB_DEVIATION_PJ-W3_certcppcm_5029 */
        /*PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705*/
        std::ignore = std::copy_n(std::begin(full_path) + strlen(WORKING_DIRECTORY), strlen(&full_path[0]) - strlen(WORKING_DIRECTORY), std::begin(finfoName));
        //std::ignore = strncpy(finfoName, full_path + strlen(WORKING_DIRECTORY), strlen(full_path) - strlen(WORKING_DIRECTORY));
        if (S_ISDIR(stat_buf.st_mode)) {
            //std::cout << "dir: " << finfoName << ", size: " << stat_buf.st_size << std::endl;
            std::ignore = std::fill_n(&(finfo[count].Name[0]), sizeof(finfo[count].Name), 0);
            // std::ignore = strncpy(finfo[count].Name, finfoName, strlen(finfoName));
            std::ignore = std::copy_n(std::begin(finfoName), strlen(&finfoName[0]), std::begin(finfo[count].Name));
            finfo[count].Size = static_cast<uint32_t>(stat_buf.st_size);
            finfo[count].type = LIBFS::FileType::TYPE_DIR; //folder
            count++;
            if(isRecursive)
            {
                std::ignore = queryFolder(&full_path[0], finfo, count, true);  /* PRQA S 1521 EOF #RB_DEVIATION_PJ-W3_qacpp_1521 */
            }
        } else if (S_ISREG(stat_buf.st_mode)) {
            std::ignore = std::fill_n(finfo[count].Name, sizeof(finfo[count].Name), 0);
            std::ignore = std::copy_n(std::begin(finfoName), strlen(&finfoName[0]), std::begin(finfo[count].Name));
            finfo[count].Size = static_cast<uint32_t>(stat_buf.st_size);
            finfo[count].type = LIBFS::FileType::TYPE_FILE; //file
            count++;
        }
        else
        {

        }
        entry = readdir(dir);
    }
    std::ignore = closedir(dir);
    return FileOperResult::FILE_OPERATION_SUCCESS;
}
/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
FileOperResult FileOperation::Read(const char* ModuleName,const char* FileName, uint8_t * pBuffer, uint32_t Size)
{
    int fd = 0;   /* PRQA S 2427 EOF #RB_DEVIATION_PJ-W3_qacpp_2427 */
    char path[128] = "";
    std::ignore = snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileName);

    fd = open(&path[0], O_RDONLY);  /* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */

    if(fd < 0)
    {
        std::cout << "open fail" << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    const ssize_t ret = read(fd, pBuffer, Size);
    if(ret < 0)
    {
        std::ignore = close(fd);
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    //calculate crc
    uint32_t tmpcrc = 0;
    tmpcrc = do_crc32(tmpcrc, pBuffer, Size);

    uint32_t filecrc = 0;
    std::ignore = lseek(fd, Size, SEEK_SET);
    static_cast<void>(read(fd, &filecrc, sizeof(uint32_t)));
    //std::cout << "read file " << FileName << " crc is " << filecrc << std::endl;

    std::ignore = close(fd);
    if(filecrc != tmpcrc)
    {
        std::cout << "crc check fail" << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult FileOperation::checkCrc(const char* filePath)
{
    if(filePath == nullptr || filePath[0] == '\0')
    {
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    /* PRQA S 2701 EOF #RB_DEVIATION_PJ-W3_qacpp_2701 */
    FILE* const file = fopen(filePath,"r");
    if(file == nullptr){
        std::cout << "open fail:" << filePath << std::endl;
        return FileOperResult::FILE_NOT_EXIST;
	}

    uint32_t tmpcrc = 0;
    uint32_t filecrc = 0;

    std::ignore = fseek(file, 0, SEEK_END);
    const long fileSize = ftell(file);
    std::ignore = fseek(file, 0, SEEK_SET);
    if(fileSize < 4)
    {
        std::ignore = fclose(file);
        std::cout << "file size error" << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    else
    {
        std::ignore = fseek(file, fileSize - 4, SEEK_SET);
        std::ignore = fread(&filecrc, 1, sizeof(uint32_t), file);
        std::ignore = fseek(file, 0, SEEK_SET);
    }

    const long numChunks = (fileSize - LAST_BYTES) / READ_BUFFER_SIZE;
    const long remainingBytes = (fileSize - LAST_BYTES) % READ_BUFFER_SIZE;
    /*PRQA S 2956 EOF #RB_DEVIATION_PJ-W3_qacpp_2956*/
    for (int32_t i = 0; i < numChunks; i++) {
        std::ignore = fread(&readBuffer[0], 1, READ_BUFFER_SIZE, file);
        tmpcrc = do_crc32(tmpcrc, &readBuffer[0], READ_BUFFER_SIZE);
    }
    /*PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
    if (remainingBytes > 0) {
        std::ignore = std::fill_n(&readBuffer[0], READ_BUFFER_SIZE, 0);
        std::ignore = fread(&readBuffer[0], 1, remainingBytes, file);
        tmpcrc = do_crc32(tmpcrc, &readBuffer[0], remainingBytes);
    }
    std::ignore = fclose(file);

    if(filecrc != tmpcrc)
    {
        std::cout << "crc check fail" << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }
    return FileOperResult::FILE_OPERATION_SUCCESS;
}

FileOperResult FileOperation::ReadOffset(const char* filePath, uint32_t Offset, uint8_t * pBuffer, uint32_t Size, int64_t fileSize)
{
    const int fd = open(filePath, O_RDONLY);
    if(fd < 0)
    {
        std::cout << "open fail:" << filePath << std::endl;
        return FileOperResult::FILE_NOT_EXIST;
    }

    const int64_t pos = lseek(fd, Offset, SEEK_SET);
    if(Offset > fileSize || pos == -1)
    {
        std::cout << "offset = "<< Offset << " ,fileSize = "<< fileSize<< " ,pos = "<< pos << std::endl;
        std::ignore = close(fd);
        std::cout << "offset error" << std::endl;
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    const ssize_t bytesRead = read(fd, pBuffer, Size);
    if(bytesRead < 0)
    {
        std::ignore = close(fd);
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    std::ignore = close(fd);
    return FileOperResult::FILE_OPERATION_SUCCESS;
}
/* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
/* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
void FileOperation::WriteAsync(const char* ModuleName, const char* FileName, WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size, void (*callback)(FileOperResult))
{
    std::thread th(&FileOperation::thread_write, this, ModuleName, FileName, Ctl, pBuffer, Size, callback);
    th.detach();
}


void FileOperation::thread_write(const char* ModuleName, const char* FileName, WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size, void (*callback)(FileOperResult))
{
    char path[128] = "";
    std::ignore = snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileName);
    if(0 == m_Async_wfd)
    {
        m_Async_wfd = open(&path[0], O_CREAT | O_RDWR | O_TRUNC, S_IRWXU | S_IRWXG | S_IRWXO);
        if(m_Async_wfd < 0)
        {
            std::cout << "error create file " << &path[0] << std::endl;
            callback(FileOperResult::FILE_OPERATION_FAIL);
            return;
        }
    }

    const ssize_t ret = write(m_Async_wfd, pBuffer, Size);

    if (Size == ret)
    {
        m_crc_asyncWrite = do_crc32(m_crc_asyncWrite, pBuffer, Size);
        callback(FileOperResult::FILE_OPERATION_SUCCESS);
    }else
    {
        perror("write fail");
        std::ignore = close(m_Async_wfd);
        m_Async_wfd = 0;
        m_crc_asyncWrite = 0; //reset crc calculate
        callback(FileOperResult::FILE_OPERATION_FAIL);
        return;
    }

    if(LIBFS::WriteCtl::WriteEnd == Ctl)
    {
        //append crc into end of file
        std::ignore = write(m_Async_wfd, &m_crc_asyncWrite, sizeof(uint32_t));
        //std::cout << "append crc " << m_crc_asyncWrite << "for file " << FileName << std::endl;
        std::ignore = fsync(m_Async_wfd);

        std::ignore = close(m_Async_wfd);
        m_Async_wfd = 0;
        m_crc_asyncWrite = 0; //reset crc calculate
    }
}

FileOperResult FileOperation::WriteSync(const char* ModuleName, const char* FileName, WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size)
{
    char path[128] = "";
    std::ignore = snprintf(&path[0],sizeof(path),"%s%s/%s", WORKING_DIRECTORY, ModuleName, FileName);
    if(0 == m_Sync_wfd)
    {
        m_Sync_wfd = open(&path[0], O_CREAT | O_RDWR | O_TRUNC, S_IRWXU | S_IRWXG | S_IRWXO);
        if (m_Sync_wfd < 0)
        {
            std::cout << "error create file " << &path[0] << std::endl;
            return FileOperResult::FILE_OPERATION_FAIL;
        }
    }

    ssize_t ret = 0;
    if(Size > WRITE_BUFFER_SIZE)
    {
        const int32_t numChunks =  Size / WRITE_BUFFER_SIZE;
        const int32_t remainingBytes = Size % WRITE_BUFFER_SIZE;

        for (int32_t i = 0; i < numChunks; i++) {
            ret += write(m_Sync_wfd, pBuffer + i*WRITE_BUFFER_SIZE, WRITE_BUFFER_SIZE);
            m_crc_syncWrite = do_crc32(m_crc_syncWrite, pBuffer + i*WRITE_BUFFER_SIZE, WRITE_BUFFER_SIZE);
        }
        if (remainingBytes > 0) {
            ret += write(m_Sync_wfd, pBuffer + numChunks * WRITE_BUFFER_SIZE, remainingBytes);
            m_crc_syncWrite = do_crc32(m_crc_syncWrite, pBuffer + numChunks * WRITE_BUFFER_SIZE, remainingBytes);
        }
    }
    else
    {
        ret = write(m_Sync_wfd, pBuffer, Size);
        m_crc_syncWrite = do_crc32(m_crc_syncWrite, pBuffer, Size);
    }

    if (Size != ret)
    {
        std::cout << "write fail, path is" << &path[0] << "ret is " << ret << std::endl;
        std::ignore = close(m_Sync_wfd);
        m_Sync_wfd = 0;
        m_crc_syncWrite = 0;
        return FileOperResult::FILE_OPERATION_FAIL;
    }

    if(LIBFS::WriteCtl::WriteEnd == Ctl)
    {
        std::ignore = write(m_Sync_wfd, &m_crc_syncWrite, sizeof(uint32_t));
        std::ignore = fsync(m_Sync_wfd);
        std::ignore = close(m_Sync_wfd);
        m_Sync_wfd = 0;
        m_crc_syncWrite = 0;
    }
    return FileOperResult::FILE_OPERATION_SUCCESS;
}
//EOF
