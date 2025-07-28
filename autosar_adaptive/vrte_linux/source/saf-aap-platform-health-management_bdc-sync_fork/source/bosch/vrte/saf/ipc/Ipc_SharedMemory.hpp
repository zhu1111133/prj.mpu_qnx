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
#ifndef IPC_SHAREDMEMORY_HPP_INCLUDED
#define IPC_SHAREDMEMORY_HPP_INCLUDED

#include <ara/core/string.h>
#include <sys/mman.h>

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ipc
{

/// @brief Shared Memory
/// @details The SharedMemory class abstracts the common use cases when working with shared memory
/// It e.g. stores the shared memory file descriptor internally and internally invokes mmap/unmap calls.
class SharedMemory
{
public:
    /// @brief No Default Constructor.
    SharedMemory() = delete;

    /// @brief No Copy Constructor
    SharedMemory(const SharedMemory&) = delete;
    /// @brief No Copy Assignment
    SharedMemory& operator=(const SharedMemory&) = delete;
    /// @brief No Move Assignment
    SharedMemory& operator=(SharedMemory&&) = delete;

    /// @brief Constructor
    /// @param [in] f_sharedMemoryPath_p  Path (relative to /dev/shmem/)
    ///                                   where shared memory shall be available.
    /// @param [in] f_sharedMemorySize    Size (in bytes) that shall be available for the
    ///                                   shared memory (should be greater than 0).
    SharedMemory(const char* const f_sharedMemoryPath_p, const uint32_t f_sharedMemorySize) noexcept(false);

    /// @brief Move constructor
    /// @param [in] f_other SharedMemory object which is moved.
    SharedMemory(SharedMemory&& f_other) noexcept(false);

    /// @brief Destructor
    virtual ~SharedMemory() noexcept(true);

    /// @brief Create shared Memory
    /// @details Tries to creates a shared memory at path given during construction
    /// and of size given during construction.
    /// @return bool true   Shared memory was created successfully.
    ///              false  Error occurred during shared memory creation.
    bool create(void) noexcept(true);

    /// @brief Removes (unlinks) shared Memory
    /// @details Tries to unlink the shared memory from the caller process's space
    /// @return bool true   Unlinking of the shared memory was successful.
    ///              false  Error occurred during unlink of the shared memory.
    /// NOTE: This function doesn't affect any references to the shared memory
    /// object (i.e., file descriptors or memory mappings). If more than one
    /// reference to the shared memory object exists, then the link count is
    /// decremented, but the shared memory segment isn't actually removed
    /// until you remove all open and map references to it.
    bool destroy(void) noexcept(true);

    /// @brief Connect shared memory with read/write access
    /// @details Tries to connect to a shared memory which is available in path given during construction
    /// and of size given during construction.
    /// @return bool true   Shared memory was connected successfully.
    ///              false  Error occurred during connecting shared memory.
    bool connectReadWrite(void) noexcept(true);

    /// @brief Resize a created/connected shared memory
    /// @details Tries to resize a shared memory.
    /// Function is intended to be used when the shared memory is to be dynamically scaled.
    /// Note: No new shared memory will be opened only the memory will be re-mapped to the give size.
    /// @param [in] f_sharedMemorySize  Size (in bytes) that shall be available for the shared memory.
    ///             NOTE: Size of the shared memory should be a non-zero positive value.
    /// @return bool true   Resizing was successful.
    ///              false  Error occurred during resizing.
    bool resizeReadWrite(const uint32_t f_sharedMemorySize) noexcept(true);

    /// @brief Get the pointer to the mapped shared memory
    /// @return void*   Pointer to created/connected shared memory.
    /// Note: Can only return valid pointer if create...() or connect...() method call was successful.
    void* getPointer(void) const noexcept(true) ;

    /// @brief Get the path of the Shared memory (relative to /dev/shmem/)
    /// @return const char*   Path of the connected shared memory
    ///                       (relative to /dev/shmem/)
    const char* getPath(void) const noexcept(true) ;

protected:
    /// @brief Memory map the shared memory with Read/Write access
    /// @return bool true   Memory mapping was successful.
    ///              false  Error occurred during memory mapping.
    bool mapReadWrite(void) noexcept(true);

    /// @brief Unmap the shared memory
    /// @details Tries to remove the mappings of the shared Memory address space
    /// from the caller process
    /// @return bool true   Unmapping of the shared memory was successful.
    ///              false  Error occurred during unmap of the shared memory.
    bool unmap(void) noexcept(true);

private:
    /// Access permissions for the users of the Shared memory
    const mode_t k_sharedMemoryAccessRights;

    /// Shared memory path in the system, which is relative to /dev/shmem/
    const ara::core::String k_sharedMemoryPath;

    /// File descriptor associated with the shared memory once it is created
    int32_t sharedMemoryFileDescriptor;

    /// Pointer to the calling process's address space which maps to the
    /// shared memory
    void* sharedMemory_p;

    /// Size of the shared memory (in bytes)
    uint32_t sharedMemorySize;
};

}  // namespace ipc
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
