#include "sys/mman.h"
#include "commInfoShm.h"
#include <iostream>

int mock_shm_open = 0;
int mock_shm_unlink = 0;
int mock_mmap = 0;

#define MAP_FAILED (void *)-1

int shm_open(__const char *__path, int __oflag, mode_t __mode)
{
    if (mock_shm_open == 1)
    {
        return 0;
    }
    else if (mock_shm_open == 2)
    {
        errno = EEXIST + 1;
        return 0;
    }
    else if(mock_shm_open == 3)
    {
        errno = EEXIST + 1;
        return -1;
    }
    else if (mock_shm_open == 4)
    {
        errno = EEXIST;
        return -1;
    }
    else if (mock_shm_open == 5)
    {
        mock_shm_open = 6;
        errno = EEXIST;
        return -1;
    }
    else if (mock_shm_open == 6)
    {
        return 0;
    }
    else
    {
        errno = EEXIST;
    }
    return -1;
}

int shm_unlink(__const char *__path)
{
    if (mock_shm_unlink == 1)
    {
        return 0;
    }

    return -1;
}

void *mmap(void *__addr, size_t __len, int __prot, int __flags, int __fd, off_t __off)
{
    if (mock_shm_unlink == 1)
    {
        return malloc(sizeof(CommInfoShm));
    }
    return MAP_FAILED;
}