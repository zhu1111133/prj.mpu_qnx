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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/mem/tracer/ucm/lib/mem/tracer.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__TRACER__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__TRACER__H_

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/fun/oslog.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/fun/unordered_map.h"
#include "ucm/lib/fun/source_location.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

class Tracer
{
public:
    using sloc_type = fun::source_location;
    using fifo_size = fun::FIFO::value_type;

    explicit Tracer(const char*) noexcept {}

    Tracer(Tracer&&) noexcept = default;
    Tracer(const Tracer&)     = delete;

    Tracer& operator=(Tracer&&)      = delete;
    Tracer& operator=(const Tracer&) = delete;

    ~Tracer() = default;

    const char* dump(const char*) noexcept { return ""; }

    void acquire(fifo_size, fifo_size,
                 sloc_type sloc = sloc_type::current()) noexcept
    { (void)sloc; }

    void release(fifo_size, fifo_size,
                 sloc_type sloc = sloc_type::current()) noexcept
    { (void)sloc; }
};

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__TRACER__H_
