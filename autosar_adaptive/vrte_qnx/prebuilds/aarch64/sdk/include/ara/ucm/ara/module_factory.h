// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/ara/module_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_ARA__MODULE_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_ARA__MODULE_FACTORY_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/modreg.h"
#include "ucm/lib/app/module_factory.h"
#include "ucm/lib/app/core_context.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {

class ModuleFactory final : public ucm::lib::app::ModuleFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_ara__ModuleFactory, CTor);
#endif

public:
    explicit ModuleFactory()                       = default;

    ModuleFactory(ModuleFactory&&)                 = default;
    ModuleFactory(ModuleFactory const&)            = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    ModuleFactory& operator=(ModuleFactory&&)      = default;
    ModuleFactory& operator=(ModuleFactory const&) = default;

    ~ModuleFactory()                               = default;


    std::unique_ptr<ucm::lib::app::Module>
    create(ucm::lib::app::CoreContext& context,
           ucm::lib::upd::TransactionsManager& tmanager) override;
};

}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_ARA__MODULE_FACTORY_H_
