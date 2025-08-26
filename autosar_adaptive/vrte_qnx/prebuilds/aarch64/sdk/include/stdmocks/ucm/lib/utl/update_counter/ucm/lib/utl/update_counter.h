//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/update_counter.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__UPDATE_COUNTER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__UPDATE_COUNTER_H_

#include "ucm/lib/types.h"
#include "ucm/lib/utl/observer_subject.h"
#include "ucm/lib/utl/counter_pair.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class UpdateCounter final : virtual protected ucm::mock::Sequence
{

public:
    using CounterPair = utl::CounterPair<usize_type>;
    explicit UpdateCounter(usize_type max_items_ini, usize_type max_bytes_ini,
                           usize_type max_blocks_ini) noexcept
        : count_observer_{max_items_ini, max_bytes_ini, max_blocks_ini}
    {}

    UpdateCounter(UpdateCounter&&)      = delete;
    UpdateCounter(UpdateCounter const&) = delete;

    UpdateCounter& operator=(UpdateCounter&&)      = delete;
    UpdateCounter& operator=(UpdateCounter const&) = delete;

    ~UpdateCounter() = default;

    // void init(usize_type max_items_ini, usize_type max_bytes_ini,
    //                         usize_type max_blocks_ini) noexcept;

    bool update_addmax(std::size_t, std::size_t, std::size_t) noexcept
    {
        return pop<bool>();
    }

    bool update_addcurr(std::size_t, std::size_t, std::size_t) noexcept
    {
        return pop<bool>();
    }

    bool update_setmax(std::size_t, std::size_t, std::size_t) noexcept
    {
        return pop<bool>();
    }

    bool update_setcurr(std::size_t, std::size_t, std::size_t) noexcept
    {
        return pop<bool>();
    }

    unsigned progress_bytes() noexcept { return pop<unsigned>(); }

    std::tuple<std::size_t, std::size_t, std::size_t>
    current_counter_all() noexcept
    {
        return pop<std::tuple<std::size_t, std::size_t, std::size_t>>();
    }

    std::tuple<std::size_t, std::size_t, std::size_t> max_counter_all() noexcept
    {
        return pop<std::tuple<std::size_t, std::size_t, std::size_t>>();
    }

    const utl::ObserverSubject<CounterPair>& getobserver() const noexcept
    {
        return pop<const utl::ObserverSubject<CounterPair>&>();
    }

    void
    log_values(const fun::string&,
               bool condition __attribute__((unused)) = true) const noexcept
    {}

    bool check_start() const noexcept { return pop<bool>(); }

    bool update_setmax_blocks(std::size_t) noexcept { return pop<bool>(); }

private:
    utl::ObserverSubject<utl::CounterPair<usize_type>> count_observer_;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__UPDATE_COUNTER_H_
