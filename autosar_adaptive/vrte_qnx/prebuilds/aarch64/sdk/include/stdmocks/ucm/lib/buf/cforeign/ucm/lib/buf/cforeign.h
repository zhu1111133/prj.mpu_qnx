//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/buf/cforeign.h
/// @brief        Constant foreign memory pointer implementation of the flexible
///               buffer model.
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_buf

#ifndef UCM_AAP_LIBRARY__UCM_LIB_BUF__CFOREIGN_H_
#define UCM_AAP_LIBRARY__UCM_LIB_BUF__CFOREIGN_H_

#include <array>
#include <cassert>
#include <type_traits>

#include "ucm/lib/buf/view.h"
#include "ucm/lib/buf/model.h"
#include "ucm/lib/buf/ro_view.h"
#include "ucm/lib/buf/cforeign.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace buf {

class CForeign final : public Model, virtual protected ucm::mock::Sequence
{
public:
    explicit CForeign(const void*, std::size_t, std::size_t)
    {}

    CForeign(CForeign&&)                 = default;
    CForeign(CForeign const&)            = delete;

    CForeign& operator=(CForeign&&)      = default;
    CForeign& operator=(CForeign const&) = delete;

    ~CForeign()                          = default;

    void reset() noexcept override {}

    void clear() noexcept override {}

    bool resize(std::size_t) noexcept override { return pop<bool>(); }

    std::size_t memsize() const noexcept override { return pop<std::size_t>(); }

    std::size_t cursize() const noexcept override { return pop<std::size_t>(); }

    std::size_t nbviews() const noexcept override { return pop<std::size_t>(); }

    std::size_t nblocks() const noexcept override { return pop<std::size_t>(); }

    iterator end() noexcept override { return pop<iterator>(); }

    iterator begin() noexcept override { return pop<iterator>(); }

    const_iterator end() const noexcept override
    {
        return pop<const_iterator>();
    }

    const_iterator begin() const noexcept override
    {
        return pop<const_iterator>();
    }

    const_iterator cend() const noexcept override { return end(); }

    const_iterator cbegin() const noexcept override { return begin(); }

    View* view(const iterator&) noexcept override
    {
        return pop<View*>();
    }

    View* view(memory_offset) noexcept override
    {
        return pop<View*>();
    }


};


}  // namespace buf
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_BUF__CFOREIGN_H_