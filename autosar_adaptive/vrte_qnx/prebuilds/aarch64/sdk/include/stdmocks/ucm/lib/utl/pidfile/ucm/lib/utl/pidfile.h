//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/pidfile.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///

#ifndef UCM_AAP_LIBRARY_LIB_UTL_PIDFILE_H_
#define UCM_AAP_LIBRARY_LIB_UTL_PIDFILE_H_

#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

///
/// @brief RAI style pidfile
///
class PidFile : virtual protected ucm::mock::Sequence
{

public:
    // copy semantics
    PidFile(const PidFile&)            = delete;
    PidFile& operator=(const PidFile&) = delete;

    // move semantic
    PidFile(PidFile&&)            = delete;
    PidFile& operator=(PidFile&&) = delete;

    explicit PidFile(const char*) noexcept {}

    virtual ~PidFile() = default;

    bool lock() noexcept { return pop<bool>(); }
    void unlock() noexcept {}

    void closefd() noexcept {}
    void daemonize() noexcept {}
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_PIDFILE_H_
