// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/swc/factory.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_swc

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SWC__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_SWC__FACTORY_H_

#include <array>
#include "ucm/lib/fun/vector.h"
#include <memory>

#include "ucm/lib/swc/dbfsops.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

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
    virtual void dbfsops_init()             = 0;
};

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_SWC__FACTORY_H_
