//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      DaemonMemoryPool.cpp
/// @brief     GlobalSafeMemoryPool to be used for exm-daemon
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#include "utils/NoisyResource.hpp"
#include "ara/core/abort.h"

namespace exm
{
namespace utils
{

// clang-format off
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION <Following code can not be marked as covered by the coverage tool because of Abort() call. Unit test for this method is available and it is executed successfully.>
#    pragma CTC SKIP
#endif
void* NoisyResource::do_allocate(std::size_t bytes, std::size_t alignment) noexcept
{
    static_cast<void>(bytes);
    static_cast<void>(alignment);
    ara::core::Abort("Default memory resources used!\n");
}

void NoisyResource::do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept
{
    static_cast<void>(p);
    static_cast<void>(bytes);
    static_cast<void>(alignment);
    ara::core::Abort("Default memory resources used!\n");
}

bool NoisyResource::do_is_equal(const ara::core::pmr::memory_resource& other) const noexcept
{
    static_cast<void>(other);
    ara::core::Abort("Default memory resources used!\n");
}
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif
// clang-format on 
} // namespace utils
} // namespace exm
