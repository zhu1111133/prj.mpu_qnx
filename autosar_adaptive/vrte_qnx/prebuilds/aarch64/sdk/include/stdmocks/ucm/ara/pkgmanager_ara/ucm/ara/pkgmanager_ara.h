//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/ara/pkgmanager_ara.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_H_
#define UCM_AAP_PKGMANAGER_ARA_H_

#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/app/module.h"
#include "ucm/lib/app/supp_module.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {

class PkgmanagerARA : public ucm::lib::app::SuppModule
                    , virtual protected ucm::mock::Sequence
{
public:
    explicit PkgmanagerARA(ucm::lib::app::CoreContext& context,
                           ucm::lib::upd::TransactionsManager& tmanager)
        : ucm::lib::app::SuppModule(context, tmanager, "", "", "", "")
    {}

    PkgmanagerARA(PkgmanagerARA&&) = delete;

    PkgmanagerARA& operator=(PkgmanagerARA&&)      = delete;

    PkgmanagerARA(const PkgmanagerARA&)            = delete;

    PkgmanagerARA& operator=(const PkgmanagerARA&) = delete;

    virtual ~PkgmanagerARA()                       = default;

protected:
    bool setup_config_derived() noexcept override
    { return pop<bool>(); }

    bool parse_config_derived() noexcept override
    { return pop<bool>(); }

    bool setup_module_derived() noexcept override
    { return pop<bool>(); }

    bool startoff_module_derived() noexcept override
    { return pop<bool>(); }

    bool shutdown_module_derived() noexcept override
    { return pop<bool>(); }
};

}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PKGMANAGER_ARA_H_
