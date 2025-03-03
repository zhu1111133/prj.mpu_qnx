
#include "gtest/gtest.h"
#define protected public
#define private public

#include "libfs.h"
#include "FileOperation.h"
#include "crc32.h"
#include <iostream>
#include <thread>
#include <cstring>
#include <sys/statvfs.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "stub.h"
#include <fstream>

int mock_FileOperation_read = 0;
int mock_FileOperation_MY_S_ISREG = 0;

using namespace LIBFS;

void callback(FileOperResult result)
{
    std::cout << "receive write callback, file open result:" << std::endl;
}

class libfs_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};

int rename_stub(const char *old_filename, const char *new_filename){ return -1; }
int system_stub(const char *__command){ return -1; }
int statvfs_stub(const char *__path, struct statvfs *__buf){return -1;}
int stat_stub(const char* path,struct stat* buf){return 0;};
int open_stub(const char*pathname,int flags,mode_t mode){return -1;};
int write_stub(int handle,void *buf,int len){return 111;}
uint32_t do_crc32_stub(uint32_t crc, const void *buf, size_t size){return 111;}

TEST_F(libfs_UT, init){
    std::cout << "************************ Init library ***********************" << std::endl;
    Init("hdmap");
    std::cout << "Init libraty done" << std::endl;
    Init("hdmap");//do not remove
    Init("*/hdmap");

    std::cout << "************************ createFolder ***********************" << std::endl;
    CreateFolder("hdmap","*/*");
    CreateFolder("hdmap", "folder1");
    CreateFolder("hdmap", "folder1");//do not remove
    CreateFolder("hdmap", "folder2");
    CreateFolder("hdmap", "folder3");
    CreateFolder("hdmap", "folder1/aaa");
    CreateFolder("hdmap", "folder1/bbb");
    CreateFolder("hdmap", "folder1/ccc");
    CreateFolder("hdmap", "folder1/aaa/sub");
    std::cout << "folders created" << std::endl;

    std::string filepath = "hdmap/test.txt";
    FileExist(filepath.c_str());
    system("touch ./hdmap/folder1/file1.txt");
    system("touch ./hdmap/test.txt");
    FileExist(filepath.c_str());

    uint32_t count = 1;
    getTotalCount("hdmap",count);
    getTotalCount("-test",count);
    getTotalCount("hdmap/test.txt",count);
    getTotalCount("hdmap/test.txt",count,false);

    std::cout << "************************ GetAvailableDiskSize ***************" << std::endl;
    uint64_t size = GetAvailableDiskSize();
    std::cout << "available disk size is " << size << std::endl;

    Stub stub_vfs;
    stub_vfs.set(statvfs,statvfs_stub);
    GetAvailableDiskSize();
    stub_vfs.reset(statvfs);

    static const uint32_t kTestSize = 1024;
    uint8_t *buffer = new uint8_t[kTestSize];
    memset(buffer, 0xff, kTestSize);

    std::cout << "************************ Write Sync**************************" << std::endl;
    std::cout << "writing 800Mb data into target_sync.bin using sync method" << std::endl;
    WriteSync( "hdmap", "target_sync.bin",  WriteCtl::WriteEnd,      buffer,               kTestSize);


    std::cout << "************************ Rename *****************************" << std::endl;
    std::cout << "renaming target_sync.bin to a.bin" << std::endl;
    Rename("hdmap", "target_sync.bin", "a.bin");
    Stub stub;
    stub.set(rename,rename_stub);
    Rename("hdmap", "test.txt", "121.txt");

    std::cout << "************************ get file size *****************************" << std::endl;
    mock_MY_S_ISREG = 1;
    uint64_t filesize = GetFileContentSize("hdmap", "a.bin");
    mock_MY_S_ISREG = 0;
    std::cout << "size of a.bin is " << filesize << std::endl;
    GetFileContentSize("hdmap", "***");
    GetFileContentSize("hdmap", "folder1");

    system("touch ./hdmap/file1.txt");
    system("chmod 777 ./hdmap/file1.txt");
    GetFileContentSize("hdmap", "file1.txt");

    system("ln -s ./hdmap/file1.txt ./hdmap/source.txt");
    Stub stub_get_content;
    stub_get_content.set(stat,stat_stub);
    GetFileContentSize("hdmap", "source.txt");
    stub_get_content.reset(stat);
    system("rm -rf ./hdmap/source.txt");

    std::cout << "************************ Read *******************************" << std::endl;
    std::cout << "reading 800Mb data from a.bin" << std::endl;
    uint8_t* buffer_for_read = new uint8_t[filesize];
    Read("hdmap", "a.bin", buffer_for_read, filesize);
    Read("hdmap", "null", buffer_for_read, filesize);

    Stub stub_read;
    stub_read.set(do_crc32,do_crc32_stub);
    Read("hdmap", "a.bin", buffer_for_read, filesize);
    stub_read.reset(do_crc32);

    mock_FileOperation_read = 1;
    Read("hdmap", "a.bin", buffer_for_read, filesize);
    mock_FileOperation_read = 0;

    //do something
    delete[] buffer_for_read;

    std::cout << "************************ Write Async*************************" << std::endl;
    memset(buffer, 0xff, kTestSize);
    WriteAsync("hdmap", "target_async.bin", WriteCtl::WriteEnd,      buffer, kTestSize, callback);
    usleep(500000);

    // write stub
    Stub stub_write;
    stub_write.set(open,open_stub);
    WriteSync( "hdmap", "target_sync_open.bin",  WriteCtl::WriteEnd,  buffer, kTestSize);

    memset(buffer, 0xff, kTestSize);
    WriteAsync("hdmap", "target_async_open.bin", WriteCtl::WriteEnd,  buffer, kTestSize, callback);
    usleep(500000);
    stub_write.reset(open);

    Stub stub_write2;
    stub_write2.set(write,write_stub);
    WriteSync( "hdmap", "target_sync_write.bin",  WriteCtl::WriteEnd,  buffer, kTestSize);
    WriteAsync("hdmap", "target_async_write.bin", WriteCtl::WriteEnd,  buffer, kTestSize, callback);
    usleep(500000);
    stub_write2.reset(write);

    // write ongoing
    WriteSync( "hdmap", "target_sync2.bin",  WriteCtl::WriteOngoing,  buffer, kTestSize);
    WriteAsync("hdmap", "target_async2.bin", WriteCtl::WriteOngoing,  buffer, kTestSize, callback);

    std::cout << "************************ Read Write test ********************" << std::endl;
    uint8_t str[] = "hello world";
    WriteSync( "hdmap", "folder1/aaa/sub/hello.txt",  WriteCtl::WriteEnd,      str,        12           );
    uint8_t str2[12] = {""};
    Read("hdmap", "folder1/aaa/sub/hello.txt", str2, 12);
    std::cout << "read str is " << str2 << std::endl;

    std::cout << "************************ Query  *****************************" << std::endl;
    struct FilesInfo info1[MAX_FILES];
    uint32_t cnt1 = 0;
    Query("hdmap", info1, cnt1);
    std::cout << " Query cnt1 =  "<< cnt1 << std::endl;
    for (int i = 0; i < cnt1; i++)
    {
        std::cout << "Query type: " << (info1[i].type == FileType::TYPE_DIR?"Dir, ":"File, ")  << "name: " << info1[i].Name << ", size: " << info1[i].Size << std::endl;
    }

    cnt1 = 1025;
    Query("hdmap",info1,cnt1);

    std::cout << "************************ Query Folder ************************" << std::endl;
    struct FilesInfo info2[MAX_FILES];
    uint32_t cnt2 = 0;
    QueryFolder("hdmap", "folder1/aaa", info2, cnt2);
    std::cout << " QueryFolder cnt2 =  "<< cnt2 << std::endl;
    for (int i = 0; i < cnt2; i++)
    {
        std::cout << "QueryFolder type: " << (info2[i].type == FileType::TYPE_DIR?"Dir, ":"File, ")  << "name: " << info2[i].Name << ", size: " << info2[i].Size << std::endl;
    }

    uint32_t cnt_reg = 0;
    struct FilesInfo info_reg[MAX_FILES];
    system("mkfifo ./hdmap/folder1/bbb/fifo_test");
    QueryFolder("hdmap", "folder1/bbb", info_reg, cnt_reg);
    system("rm -rf ./hdmap/folder1/bbb/fifo_test");

    struct FilesInfo info3[MAX_FILES];
    uint32_t cnt3 = 1;
    const char* faultFolder = "faultFolder/";
    strncpy(info3[0].Name, faultFolder, sizeof(faultFolder));
    QueryFolder("hdmap", "folder1/xxx", info3, cnt3);

    Open("hello", "hello", FileOpenMode::kAtTheEnd);
    Close("hello", "hello");

    //keep running to receive callback
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    delete[] buffer;

    std::cout << "************************ Delete *****************************" << std::endl;
    std::cout << "deleting folder folder2" << std::endl;
    Delete("hdmap", "folder2");
    Delete(nullptr,nullptr);
    Delete("hdmap",nullptr);
    Stub stub2;
    stub2.set(system,system_stub);
    Delete("hdmap","223");
}

TEST_F(libfs_UT, getTotalFileAndDirCount)
{
    uint32_t contentCount{0};
    FileOperation::getInstance().getTotalFileAndDirCount("/hello", contentCount, true);

    mock_MY_S_ISREG = 1;
    mock_FileOperation_MY_S_ISREG = 1;
    contentCount = 0;
    FileOperation::getInstance().getTotalFileAndDirCount("/tmp", contentCount, false);
    mock_MY_S_ISREG = 0;
    mock_FileOperation_MY_S_ISREG = 0;

    struct FilesInfo finfop[MAX_FILES];
    FileOperation::getInstance().queryFolder("/tmp", finfop, contentCount, false);

    printf(":%s:%d\n", __func__, __LINE__);
    mock_FileOperation_MY_S_ISREG = 1;
    contentCount = 0;
    FileOperation::getInstance().queryFolder("/tmp", finfop, contentCount, false);
    mock_FileOperation_MY_S_ISREG = 0;
    printf(":%s:%d\n", __func__, __LINE__);
}

#if 0
TEST_F(libfs_UT, Read2Test)
{
    system("mkdir -p test/folderlibtest");
    Read2("test", "folderlibtest",1,nullptr,1);
    Read2("hdmap", "mytest.txt",1,nullptr,1);
    std::ofstream ofs("libfstest.txt");
    if (ofs)
    {
        ofs << "this is a test file" << std::endl;
        ofs.flush();
        ofs.close();
        uint8_t buff[4];
        Read2(".", "libfstest.txt",0,buff,1);
        checkCrcValid(".", "libfstest.txt");
    }
    std::ofstream ofs2("libfstest.txt");
    if (ofs2)
    {
        ofs2 << "lib" << std::endl;
        ofs2.flush();
        ofs2.close();
        Read2(".", "libfstest.txt",0,nullptr,1);
    }
}
#endif
