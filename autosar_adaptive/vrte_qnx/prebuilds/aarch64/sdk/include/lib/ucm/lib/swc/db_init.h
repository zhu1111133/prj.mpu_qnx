//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db_init.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DB_INIT_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DB_INIT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_lib_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

/// @class DBInit
/// @ingroup bosch_vrte_ucm_lib_swc
/// @brief Provide default implementation of DBInit.
///

class DBInit
{
#if defined(UCMS_GTEST_SOURCES)
#endif

public:
    DBInit() noexcept = default;

    DBInit(DBInit&&)      = delete;
    DBInit(DBInit const&) = delete;

    DBInit& operator=(DBInit&&)      = delete;
    DBInit& operator=(DBInit const&) = delete;

    virtual ~DBInit() = default;

    /// @brief SwC database initalization method
    /// @return error in case of failure
    virtual lib::err::Error setup() noexcept;
};

inline lib::err::Error DBInit::setup() noexcept
{
    return lib::err::Error(lib::err::UCMCode::kSuccess);
}

/// @}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DB_INIT_H_
