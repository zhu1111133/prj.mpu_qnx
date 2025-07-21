//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/app/upd/group_phase/ucm/app/upd/group_phase.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_APP_UPD__GROUP_PHASE_H_
#define UCMS_PLATFORM__UCM_APP_UPD__GROUP_PHASE_H_

#include <memory>
#include <utility>

#include "ucm/mock/sequence.h"

#include "ucm/lib/upd/group_phase.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

class GroupPhase : public lib::upd::GroupPhase
                 , virtual protected ucm::mock::Sequence
{
    using Base = lib::upd::GroupPhase;

public:
    explicit GroupPhase(lib::fun::string_view name) noexcept
        : ucm::lib::upd::GroupPhase{name}
    {}

    GroupPhase(GroupPhase&&)      = delete;
    GroupPhase(GroupPhase const&) = delete;

    GroupPhase& operator=(GroupPhase&&)      = delete;
    GroupPhase& operator=(GroupPhase const&) = delete;

    ~GroupPhase() = default;

protected:

    lib::err::Error setup_impl() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error  verify_impl() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error perform_impl() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error on_setup_failure() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error on_setup_success() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error on_verify_failure() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error on_verify_success() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error on_perform_failure() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error on_perform_success() noexcept override
    { return pop<lib::err::Error>(); }
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_APP_UPD__GROUP_PHASE_H_
