//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocs/ucm/lib/upd/phase/ucm/lib/upd/phase.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_H_

#include <mutex>
#include <memory>
#include <utility>

#include "ucm/lib/types.h"
#include "ucm/lib/utl/clock_pair.h"
#include "ucm/lib/utl/object_locker.h"

#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class Phase : public utl::ObjectLocker, virtual protected ucm::mock::Sequence
{
public:
    using Device = fun::string;

    virtual ~Phase() = default;

    const fun::string& name() const noexcept;

    const fun::string& logname() const noexcept;

    virtual ara_error_type setup() noexcept { return pop<ara_error_type>(); }

    virtual ara_error_type verify() noexcept { return pop<ara_error_type>(); }

    virtual ara_error_type perform() noexcept { return pop<ara_error_type>(); }

    virtual ara_error_type update() noexcept { return pop<ara_error_type>(); }

    virtual ara_error_type cancel() noexcept { return pop<ara_error_type>(); }

    virtual ara_error_type after_failure() noexcept
    {
        return pop<ara_error_type>();
    }

    /// @brief Executed after the worker method succeeds.
    ///
    virtual ara_error_type after_success() noexcept
    {
        return pop<ara_error_type>();
    }

    /// @brief Executed after the worker method succeeds.
    ///
    std::pair<bool, bool> reset_request() const noexcept
    {
        return pop<std::pair<bool, bool>>();
    }

    /// @brief Executed after the worker method succeeds.
    ///
    void reset_request(std::pair<bool, bool>) noexcept {}

private:
    fun::string name_;
    fun::string logname_;
    std::pair<bool, bool> reset_req_{false, false};

protected:
    UpdateContext& ucontext_;
    utl::ClockPair<timestamp_clock> clock_{};

    explicit Phase(fun::string&& name, UpdateContext& uctx)
        : name_{std::move(name)}, logname_{name_}, ucontext_{uctx}
    {}

    Phase(Phase&&)      = delete;
    Phase(Phase const&) = delete;

    Phase& operator=(Phase&&)      = delete;
    Phase& operator=(Phase const&) = delete;
};

inline const fun::string& Phase::name() const noexcept
{
    return name_;
}

inline const fun::string& Phase::logname() const noexcept
{
    return logname_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_H_
