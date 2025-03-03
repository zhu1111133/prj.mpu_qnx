/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_POSIX
#define MOCK_POSIX

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <glob.h>

class MockPosix
{
public:
    MOCK_METHOD(int, Stat, (const char*, struct stat*));
    MOCK_METHOD(int, Fstat, (int, struct stat*));
    MOCK_METHOD(DIR*, Opendir, (const char*));
    MOCK_METHOD(int, Readdir_r, (DIR*, struct dirent*, struct dirent**));
    MOCK_METHOD(int, Closedir, (DIR*));
    MOCK_METHOD(int, Rmdir, (const char*));
    MOCK_METHOD(int, Mkdir, (const char*, int));
    MOCK_METHOD(char*, Realpath, (const char*, char*));
    MOCK_METHOD(int, Rename, (const char*, const char*));
    MOCK_METHOD(void, Sync, ());
    MOCK_METHOD(char*, GetEnv, (const char*));
    MOCK_METHOD(int, SetEnv, (const char*, const char*, int));
    MOCK_METHOD(int, Glob, (const char*, int, int (*)(const char*, int), glob_t*));
    MOCK_METHOD(void, GlobFree, (glob_t * pglob));
};

static MockPosix* mockPosixPtr = nullptr;

#define stat(x, y) mockPosixPtr->Stat((x), (y))
#define fstat mockPosixPtr->Fstat
#define opendir mockPosixPtr->Opendir
#define readdir_r mockPosixPtr->Readdir_r
#define closedir mockPosixPtr->Closedir
#define rmdir mockPosixPtr->Rmdir
#define mkdir mockPosixPtr->Mkdir
#define realpath mockPosixPtr->Realpath
#define rename mockPosixPtr->Rename
#define sync mockPosixPtr->Sync
#define setenv mockPosixPtr->SetEnv
#define getenv mockPosixPtr->GetEnv
#define glob mockPosixPtr->Glob
#define globfree mockPosixPtr->GlobFree

#endif
