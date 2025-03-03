#ifndef LIBFS_H
#define LIBFS_H

#include <stdint.h>

#if defined(__VARIANT_SERVICE_UT__)
extern int mock_MY_S_ISREG;
#endif

namespace LIBFS{

#ifdef __x86_64__
#define WORKING_DIRECTORY  "./"             //for local test
#else
#define WORKING_DIRECTORY  "/hpa/" /*PRQA S 1034 EOF*/             //midtrim
#endif

#define MAX_FILES 1024

enum class FileOperResult : uint8_t
{
    //General
    FILE_OPERATION_SUCCESS,
    FILE_OPERATION_FAIL,    //not suggest!!! corresponding error code is better way

    //Init
    File_Already_Initialized,
    //Open
    FILE_NOT_EXIST,
    FILE_HASH_NOT_EXIST,
    FILE_HASH_NOT_MATCH,

    //Write
    FILE_WRITE_ASYNC_OK,
    FILE_WRITE_ASYNC_KO,

    //crc check
    FILE_OPERATION_CRC_FAIL,
};

enum class FileOpenMode : uint8_t
{
    kAtTheEnd = 0x1,          //End of file
    kAtTheBeginning = 0x2,    //Start of file
    kAppend = 0x4,            //Seek to end before writing:
                              //kAppend OR kAppend | kAtTheBeginning: START of file after operation
                              //kAppend | kAtTheEnd : End of file after operation
    kTruncate = 0x8,          //Start of file + Destroy contents
    kCreat = 0x80             //If not exist, create the file
};

enum class FileType : uint8_t
{
    TYPE_FILE,
    TYPE_DIR
};

struct FilesInfo
{
    char Name[128];   //file name
    uint32_t Size;      //file size
    FileType type;      //file type
};

enum class WriteCtl : uint8_t
{
    WriteOngoing,
    WriteEnd
};

#ifdef  __cplusplus
extern "C" {
#endif

/*
* ModuleName: Module Name
* Initialize lib
*/
FileOperResult Init(const char* ModuleName);

/*
* ModuleName: Module Name
* FileName: A certain file of this module, located in the module folder, supports multi-level directories,
* such as "dir1/dir2/filename3"
*/
FileOperResult Open(const char* ModuleName, const char* FileName, FileOpenMode Mode); //internal use

/*
* ModuleName: Module Name
* FileName: A certain file of this module, located in the module folder, supports multi-level directories,
* such as "dir1/dir2/filename3"
*/
FileOperResult Close(const char* ModuleName, const char* FileName); //internal use

/*
filePath: filePath = hdmap/folder1/test.txt
*/
FileOperResult FileExist(const char* filePath);

/*
* ModuleName: Module Name
* FolderName: A folder within the module folder, such as
*/
FileOperResult CreateFolder(const char* ModuleName, const char* FolderName);

/*
* FolderName: WORKS_ A folder or sub folder under the DIRECTORY, such as FolderName=hdmap/folder1,
* That means WORKS_ HDmap/folder1 under DIRECTORY
* count:Retrieve the number of files or folders traversed
* isRecursive: True: Recursive FolderName directory, false: Non recursive, only looks for the current directory,
* default to true
*/
FileOperResult getTotalCount(const char* FolderName, uint32_t& count, bool isRecursive = true);

/*
* ModuleName: Module Name
* FilesInfo: All files of this module, including subdirectories
*/
FileOperResult Query(const char* ModuleName, struct FilesInfo* finfo, uint32_t& count);

/*
* ModuleName: Module Name
* FilesInfo: All files in the specified folder, including subdirectories
*/
FileOperResult QueryFolder(const char* ModuleName, const char* FolderName, struct FilesInfo* finfo, uint32_t& count);

/*
* ModuleName: Module Name
* FileName: A certain file of this module, located in the module folder, supports multi-level directories,
* such as "dir1/dir2/filename3"
 */
FileOperResult Delete(const char* ModuleName, const char* FileName);

/*
* ModuleName: Module Name
* FileName: A certain file of this module, located in the module folder, supports multi-level directories,
* such as "dir1/dir2/filename3"
* pBuffer: Buffer address to be read
* Size: Read Bytes
*/
FileOperResult Read(const char* ModuleName,const char* FileName, uint8_t * pBuffer, uint32_t Size);

/*
* ModuleName: Module Name
* FileName: A certain file of this module, located in the module folder, supports multi-level directories,
* such as "dir1/dir2/filename3"
* Offset: offset form begin
* pBuffer: Buffer address to be read
* Size: Read Bytes
*/
FileOperResult Read2(const char* ModuleName,const char* FileName, uint32_t Offset, uint8_t * pBuffer, uint32_t Size);

/*
* ModuleName: Module Name
* FileName: A certain file of this module, located in the module folder, supports multi-level directories,
* Return: FILE_OPERATION_SUCCESS indicates valid
*/
FileOperResult checkCrcValid(const char* ModuleName,const char* FileName);

/*
* ModuleName: Module Name
* FileName: A certain file of this module, located in the module folder, supports multi-level directories,
* such as "dir1/dir2/ filename3"
* pBuffer: Buffer address to be written
* Size: Write Bytes
*/
void WriteAsync(const char* ModuleName, const char* FileName, WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size, void (*callback)(FileOperResult));

FileOperResult WriteSync(const char* ModuleName, const char* FileName, WriteCtl Ctl, uint8_t * const pBuffer, uint32_t Size);

 /*
* ModuleName: Module Name
* FileNameOld: A certain file in the module, old file name
* FileNameNew: A certain file of the module, new file name
*/
FileOperResult Rename(const char* ModuleName, const char* FileNameOld, const char* FileNameNew);

/*
* Obtain remaining available disk space
*/
uint64_t GetAvailableDiskSize();

/*
* Obtain a single file size (=actual size -4 bytes of checksum)
*/
uint64_t GetFileContentSize(const char* ModuleName, const char* FileName);

#ifdef  __cplusplus
}
#endif

}//namespace LIBFS
#endif
