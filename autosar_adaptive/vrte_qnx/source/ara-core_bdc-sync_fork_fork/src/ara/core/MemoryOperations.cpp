// =====================================================================================
//  C O P Y R I G H T
// -------------------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// ======================================================================================

#include "ara/core/internal/MemoryOperations.h"
#include "ara/core/abort.h"
#include "ara/core/span.h"
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <limits>

namespace ara {
namespace core {
namespace internal {

void* MemoryAllocate(std::size_t count) {
    // RULECHECKER_comment(1,1, check_stdlib_use_alloc, "Allowed by exception. Used in custom dynamic memory allocation.", true_no_defect);
    char* ptr{static_cast<char*>(std::malloc(count))};

    if(ptr == nullptr) {
        ara::core::Abort("[core-types][internal][FATAL] std::malloc() - Requested size is too large");
    }

    // If count is zero, the behavior is implementation defined (null pointer may be returned, 
    // or some non-null pointer may be returned that may not be used to access storage, but has to be passed to std::free). 
    if(count == 0U) {
        return ptr;
    }

    // Using span to not run into M5-0-15 violations
    ara::core::Span<char> data(ptr, count);

    // Writing to memory to avoid the "out-of-memory killer" later on   
    // Writing a byte per page will ensure "page-in" and prevent lazy allocation of pages by non-safety OS's (e.g Linux)

    // int getpagesize() returns the number of bytes in a page. This is the system's page size,
    // which is not necessarily the same as the hardware page size.
    // Note: The assumption is that the hardware page size does not need to accounted for.
    // RULECHECKER_comment(1,1, check_static_object_dynamic_initialization, "const static is used as runtime optimization.", true)
    const static std::size_t page_size{static_cast<std::size_t>(getpagesize())}; // os specific page size

    // count == 0 handled above 
    // writing to every new page, or just once at the beginning if i < page_size
    for(std::size_t i{0U}; i < count && i < std::numeric_limits<std::size_t>::max()-page_size; i+=page_size) {
        data[i] = 'F'; // F has no meaning, it is chosen at random
    }

    // Writing to the end to ensure that the last page is written to.
    data.back() = 'F'; // F has no meaning, it is chosen at random

    return ptr;
}

void MemoryDeallocate(void* ptr) {
    // RULECHECKER_comment(1,1, check_stdlib_use_alloc, "Allowed by exception. Used in custom dynamic memory deallocation.", true_no_defect);
    std::free(ptr);
}

}  // namespace internal
}  // namespace core
}  // namespace ara
