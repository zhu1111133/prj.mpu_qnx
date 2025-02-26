/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_POSIX
#define MOCK_POSIX

#include <gmock/gmock.h>

#include <dirent.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <unistd.h>
#include <utime.h>

class MockPosix
{
public:
    MOCK_METHOD(int, Open, (const char*, int, mode_t));
    MOCK_METHOD(int, Creat, (const char*, int));
    MOCK_METHOD(int, Close, (int));
    MOCK_METHOD(int, Rename, (const char*, const char*));
    MOCK_METHOD(int, Unlink, (const char*));

    MOCK_METHOD(ssize_t, Read, (int, void*, size_t));
    MOCK_METHOD(ssize_t, Write, (int, const void*, size_t));
    MOCK_METHOD(void, Sync, ());
    MOCK_METHOD(int, Fsync, (int));
    MOCK_METHOD(off_t, Lseek, (int, off_t, int));
    MOCK_METHOD(off64_t, Lseek64, (int, off64_t, int));

    MOCK_METHOD(int, Stat, (const char*, struct stat*));
    MOCK_METHOD(int, Statvfs, (const char*, struct statvfs*));
    MOCK_METHOD(int, Fstat, (int, struct stat*));
    MOCK_METHOD(char*, Realpath, (const char*, char*));

    MOCK_METHOD(DIR*, Opendir, (const char*));
    MOCK_METHOD(int, Closedir, (DIR*));
    MOCK_METHOD(int, Mkdir, (const char*, int));
    MOCK_METHOD(int, Rmdir, (const char*));
    MOCK_METHOD(struct dirent*, Readdir, (DIR*));

    MOCK_METHOD(int, Utime, (const char*, const struct utimbuf*));

#if defined(__GLIBC__)
    MOCK_METHOD(char*, Strerror_r, (int, char*, size_t));
#else
    MOCK_METHOD(int, Strerror_r, (int, char*, size_t));
#endif
};

static MockPosix* mock_posix = nullptr;

#define open mock_posix->Open
#define creat mock_posix->Creat
#define close mock_posix->Close
#define unlink mock_posix->Unlink
#define read mock_posix->Read
#define write mock_posix->Write
#define stat(x, y) mock_posix->Stat((x), (y))
#define statvfs(x, y) mock_posix->Statvfs((x), (y))
#define fstat mock_posix->Fstat
#define opendir mock_posix->Opendir
#define readdir mock_posix->Readdir
#define closedir mock_posix->Closedir
#define rmdir mock_posix->Rmdir
#define mkdir mock_posix->Mkdir
#define realpath mock_posix->Realpath
#define rename mock_posix->Rename
#define sync mock_posix->Sync
#define lseek mock_posix->Lseek
#define lseek64 mock_posix->Lseek64
#define fsync mock_posix->Fsync
#define strerror_r mock_posix->Strerror_r
#define utime(x, y) mock_posix->Utime((x), (y))

#endif  // MOCK_POSIX
