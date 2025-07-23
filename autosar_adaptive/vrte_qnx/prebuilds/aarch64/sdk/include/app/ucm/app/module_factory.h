//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/module_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP__MODULE_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_APP__MODULE_FACTORY_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/modreg.h"
#include "ucm/lib/app/module_factory.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/app/supp_module_impl.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {

class ModuleFactory final : public lib::app::ModuleFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app__ModuleFactory, CTor);
#endif

public:
    explicit ModuleFactory()                       = default;

    ModuleFactory(ModuleFactory&&)                 = default;
    ModuleFactory(ModuleFactory const&)            = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    ModuleFactory& operator=(ModuleFactory&&)      = default;
    ModuleFactory& operator=(ModuleFactory const&) = default;

    ~ModuleFactory()                               = default;

    std::unique_ptr<lib::app::Module> create(lib::app::CoreContext& context,
                             lib::upd::TransactionsManager& tmanager) override;
};

}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP__MODULE_FACTORY_H_
