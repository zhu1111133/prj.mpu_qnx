#ifndef MOCKDIR_HPP
#define MOCKDIR_HPP

#include <gmock/gmock.h>
#include <dirent.h>

using namespace ::testing;

struct __dirstream
 {
    int fd;                     /* File descriptor.  */

    // __libc_lock_define (, lock) /* Mutex lock for this structure.  */
    size_t allocation;          /* Space allocated for the block.  */
    size_t size;                /* Total valid data in the block.  */
    size_t offset;              /* Current offset into the block.  */
    
    off_t filepos;              /* Position of next entry to read.  */

    /* Directory block.  */
    char data[1] __attribute__ ((aligned (__alignof__ (void*))));
};

struct _dir
 {
    int fd;                     /* File descriptor.  */

    // __libc_lock_define (, lock) /* Mutex lock for this structure.  */
    size_t allocation;          /* Space allocated for the block.  */
    size_t size;                /* Total valid data in the block.  */
    size_t offset;              /* Current offset into the block.  */
    
    off_t filepos;              /* Position of next entry to read.  */

    /* Directory block.  */
    char data[1] __attribute__ ((aligned (__alignof__ (void*))));
};

class MockDir
{
public:
    static MockDir* mPtr;

    MockDir();
    virtual ~MockDir();

    MOCK_METHOD(DIR*, opendir, (const char *__name), ());
    MOCK_METHOD(struct dirent *, readdir, (void *__handle), ());
    MOCK_METHOD(int, closedir,  (DIR *__dirp), ());
    
};

#endif  // MOCKDL_HPP
