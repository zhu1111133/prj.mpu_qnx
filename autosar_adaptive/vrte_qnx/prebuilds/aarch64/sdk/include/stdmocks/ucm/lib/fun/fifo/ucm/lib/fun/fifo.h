//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fun/fifo/ucm/lib/fun/fifo.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__FIFO_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__FIFO_H_

#include <array>
#include "ucm/lib/fun/vector.h"
#include <type_traits>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

class FIFO final : virtual protected ucm::mock::Sequence
{
public:
    using value_type = std::size_t;

    explicit FIFO(value_type) noexcept {}

    explicit FIFO(value_type, value_type) noexcept {}

    FIFO(FIFO&&)      = default;
    FIFO(const FIFO&) = default;

    FIFO& operator=(FIFO&&)      = default;
    FIFO& operator=(const FIFO&) = default;

    ~FIFO() = default;

    value_type size() const noexcept { return pop<value_type>(); }

    value_type fill() const noexcept { return pop<value_type>(); }

    value_type rpos() const noexcept { return pop<value_type>(); }

    value_type wpos() const noexcept { return pop<value_type>(); }

    bool add() noexcept { return pop<bool>(); }

    bool del() noexcept { return pop<bool>(); }
};

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN__FIFO_H_
