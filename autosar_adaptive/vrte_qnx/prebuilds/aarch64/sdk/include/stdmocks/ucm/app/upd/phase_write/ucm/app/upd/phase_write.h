//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocs/ucm/app/upd/phase_write/ucm/app/upd/phase_write.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_upd

#ifndef UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_WRITE_H_
#define UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_WRITE_H_


#include "ucm/lib/upd/phase.h"
#include "ucm/lib/dev/posix.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

class PhaseWrite : public lib::upd::Phase, virtual protected ucm::mock::Sequence
{
public:
    explicit PhaseWrite(lib::fun::string&& name, lib::upd::UpdateContext& uctx)
        : lib::upd::Phase(std::move(name), uctx), target_{uctx}
    {}

    PhaseWrite(PhaseWrite&&)      = delete;
    PhaseWrite(PhaseWrite const&) = delete;

    PhaseWrite& operator=(PhaseWrite&&)      = delete;
    PhaseWrite& operator=(PhaseWrite const&) = delete;

    ~PhaseWrite() = default;

    ara_error_type setup() noexcept override { return pop<ara_error_type>(); }

    ara_error_type verify() noexcept override { return pop<ara_error_type>(); }

    ara_error_type perform() noexcept override { return pop<ara_error_type>(); }

    ara_error_type after_failure() noexcept override
    {
        return pop<ara_error_type>();
    }

    ara_error_type after_success() noexcept override
    {
        return pop<ara_error_type>();
    }

    ara_error_type update() noexcept override { return pop<ara_error_type>(); }

    ara_error_type verify_id(id_type) noexcept { return pop<ara_error_type>(); }

protected:
    UpdateTarget target_;
    bool streaming_{};

    ara_error_type
    setup_ppl_task_save(const ucm::lib::fun::string&, off_t, off_t) noexcept
    {
        return pop<ara_error_type>();
    }
    ara_error_type
    setup_ppl_task_save(std::unique_ptr<lib::dev::Posix>&&, off_t,
                                    off_t) noexcept
    {
        return pop<ara_error_type>();
    }

    ara_error_type setup_target() noexcept { return pop<ara_error_type>(); }
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_WRITE_H_
