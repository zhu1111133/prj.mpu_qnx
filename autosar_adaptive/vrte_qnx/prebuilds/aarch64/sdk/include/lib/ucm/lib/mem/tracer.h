//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/mem/tracer.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__TRACER__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__TRACER__H_

#include <deque>
#include <thread>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/fun/oslog.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/fun/unordered_map.h"
#include "ucm/lib/fun/source_location.h"

/// @addtogroup bosch_vrte_ucm_lib_mem
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

/// @class Tracer tracer.h ucm/lib/mem/tracer.h
/// @ingroup bosch_vrte_ucm_lib_mem
/// @brief The class provides functionality for tracing memory allocations.
///
class Tracer
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_mem__Tracer, sizes);
#endif

public:
    using sloc_type = fun::source_location;
    using fifo_size = fun::FIFO::value_type;

    struct Line
    {
        bool acquire{false};
        fifo_size rp_{0U};
        fifo_size wp_{0U};
        std::size_t usage_{0U};
        sloc_type sloc_{sloc_type::current()};
        pthread_t thrid_{pthread_self()};
    };

    explicit Tracer(const char* name) noexcept;

    Tracer(Tracer&&) noexcept = default;
    Tracer(const Tracer&)     = delete;

    Tracer& operator=(Tracer&&)      = delete;
    Tracer& operator=(const Tracer&) = delete;

    ~Tracer() = default;

    const char* dump(const char* msg) noexcept;

    void acquire(fifo_size rp, fifo_size wp,
                 sloc_type sloc = sloc_type::current()) noexcept;

    void release(fifo_size rp, fifo_size wp,
                 sloc_type sloc = sloc_type::current()) noexcept;

private:
    fun::string name_{};
    std::size_t usage_{0U};
    std::size_t maxlen_{128U};
    std::deque<Line> lines_{};

    static void print_line(const Line& line) noexcept;
};

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__TRACER__H_
