//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/dbs/service/ucm/lib/dbs/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup  bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__SERVICE_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__SERVICE_H_

#include "ucm/lib/fun/string.h"
#include <memory>
#include <cstdint>

#include "ucm/mock/sequence.h"

#include "ucm/lib/cfg/service.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/dbs/database.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

class Service final : public app::Service, virtual protected ucm::mock::Sequence
{
public:
    explicit Service(cfg::Service&) : app::Service("dbs::Service") {}

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    Database& statedbs() noexcept { return pop<Database&>(); }

protected:
    bool setup_nolock() noexcept override { return pop<bool>(); }

    bool startoff_nolock() noexcept override { return pop<bool>(); }

    bool shutdown_nolock() noexcept override { return pop<bool>(); }
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__SERVICE_H_
