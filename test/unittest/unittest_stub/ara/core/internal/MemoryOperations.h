//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2023-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================


#ifndef ARA_CORE_INTERNAL_MEMORYOPERATIONS_H_
#define ARA_CORE_INTERNAL_MEMORYOPERATIONS_H_

#include <sys/mman.h>
#include <cstddef>
namespace ara {
namespace core {
namespace internal {

/// @brief Allocates count bytes of uninitialized storage.
/// @note A "page-in" is ensured by writing some bytes to the storage
/// @param count number of bytes to allocate 
/// @return On success, returns the pointer to the beginning of newly allocated memory. On failure, returns a null pointer.
void* MemoryAllocate(std::size_t count);

/// @brief Deallocates the space previously allocated by MemoryAllocate
/// @param ptr pointer to the memory to deallocate
void MemoryDeallocate(void* ptr);

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INTERNAL_MEMORYOPERATIONS_H_
