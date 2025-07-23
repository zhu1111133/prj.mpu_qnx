//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/app/swc/db_init/ucm/app/swc/db_init.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_APP_UCM_APP_SWC__DB_INIT_H_
#define UCM_AAP_LIBRARY_APP_UCM_APP_SWC__DB_INIT_H_

#include "ucm/lib/swc/db_init.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/swc/db/service.h"
#include "ucm/lib/pkg/mnf/service.h"

#include "ucm/lib/err/error.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace swc {

class DBInit final : public lib::swc::DBInit, virtual protected ucm::mock::Sequence
{
public:
    explicit DBInit(lib::cfg::Service&, lib::swc::db::Service&,
                    lib::pkg::mnf::Service&) noexcept {};

    DBInit(DBInit&&)      = delete;
    DBInit(DBInit const&) = delete;

    DBInit& operator=(DBInit&&)      = delete;
    DBInit& operator=(DBInit const&) = delete;

    ~DBInit() = default;

    lib::err::Error setup() noexcept override { return pop<lib::err::Error>(); }
};

}  // namespace swc
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_APP_UCM_APP_SWC__DB_INIT_H_
