//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/swc/db_init/ucm/lib/swc/db_init.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DB_INIT_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DB_INIT_H_

#include "ucm/lib/err/error.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class DBInit : virtual protected ucm::mock::Sequence
{
public:
    DBInit() noexcept {};

    DBInit(DBInit&&)      = delete;
    DBInit(DBInit const&) = delete;

    DBInit& operator=(DBInit&&)      = delete;
    DBInit& operator=(DBInit const&) = delete;

    virtual ~DBInit() = default;

    virtual lib::err::Error setup() noexcept { return pop<lib::err::Error>(); }
};

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DB_INIT_H_
