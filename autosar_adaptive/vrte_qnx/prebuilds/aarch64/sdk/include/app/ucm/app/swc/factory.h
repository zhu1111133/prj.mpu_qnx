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

/// @file         ucm/app/swc/factory.cpp
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_SWC__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_APP_SWC__FACTORY_H_

#include "ucm/lib/swc/factory.h"
#include "ucm/lib/swc/dbfsops.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace swc {

class Factory final : public lib::swc::Factory
{
public:
    explicit Factory() = default;

    Factory(Factory&&)      = delete;
    Factory(Factory const&) = delete;

    Factory& operator=(Factory&&)      = delete;
    Factory& operator=(Factory const&) = delete;

    ~Factory() = default;

    lib::swc::DBFSOps& get_dbfsops() noexcept override;
    void dbfsops_init() override;

private:
    std::unique_ptr<lib::swc::DBFSOps> dbfsop_{};
};

}  // namespace swc
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_SWC__FACTORY_H_
