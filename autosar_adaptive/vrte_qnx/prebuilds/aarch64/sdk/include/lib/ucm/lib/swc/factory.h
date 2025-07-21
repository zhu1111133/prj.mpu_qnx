//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/swc/factory.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_swc

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SWC__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_SWC__FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/dbfsops.h"

/// @addtogroup bosch_vrte_ucm_lib_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

/// @class Factory factory.h ucm/lib/swc/factory.h
/// @ingroup bosch_vrte_ucm_lib_swc
/// @brief Factory for dbfsops object.
///
class Factory
{
public:
    explicit Factory() = default;

    Factory(Factory&&)      = delete;
    Factory(Factory const&) = delete;

    Factory& operator=(Factory&&)      = delete;
    Factory& operator=(Factory const&) = delete;

    virtual ~Factory() = default;

    virtual DBFSOps& get_dbfsops() noexcept = 0;
    virtual void dbfsops_init() = 0;

};


}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_SWC__FACTORY_H_
