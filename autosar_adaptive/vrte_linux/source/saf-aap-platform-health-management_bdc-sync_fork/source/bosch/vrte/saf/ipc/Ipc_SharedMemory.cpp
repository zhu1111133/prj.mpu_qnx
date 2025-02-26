//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "Ipc_SharedMemory.hpp"

#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ipc
{

SharedMemory::SharedMemory(const char* const f_sharedMemoryPath_p, const uint32_t f_sharedMemorySize) noexcept(false) :
    // Set the access rights of the Shared memory: read/write access
    // for the owner of the shared memory, and read access for other processes
    // (438(octal 0666) in access rights would mean rw- rw- rw-)
    k_sharedMemoryAccessRights(static_cast<mode_t>(438)),
    k_sharedMemoryPath(f_sharedMemoryPath_p),
    sharedMemoryFileDescriptor(-1),
    sharedMemory_p(nullptr),
    sharedMemorySize(f_sharedMemorySize)
{
    static_cast<void>(f_sharedMemoryPath_p);
}

/* RULECHECKER_comment(0, 46, check_copy_in_move_constructor, "The default move constructor invokes parameterised\
   constructor internally. This invokes ara::core::String copy construction", true_no_defect) */
SharedMemory::SharedMemory(SharedMemory&& f_other) noexcept(false) :
    k_sharedMemoryAccessRights(f_other.k_sharedMemoryAccessRights),
    k_sharedMemoryPath(f_other.k_sharedMemoryPath),
    sharedMemoryFileDescriptor(f_other.sharedMemoryFileDescriptor),
    sharedMemory_p(f_other.sharedMemory_p),
    sharedMemorySize(f_other.sharedMemorySize)
{
    f_other.sharedMemoryFileDescriptor = -1;
    f_other.sharedMemory_p = nullptr;
    f_other.sharedMemorySize = 0U;
}

SharedMemory::~SharedMemory(void) noexcept(true)
{
    /// Class which is tracking the shared memory will be destroyed
    /// if the unmap fails no action can be taken.
    (void)unmap();
}

bool SharedMemory::destroy(void) noexcept(true)
{
    bool unlinkSuccessful{false};

    /// Shared memory shall be unlinked even if unmap fails, therfore return value of unmap is ignored.
    (void)unmap();

    if (sharedMemoryFileDescriptor != -1)
    {
        if (shm_unlink(k_sharedMemoryPath.c_str()) == 0)
        {
            sharedMemory_p = nullptr;
            sharedMemoryFileDescriptor = -1;
            unlinkSuccessful = true;
        }
    }
    return unlinkSuccessful;
}

bool SharedMemory::create(void) noexcept(true)
{
    bool creationSuccessful{false};

    // Only create shared memory if none is currently existing
    if (sharedMemoryFileDescriptor == -1)
    {
        /* RULECHECKER_comment(0, 4, check_bitop_type, "Bitwise operator is for the file operation\
           not for bit operation", false) */
        sharedMemoryFileDescriptor =
            shm_open(k_sharedMemoryPath.c_str(), O_CREAT | O_EXCL | O_RDWR, k_sharedMemoryAccessRights);

        if (sharedMemoryFileDescriptor != -1)
        {
            if (ftruncate(sharedMemoryFileDescriptor, static_cast<off64_t>(sharedMemorySize)) == 0)
            {
                if (mapReadWrite())
                {
                    creationSuccessful = true;
                }
            }
        }
    }
    else
    {
        creationSuccessful = true;
    }
    return creationSuccessful;
}

bool SharedMemory::connectReadWrite(void) noexcept(true)
{
    bool connectionSuccessful{false};

    sharedMemoryFileDescriptor = shm_open(k_sharedMemoryPath.c_str(), O_RDWR, k_sharedMemoryAccessRights);
    if (mapReadWrite())
    {
        connectionSuccessful = true;
    }
    return connectionSuccessful;
}

bool SharedMemory::resizeReadWrite(const uint32_t f_sharedMemorySize) noexcept(true)
{
    bool remapSuccessful{false};

    if (f_sharedMemorySize > 0U)
    {
        if (sharedMemory_p != nullptr)
        {
            (void)munmap(sharedMemory_p, static_cast<size_t>(sharedMemorySize));

            sharedMemorySize = f_sharedMemorySize;

            if (mapReadWrite())
            {
                remapSuccessful = true;
            }
        }
    }

    return remapSuccessful;
}

void* SharedMemory::getPointer(void) const noexcept(true) 
{
    return sharedMemory_p;
}

bool SharedMemory::mapReadWrite(void) noexcept(true)
{
    bool mapSuccessful{false};

    if (sharedMemoryFileDescriptor != -1)
    {
        /* RULECHECKER_comment(0, 4, check_bitop_type, "Bitwise operator is for the file operation\
           not for bit operation", false) */
        sharedMemory_p = mmap(nullptr, static_cast<size_t>(sharedMemorySize), PROT_READ | PROT_WRITE, MAP_SHARED,
                              sharedMemoryFileDescriptor, 0);
        /* RULECHECKER_comment(0, 5, check_c_style_cast, "MAP_FAILED internally type casted and returns from the\
           standard library", true_no_defect) */
        /* RULECHECKER_comment(0, 3, check_cast_integer_to_pointer, "mmap() returns MAP_FAILED on\
           failure", true_no_defect) */
        if (sharedMemory_p != MAP_FAILED)
        {
            mapSuccessful = true;
        }
        else
        {
            sharedMemory_p = nullptr;
        }
    }
    return mapSuccessful;
}

bool SharedMemory::unmap(void) noexcept(true)
{
    bool unmapSuccessful{false};

    if (sharedMemory_p != nullptr)
    {
        if (munmap(sharedMemory_p, static_cast<size_t>(sharedMemorySize)) == 0)
        {
            sharedMemory_p = nullptr;
            unmapSuccessful = true;
        }
        }
    return unmapSuccessful;
}

const char* SharedMemory::getPath(void) const noexcept(true) 
{
    return k_sharedMemoryPath.c_str();
}

}  // namespace ipc
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
