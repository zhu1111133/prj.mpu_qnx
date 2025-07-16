//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/heap/tracer.hpp
/// @brief     lib to access to heap_trace library
/// @copyright Robert Bosch GmbH and ETAS GmbH 2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__TRACER_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__TRACER_H_

#include <cstddef>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

class Tracer final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_fun__Tracer, Enable);
    FRIEND_TEST(TestUT__ucm_lib_fun__Tracer, Disable);
    FRIEND_TEST(TestUT__ucm_lib_fun__Tracer, GetMaxUsedMemory);
    FRIEND_TEST(TestUT__ucm_lib_fun__Tracer, GetCurrentUsedMemory);
#endif

public:
    static void Enable() noexcept;
    static void Disable() noexcept;
    static std::size_t GetMaxUsedMemory() noexcept;
    static std::size_t GetCurrentUsedMemory() noexcept;

private:
    static void SetEnableValue(int value) noexcept;
    static std::size_t GetTracerValue(const char* name) noexcept;
};

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__TRACER_H_
