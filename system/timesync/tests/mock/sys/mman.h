#ifndef __MMAN_H_INCLUDED
#define __MMAN_H_INCLUDED

extern int mock_shm_open;
extern int mock_shm_unlink;
extern int mock_mmap;
extern int ftruncate_flag;

#pragma message("MOCK mman.h")
#if defined(__cplusplus)
extern "C"
{
#endif

#define PROT_NONE       0x00000000
#define PROT_READ       0x00000100  /*!< Pages can be read      */
#define PROT_WRITE      0x00000200  /*!< Pages can be written   */
#define PROT_EXEC       0x00000400  /*!< Pages can be executed  */
#define MAP_SHARED      0x00000001  /*!< Changes impact underlying object */
#define MAP_FAILED      ((void *)-1)

int shm_open(__const char *__path, int __oflag, mode_t __mode);
int shm_unlink(__const char *__path);
void *mmap(void *__addr, size_t __len, int __prot, int __flags, int __fd, off_t __off);

#if defined(__cplusplus)
}
#endif

#endif  // __MMAN_H_INCLUDED