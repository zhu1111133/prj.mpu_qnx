//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/service/ucm/lib/cfg/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__SERVICE__H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__SERVICE__H_

#include <mutex>
#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/error.h"
#include "ucm/lib/cfg/table.h"
#include "ucm/lib/cfg/parser.h"
#include "ucm/lib/app/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

class Service final : public app::Service, virtual protected ucm::mock::Sequence
{
    using Base = app::Service;

public:
    explicit Service() : app::Service("com::Service") {}

    Service(Service&&)                 = delete;
    Service(const Service&)            = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service()                         = default;

    Table& table() & noexcept { return pop<Table&>(); }

    const Table& table() const& noexcept { return pop<const Table&>(); }

    ucm::OldError parser_set(std::unique_ptr<Parser>&&) noexcept
    {
        return ucm::OldError{ErrorValue::kSuccess};
    }

protected:
    bool setup_nolock() noexcept override { return true; }
    bool startoff_nolock() noexcept override { return true; }
    bool shutdown_nolock() noexcept override { return true; }
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__SERVICE__H_
