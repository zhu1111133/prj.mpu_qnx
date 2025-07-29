//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/fun/lifo/ucm/lib/fun/lifo.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fun

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__LIFO_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__LIFO_H_

#include <cstddef>
#include <cstdint>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

class LIFO final : virtual protected ucm::mock::Sequence
{
public:
    using value_type = std::size_t;

    explicit LIFO(std::size_t) noexcept {}

    explicit LIFO(std::size_t, std::size_t) noexcept {}

    LIFO(LIFO&&) noexcept      = default;
    LIFO(const LIFO&) noexcept = default;

    LIFO& operator=(LIFO&&) noexcept      = default;
    LIFO& operator=(const LIFO&) noexcept = default;

    ~LIFO() = default;

    std::size_t size() const noexcept { return pop<std::size_t>(); }
    std::size_t fill() const noexcept { return pop<std::size_t>(); }
    std::size_t rpos() const noexcept { return pop<std::size_t>(); }
    std::size_t wpos() const noexcept { return pop<std::size_t>(); }

    bool add() noexcept { return pop<bool>(); }
    bool del() noexcept { return pop<bool>(); }
};

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__LIFO_H_
