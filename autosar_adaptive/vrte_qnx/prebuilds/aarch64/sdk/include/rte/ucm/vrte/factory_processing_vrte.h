// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/vrte/factory_processing_vrte.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Rocco Lamberto
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte

#ifndef UCM_AAP_FACTORY_PROCESSING_VRTE_H_
#define UCM_AAP_FACTORY_PROCESSING_VRTE_H_

#if defined(UCMS_GTEST_SOURCES)
#include <gtest/gtest_prod.h>
#endif

#include <memory>
#include "ucm/lib/fun/string.h"

#include "ucm/lib/app/module.h"
#include "ucm/lib/app/modreg.h"

/// @addtogroup bosch_vrte_ucm_vrte
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {

/// @brief Provision of runtime services for VRTE platform.
///
class FactoryProcessingVRTE : public ucm::lib::app::ModuleFactory
{
public:
    FactoryProcessingVRTE() = default;

    FactoryProcessingVRTE(FactoryProcessingVRTE&&) noexcept = default;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    FactoryProcessingVRTE& operator=(FactoryProcessingVRTE&&) = default;

    FactoryProcessingVRTE(const FactoryProcessingVRTE&) = default;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    FactoryProcessingVRTE& operator=(const FactoryProcessingVRTE&) = default;

    virtual ~FactoryProcessingVRTE() = default;

    std::unique_ptr<lib::app::Module>
    create(ucm::lib::app::CoreContext& context,
           ucm::lib::upd::TransactionsManager& tmanager) override;
};

}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_FACTORY_PROCESSING_VRTE_H_
