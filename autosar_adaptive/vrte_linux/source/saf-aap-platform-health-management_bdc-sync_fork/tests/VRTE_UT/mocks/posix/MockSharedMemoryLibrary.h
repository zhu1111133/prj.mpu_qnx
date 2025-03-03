//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSHAREDMEMORYLIBRARY_H_INCLUDED
#define MOCKSHAREDMEMORYLIBRARY_H_INCLUDED

#include <unistd.h>

#if defined(__QNXNTO__)  // QNX
#    define throw_specifier
#else  // Linux
#    define throw_specifier throw()
#endif

#define MOCKUNUSED(var) (void)(var)

static int mockReturnShmOpen;
static int mockReturnShmUnlink;
static int mockReturnFtruncate;
static void* mockReturnMmap_p;
static int mockReturnMunmap;

extern "C"
{

    int shm_open(const char* name, int oflag, mode_t mode)
    {
        MOCKUNUSED(name);
        MOCKUNUSED(oflag);
        MOCKUNUSED(mode);
        return mockReturnShmOpen;
    }

    int shm_unlink(const char* name)
    {
        MOCKUNUSED(name);
        return mockReturnShmUnlink;
    }

    int ftruncate(int fildes, off_t length)
    {
        MOCKUNUSED(fildes);
        MOCKUNUSED(length);
        return mockReturnFtruncate;
    }

    void* mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset) throw_specifier
    {
        MOCKUNUSED(addr);
        MOCKUNUSED(length);
        MOCKUNUSED(prot);
        MOCKUNUSED(flags);
        MOCKUNUSED(fd);
        MOCKUNUSED(offset);
        return mockReturnMmap_p;
    }

    int munmap(void* addr, size_t length) throw_specifier
    {
        MOCKUNUSED(addr);
        MOCKUNUSED(length);
        return mockReturnMunmap;
    }
}
#endif
