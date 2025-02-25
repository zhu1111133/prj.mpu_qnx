#include "libfs.h"
#include <iostream>
#include <thread>
#include <cstring>

using namespace LIBFS;

static void callback(FileOperResult result)
{
    static_cast<void>(result);
    std::cout << "receive write callback, do something..." << std::endl;
}

int main()
{
    std::cout << "************************ Init library ***********************" << std::endl;
    Init("hdmap");
    std::cout << "Init libraty done" << std::endl;

    std::cout << "************************ createFolder ***********************" << std::endl;
    CreateFolder("hdmap", "folder1");
    CreateFolder("hdmap", "folder2");
    CreateFolder("hdmap", "folder3");
    CreateFolder("hdmap", "folder1/aaa");
    CreateFolder("hdmap", "folder1/bbb");
    CreateFolder("hdmap", "folder1/ccc");
    CreateFolder("hdmap", "folder1/aaa/sub");
    std::cout << "folders created" << std::endl;

    //std::vector<FilesInfo> info;
    struct FilesInfo info1[MAX_FILES];
    uint32_t cnt1 = 0;
    std::cout << "************************ Query  *****************************" << std::endl;
    Query("hdmap", info1, cnt1);
    std::cout << " Query cnt1 =  "<< cnt1 << std::endl;
    for (uint32_t i = 0; i < cnt1; i++)
    {
        std::cout << "Query type: " << (info1[i].type == FileType::TYPE_DIR?"Dir, ":"File, ")  << "name: " << info1[i].Name << ", size: " << info1[i].Size << std::endl;
    }

    std::cout << "************************ GetAvailableDiskSize ***************" << std::endl;
    uint64_t size = GetAvailableDiskSize();
    std::cout << "available disk size is " << size << std::endl;

 #if 0
    uint8_t* buffer = new uint8_t[800*1024*1024];
    memset(buffer, 0xff, 800*1024*1024);

    std::cout << "************************ Write Sync**************************" << std::endl;
    std::cout << "writing 800Mb data into target_sync.bin using sync method" << std::endl;
    WriteSync( "hdmap", "target_sync.bin",  WriteCtl::WriteEnd,      buffer,               800*1024*1024);
#endif

    std::cout << "************************ WriteSync via split when buffer >2M**************************" << std::endl;
    uint8_t* buffer = new uint8_t[1000*1024*1024];
    memset(buffer, 0xff, 1000*1024*1024);
    WriteSync( "hdmap", "test_target_split2m.bin",  WriteCtl::WriteEnd,          buffer,   1000*1024*1024);


    std::cout << "************************ Rename *****************************" << std::endl;
    std::cout << "renaming target_sync.bin to a.bin" << std::endl;
    Rename("hdmap", "target_sync.bin", "a.bin");

    std::cout << "************************ get file size *****************************" << std::endl;
    uint64_t filesize = GetFileContentSize("hdmap", "a.bin");
    std::cout << "size of a.bin is " << filesize << std::endl;

    uint8_t* buffer_for_read = new uint8_t[filesize];
    std::cout << "************************ Read *******************************" << std::endl;
    std::cout << "reading 800Mb data from a.bin" << std::endl;
    Read("hdmap", "a.bin", buffer_for_read, (uint32_t)filesize);
    //do something
    delete[] buffer_for_read;

    std::cout << "************************ Read2 *******************************" << std::endl;
    if (checkCrcValid("hdmap", "a.bin") == FileOperResult::FILE_OPERATION_SUCCESS)
    {
        std::cout << "checkCrcValid OK" << std::endl;
        uint8_t* buffer_offset_read = new uint8_t[1024*1024];
        auto ret = Read2("hdmap", "a.bin",100,buffer_offset_read,1024*1024);
        if(ret == FileOperResult::FILE_OPERATION_SUCCESS)
        {
            std::cout << "Read2 OK" << std::endl;
        }
        delete[] buffer_offset_read;
    }
    else
    {
        std::cout << "checkCrcValid FAIL" << std::endl;
    }


    std::cout << "************************ Write Async*************************" << std::endl;
    memset(buffer, 0xff, 800*1024*1024);
    // WriteAsync("hdmap", "target_async.txt", WriteCtl::WriteOngoing,  buffer,               800*1024*1024, callback);
    // WriteAsync("hdmap", "target_async.txt", WriteCtl::WriteOngoing,  buffer+200*1024*1024, 200*1024*1024, callback);
    // WriteAsync("hdmap", "target_async.txt", WriteCtl::WriteOngoing,  buffer+400*1024*1024, 200*1024*1024, callback);
    // WriteAsync("hdmap", "target_async.txt", WriteCtl::WriteEnd,      buffer+600*1024*1024, 200*1024*1024, callback);
    WriteAsync("hdmap", "target_async.bin", WriteCtl::WriteEnd,      buffer, 800*1024*1024, callback); /*PRQA S 3058 EOF*/


    std::cout << "************************ Read Write test ********************" << std::endl;
    uint8_t str[] = "hello world";
    WriteSync( "hdmap", "folder1/aaa/sub/hello.txt",  WriteCtl::WriteEnd,      str,        12           );
    uint8_t str2[12] = {""};
    Read("hdmap", "folder1/aaa/sub/hello.txt", str2, 12);
    // if(nullptr != str2)
    // {
    //     std::cout << "read str is " << str2 << std::endl;
    // }
    std::cout << "************************ FileExist *****************************" << std::endl;
    if(FileOperResult::FILE_OPERATION_SUCCESS == FileExist("hdmap/folder1/aaa/sub/hello.txt")) {
        std::cout << "file exist!" << std::endl;
    }else{
        std::cout << "file no exist!" << std::endl;
    }

    std::cout << "************************ getTotalCount *****************************" << std::endl;
    uint32_t totalCnt = 0;
    getTotalCount("hdmap/folder1/aaa",totalCnt);
    std::cout << "hdmap/folder1/aaa :"<< totalCnt << std::endl;

    uint32_t totalCnt2 = 0;
    getTotalCount("hdmap/folder1/aaa",totalCnt2,false);
    std::cout << "hdmap/folder1/aaa :"<< totalCnt2 << std::endl;



#if 0
    std::cout << "************************ Delete *****************************" << std::endl;
    std::cout << "deleting folder folder1/aaa/sub/hello.txt" << std::endl;
    Delete("hdmap", "folder1/aaa/sub/hello.txt");
#endif
#if 0
    std::cout << "deleting folder folder1/aaa" << std::endl;
    Delete("hdmap", "folder1/aaa");
#endif

    // std::vector<FilesInfo> info2;

    struct FilesInfo info2[MAX_FILES];
    uint32_t cnt2 = 0;
    std::cout << "************************ Query Folder ************************" << std::endl;
    QueryFolder("hdmap", "folder1/aaa", info2, cnt2);
    std::cout << " QueryFolder cnt2 =  "<< cnt2 << std::endl;
    for (uint32_t i = 0; i < cnt2; i++)
    {
        std::cout << "QueryFolder type: " << (info2[i].type == FileType::TYPE_DIR?"Dir, ":"File, ")  << "name: " << info2[i].Name << ", size: " << info2[i].Size << std::endl;
    }

#if 0
    std::cout << "************************ Delete ModuleName*****************************" << std::endl;
    Delete("hdmap", nullptr);   //or  Delete("hdmap", "");
#endif

    //keep running to receive callback
    std::cin.get();   //press Enter to contine
    delete[] buffer;
    return 0;
}
