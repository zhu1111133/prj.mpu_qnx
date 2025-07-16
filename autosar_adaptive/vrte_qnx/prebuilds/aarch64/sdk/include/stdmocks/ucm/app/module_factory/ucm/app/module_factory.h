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

/// @file         VRTE_UT/stdmocks/ucm/app/module_factory/ucm/app/module_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP__MODULE_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_APP__MODULE_FACTORY_H_

#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/app/modreg.h"
#include "ucm/lib/app/module_factory.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/app/supp_module_impl.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {

class ModuleFactory final : public lib::app::ModuleFactory,
                            virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app__ModuleFactory, CTor);
#endif

public:
    explicit ModuleFactory()                       = default;

    ModuleFactory(ModuleFactory&&)                 = default;
    ModuleFactory(ModuleFactory const&)            = default;

    ModuleFactory& operator=(ModuleFactory&&)      = default;
    ModuleFactory& operator=(ModuleFactory const&) = default;

    ~ModuleFactory()                               = default;

    std::unique_ptr<lib::app::Module> create(lib::app::CoreContext&,
                             lib::upd::TransactionsManager&) override
    {
        return pop<std::unique_ptr<lib::app::Module>>();
    }
};

}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP__MODULE_FACTORY_H_
