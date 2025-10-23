//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//     Projectname: IPPC
//  Target systems: cross platform
//       Compilers: ISO C compliant or higher
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: Balazs Bellon
//  Department: XC-AS/EPS1
//=============================================================================
/// @file  ippc_shm.c
//=============================================================================

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include "ippc_shm/ippc_shm.h"

#define __EXT_QNX
#define PROT_READ       0x00000100  /* pages can be read      */
#define PROT_WRITE      0x00000200  /* pages can be written   */
#define PROT_EXEC       0x00000400  /* pages can be executed  */
#define PROT_NOCACHE    0x00000800  /* pages are not cached   */
//for now for ease of use set permissions to 0777
//TODO: in the future make this user definable
// PRQA S 336 1 # POSIX file permissions are OCTAL, using hex numbers here would make this macro less understandable
#define IPPC_SHM_ACCESS_FLAGS (0777)

EIppcStatus ippc_shm_create(SIppcShmHandler* const f_handler,
                              SIppcRegistry* const f_registry,
                                 const char* const f_shm,
                                      const size_t f_size,
                                    const uint32_t f_entry_count)
{
    EIppcStatus status = E_IPPC_FAIL;
    int res;

    (void)shm_unlink(f_shm);

    // PRQA S 339 1 # POSIX file permissions are OCTAL, cannot avoid using these built-in macros
    int fd = shm_open(f_shm, O_RDWR | O_CREAT, IPPC_SHM_ACCESS_FLAGS);

    if (-1 != fd)
    {
        res = ftruncate(fd, (off_t)f_size);

        if (0 == res)
        {
            // PRQA S 339 1 # POSIX file permissions are OCTAL, cannot avoid using these built-in macros
            void* addr = mmap(NULL, f_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

            // PRQA S 2895 1 # MAP_FAILED is a built in type, it is used according to the QNX manual and cannot be redefined
            if (MAP_FAILED != addr)
            {
                status = ippc_shm_handler_init_shm(f_handler,
                                                   f_registry,
                                                   addr,
                                                   f_size,
                                                   f_entry_count);
                f_registry->m_fd_shm = fd;
            }
            else
            {
                (void)close(fd);
            }
        }
        else
        {
            (void)close(fd);
        }
    }

    return status;
}

EIppcStatus ippc_shm_exists(const char* const f_shm)
{
    EIppcStatus status = E_IPPC_FAIL;

    // PRQA S 339 1 # POSIX file permissions are OCTAL, cannot avoid using these built-in macros
    int fd = shm_open(f_shm, O_RDONLY, 0777);

    if (-1 != fd)
    {
        struct stat shm_stats;
        int res = fstat(fd, &shm_stats);

        if (0 == res && 0 < shm_stats.st_size)
        {
            // PRQA S 339 1 # POSIX file permissions are OCTAL, cannot avoid using these built-in macros
            void* addr = mmap(NULL, (size_t)shm_stats.st_size, PROT_READ, MAP_SHARED, fd, 0);

            // PRQA S 2895 1 # MAP_FAILED is a built in type, it is used according to the QNX manual and cannot be redefined
            if (MAP_FAILED != addr)
            {
                // PRQA S 0316 1 # Cast from void* to const SIppcRegistryMeta* is intentional and necessary
                const SIppcRegistryMeta *meta = (const SIppcRegistryMeta*)addr;

                if (E_IPPC_OK == ippc_registry_meta_valid(meta))
                {
                    status = E_IPPC_OK;
                }

                (void)munmap(addr, (size_t)shm_stats.st_size);
                (void)close(fd);
            }
            else
            {
                (void)close(fd);
            }
        }
        else
        {
            (void)close(fd);
        }
    }

    return status;
}

EIppcStatus ippc_shm_attach_registry(SIppcRegistry* const f_registry, const char* const f_shm)
{
    EIppcStatus status = E_IPPC_FAIL;

    // PRQA S 339 1 # POSIX file permissions are OCTAL, cannot avoid using these built-in macros
    int fd = shm_open(f_shm, O_RDWR, 0777);

    if (-1 != fd)
    {
        struct stat shm_stats;
        int res = fstat(fd, &shm_stats);

        if (0 == res && 0 < shm_stats.st_size)
        {
            // PRQA S 339 1 # POSIX file permissions are OCTAL, cannot avoid using these built-in macros
            void* addr = mmap(NULL, (size_t)shm_stats.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

            // PRQA S 2895 1 # MAP_FAILED is a built in type, it is used according to the QNX manual and cannot be redefined
            if (MAP_FAILED != addr)
            {
                // PRQA S 0316 1 # Cast from void* to SIppcRegistryMeta* is intentional and necessary
                f_registry->m_meta = (SIppcRegistryMeta*)addr;

                if (E_IPPC_OK == ippc_registry_meta_is_finalized(f_registry->m_meta))
                {
                    // PRQA S 0310, 0316, 3305 1 # Cast from void* to SIppcRegistryMeta* is intentional and necessary
                    f_registry->m_entries = (SIppcRegistryEntry*)&(((uint8_t*)addr)[f_registry->m_meta->m_entries]);
                    f_registry->m_fd_shm = fd;
                    f_registry->m_addrtr = E_IPPC_ADDRTR_SHMEM;
                    // PRQA S 0317 1 # Cast from void* to uint8_t* is intentional and necessary
                    f_registry->m_addrtr_ptr = addr;

                    if (0UL != f_registry->m_meta->m_syncs && 0U != f_registry->m_meta->m_sync_count)
                    {
                        // PRQA S 0310, 0316, 3305 1 # Cast from void* to SIppcRegistryMeta* is intentional and necessary
                        f_registry->m_syncs = (SIppcSync*)&(((uint8_t*)addr)[f_registry->m_meta->m_syncs]);
                    }

                    status = E_IPPC_OK;
                }
                else
                {
                    //registry invalid or not yet finalized
                    (void)munmap(addr, (size_t)shm_stats.st_size);
                    (void)close(fd);
                    ippc_error_handler(E_IPPC_REGISTRY_INVALID, (void*)f_registry, addr);
                }
            }
            else
            {
                (void)close(fd);
            }
        }
        else
        {
            (void)close(fd);
        }
    }

    if (E_IPPC_FAIL == status)
    {
        f_registry->m_meta = NULL;
        f_registry->m_entries = NULL;
        f_registry->m_fd_shm = -1;
        f_registry->m_addrtr = E_IPPC_ADDRTR_NONE;
        f_registry->m_addrtr_ptr = NULL;
    }

    return status;
}

// #ifdef __QNX__
#include <errno.h>
#include <stdlib.h>
// #endif

EIppcStatus ippc_shm_attach_registry_string(SIppcRegistry* const f_registry, const char* const f_str)
{
// #ifdef __QNX__
//physical addresses only supported on QNX
    IPPC_XARCH_PTR f_xptr = 0UL;

    if ('/' != f_str[0])
    {
        if ('0' == f_str[0] && ('x' == f_str[1] || 'X' == f_str[1]))
        {
            errno = 0;
            f_xptr = (IPPC_XARCH_PTR)strtoull(&f_str[2], NULL, 16);

            if (0 != errno)
            {
                return E_IPPC_FAIL;
            }
        }
        else
        {
            errno = 0;
            f_xptr = (IPPC_XARCH_PTR)strtoull(f_str, NULL, 10);

            if (0 != errno)
            {
                return E_IPPC_FAIL;
            }
        }
    }

    if (0UL == f_xptr)
    {
        return ippc_shm_attach_registry(f_registry, f_str);
    }
    else
    {
        return ippc_shm_attach_registry_physical(f_registry, f_xptr);
    }
// #else
//     return ippc_shm_attach_registry(f_registry, f_str);
// #endif
}

EIppcStatus ippc_shm_close_registry(SIppcRegistry* const f_registry)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (-1 != f_registry->m_fd_shm && E_IPPC_ADDRTR_SHMEM == f_registry->m_addrtr)
    {
        int res = close(f_registry->m_fd_shm);

        if (0 == res)
        {
            f_registry->m_meta = NULL;
            f_registry->m_entries = NULL;
            f_registry->m_fd_shm = -1;
            f_registry->m_addrtr = E_IPPC_ADDRTR_NONE;
            f_registry->m_addrtr_ptr = NULL;
            status = E_IPPC_OK;
        }
    }

    return status;
}

EIppcStatus ippc_shm_unlink(const char* const f_shm)
{
    EIppcStatus status = E_IPPC_FAIL;
    int res = shm_unlink(f_shm);

    if (0 == res)
    {
        status = E_IPPC_OK;
    }

    return status;
}

// #ifdef __QNX__
EIppcStatus ippc_shm_create_physical(SIppcShmHandler* const f_handler,
                                       SIppcRegistry* const f_registry,
                                       const IPPC_XARCH_PTR f_addr,
                                               const size_t f_size,
                                             const uint32_t f_entry_count)
{
    EIppcStatus status = E_IPPC_FAIL;
    void* addr = ippc_shm_map_physical(f_addr, f_size, E_IPPC_RW, E_IPPC_NON_CACHED);

    if (NULL != addr)
    {
        status = ippc_shm_handler_init_physical(f_handler,
                                                f_registry,
                                                addr,
                                                f_size,
                                                f_entry_count,
                                                f_addr);
        f_registry->m_fd_shm = -1;
    }

    return status;
}

EIppcStatus ippc_shm_exists_physical(const IPPC_XARCH_PTR f_addr)
{
    EIppcStatus status = E_IPPC_FAIL;

    void* addr = ippc_shm_map_physical(f_addr, sizeof(SIppcRegistryMeta), E_IPPC_RD, E_IPPC_NON_CACHED);

    if (NULL != addr)
    {
        // PRQA S 0316 1 # Cast from void* to const SIppcRegistryMeta* is intentional and necessary
        const SIppcRegistryMeta* meta = (const SIppcRegistryMeta*)addr;

        if (E_IPPC_OK == ippc_registry_meta_valid(meta))
        {
            status = E_IPPC_OK;
        }

        (void)ippc_shm_munmap_physical(addr, sizeof(SIppcRegistryMeta));
    }

    return status;
}

EIppcStatus ippc_shm_attach_registry_physical(SIppcRegistry* const f_registry, const IPPC_XARCH_PTR f_addr)
{
    EIppcStatus status = E_IPPC_FAIL;
    void* addr = ippc_shm_map_physical(f_addr, sizeof(SIppcRegistryMeta), E_IPPC_RD, E_IPPC_NON_CACHED);
    printf("kyv5kor:addr:0x%x \n", addr);
    if (NULL != addr)
    {
        // printf("kyv5kor:addr1 \n");
        void* addr_entries;
        // PRQA S 0316 1 # Cast from void* to SIppcRegistryMeta* is intentional and necessary
        f_registry->m_meta = (SIppcRegistryMeta*)addr;
        f_registry->m_fd_shm = -1;
        printf("kyv5kor:addr f_registry->m_meta:0x%x \n",f_registry->m_meta);
        if (E_IPPC_OK == ippc_registry_meta_is_finalized(f_registry->m_meta))
        {
            // printf("kyv5kor:addr2 \n");
            f_registry->m_addrtr = E_IPPC_ADDRTR_PHYSICAL;
            f_registry->m_addrtr_ptr = NULL;

            //only read access required for registry
            addr_entries = ippc_shm_map_physical(f_registry->m_meta->m_entries,
                                                 sizeof(SIppcRegistryEntry) * (size_t)f_registry->m_meta->m_count_max,
                                                 E_IPPC_RD,
                                                 E_IPPC_NON_CACHED);
            // printf("kyv5kor: addr_entries:0x%x \n",addr_entries);
            if (addr_entries != NULL)
            {
                // PRQA S 0316 1 # Cast from void* to SIppcRegistryEntry* is intentional and necessary
                f_registry->m_entries = (SIppcRegistryEntry*)addr_entries;
                f_registry->m_syncs = NULL;
                status = E_IPPC_OK;
            }
            else
            {
                //registry has no valid entries
                f_registry->m_entries = NULL;
                (void)ippc_shm_munmap_physical(addr, sizeof(SIppcRegistryMeta));
                ippc_error_handler(E_IPPC_REGISTRY_INVALID, (void*)f_registry, addr_entries);
            }

            // printf("kyv5kor: f_registry->m_entries:0x%x,status:0x%x \n",f_registry->m_entries,status);
        }
        else
        {
            //registry invalid or not yet finalized
            (void)ippc_shm_munmap_physical(addr, sizeof(SIppcRegistryMeta));
            ippc_error_handler(E_IPPC_REGISTRY_INVALID, (void*)f_registry, addr);
        }
    }

    if (E_IPPC_FAIL == status)
    {
        f_registry->m_meta = NULL;
        f_registry->m_entries = NULL;
        f_registry->m_fd_shm = -1;
        f_registry->m_addrtr = E_IPPC_ADDRTR_NONE;
        f_registry->m_addrtr_ptr = NULL;
    }

    // printf("kyv5kor: status:0x%x \n",status);
    return status;
}

EIppcStatus ippc_shm_close_registry_physical(SIppcRegistry* const f_registry)
{
    EIppcStatus status = E_IPPC_OK;

    if (E_IPPC_ADDRTR_PHYSICAL == f_registry->m_addrtr)
    {
        EIppcStatus ret = ippc_shm_munmap_physical(f_registry->m_entries, sizeof(SIppcRegistryEntry) * (size_t)f_registry->m_meta->m_count_max);

        if (E_IPPC_OK != ret)
        {
            status = E_IPPC_FAIL;
        }

        ret = ippc_shm_munmap_physical(f_registry->m_meta, sizeof(SIppcRegistryMeta));

        if (E_IPPC_OK != ret)
        {
            status = E_IPPC_FAIL;
        }

        if (E_IPPC_OK == status)
        {
            f_registry->m_meta = NULL;
            f_registry->m_entries = NULL;
            f_registry->m_fd_shm = -1;
            f_registry->m_addrtr = E_IPPC_ADDRTR_NONE;
            f_registry->m_addrtr_ptr = NULL;
        }
    }

    return status;
}


// int munmap_device_memory(void *f_addr, size_t f_size) {
//     size_t page_size = sysconf(_SC_PAGESIZE);

//     uintptr_t addr_val = (uintptr_t)f_addr;
//     uintptr_t base_addr = addr_val & ~(page_size - 1);
//     size_t offset = addr_val & (page_size - 1);
//     size_t total_len = f_size + offset;

//     int ret = munmap((void *)base_addr, total_len);
//     if (ret < 0) {
//         // Optional: set errno or handle error
//         return -1;
//     }
//     return 0;
// }

// #define NOFD -1  // for compatibility

// void* mmap_device_memory(void *addr, size_t len, int prot, int flags, int fd, off_t offset) {
//     int mem_fd;
//     volatile uint32_t* mapped_addr;

//     // printf("mmap_device_memory\n");
//     // If fd is NOFD, open /dev/mem to access physical memory
//     if (fd == NOFD) {
//         mem_fd = open("/dev/mem", O_RDWR | O_SYNC);
//         // printf("mem_fd :0x%x \n",mem_fd);
//         if (mem_fd < 0) {
//             perror("open /dev/mem");
//             return MAP_FAILED;
//         }
//     } else {
//         mem_fd = fd;
//     }

//     // offset must be page aligned
//     off_t page_size = sysconf(_SC_PAGESIZE);
//     off_t page_base = offset & ~(page_size - 1);
//     off_t page_offset = offset - page_base;

//     // #if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
//     // #warning "__QNX__ is defined xxxxxx"
//     // // printf("page_size:0x%x, page_base:0x%x, page_offset:0x%x \n",page_size,page_base,page_offset);
//     // #endif

//     //printf("mmap(addr=%p, len=0x%zx, prot=0x%x, flags=0x%x, fd=%d, offset=0x%lx)\n",addr, len + page_offset, prot, flags, mem_fd, (unsigned long)page_base);
//      mapped_addr = mmap(addr, len + page_offset, prot, flags, mem_fd, page_base);

//     // printf("mmap_device_memory mapped_addr:0x%lx \n",mapped_addr);
//     if (mapped_addr == MAP_FAILED) {
//         perror("mmap");
//         if (fd == NOFD) close(mem_fd);
//         return MAP_FAILED;
//     }

//     // Adjust pointer for offset inside the page
//     void* ret_addr = (void *)((char *)mapped_addr + page_offset);

//     // Close fd if opened here
//     if (fd == NOFD) {
//         close(mem_fd);
//     }

//     return ret_addr;
// }

// // Maps physical device memory as non-cacheable and returns virtual address
// void *mmap_device_memory(void *addr, size_t len, int prot, int flags, uintptr_t physaddr) {
//     /*
//     addr     : preferred virtual address (or NULL for auto)
//     len      : length of the mapping
//     prot     : protection flags (PROT_READ | PROT_WRITE)
//     flags    : mapping flags (should include MAP_DEVICE | MAP_PHYS | MAP_SHARED)
//     physaddr : physical address of device memory to map
//     */

//     // Call QNX's mmap with these parameters
//     void *mapped_addr = mmap(addr, len, prot, flags, -1, physaddr);
//     if (mapped_addr == MAP_FAILED) {
//         // mmap failed, errno is set
//         return MAP_FAILED;
//     }
//     return mapped_addr;
// }

void* ippc_shm_map_physical(const IPPC_XARCH_PTR f_addr,
                                    const size_t f_size,
                             const EIppcProtMode f_prot,
                         const EIppcCachingState f_caching)
{
    void* result = NULL;
    int prot  = PROT_READ;
    int flags = 0;

    if (E_IPPC_RW == f_prot)
    {
        prot |= PROT_WRITE;
    }

    if (E_IPPC_NON_CACHED == f_caching)
    {
        prot |= PROT_NOCACHE;
    }

    // printf("mmap_device_memory f_addr:0x%lx \n",f_addr);
    result = mmap_device_memory(NULL,
                                f_size,
                                prot,
                                flags,
                                f_addr);

    // PRQA S 2895 1 # MAP_FAILED is a built in type, it is used according to the QNX manual and cannot be redefined
    if (MAP_FAILED == result)
    {
        result = NULL;
    }

    return result;
}

EIppcStatus ippc_shm_munmap_physical(void* const f_addr, const size_t f_size)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (0 == munmap_device_memory(f_addr, f_size))
    {
        status = E_IPPC_OK;
    }

    return status;
}

// #endif
