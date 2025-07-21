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

/// @file         tests/VRTE_UT/stdmocks/ucm/vrte/processing_vrte/ucm/vrte/processing_vrte.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte

#ifndef UCM_AAP_PROCESSING_VRTE_H_
#define UCM_AAP_PROCESSING_VRTE_H_

#include "ucm/mock/sequence.h"

#include <memory>

#include "ucm/error.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/app/module.h"
#include "ucm/lib/app/module_task.h"
#include "ucm/lib/app/supp_module.h"
#include "ucm/lib/upd/transactions_manager.h"
#include "ucm/vrte/rte/sec/ara_crypto_includes.h"

/// @addtogroup bosch_vrte_ucm_vrte
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {

/// @brief Provision of runtime services for VRTE platform.
///

class ProcessingVRTE
    : public lib::app::SuppModule
    , virtual protected ucm::mock::Sequence
{
public:
    explicit ProcessingVRTE(ucm::lib::app::CoreContext& context,
                            ucm::lib::upd::TransactionsManager& tmanager)
        : lib::app::SuppModule(context, tmanager, "ucms-platform-rte", "", "",
                               "")
    {}

    ProcessingVRTE(ProcessingVRTE&&) noexcept   = delete;
    ProcessingVRTE& operator=(ProcessingVRTE&&) = delete;

    ProcessingVRTE(const ProcessingVRTE&)            = delete;
    ProcessingVRTE& operator=(const ProcessingVRTE&) = delete;

    virtual ~ProcessingVRTE() = default;

protected:
    bool setup_config_derived() noexcept override { return pop<bool>(); }
    bool parse_config_derived() noexcept override { return pop<bool>(); }
    bool setup_module_derived() noexcept override { return pop<bool>(); }
    bool startoff_module_derived() noexcept override { return pop<bool>(); }
    bool shutdown_module_derived() noexcept override { return pop<bool>(); }

private:
    bool setup_sys_service() noexcept { return pop<bool>(); }
    bool setup_log_service() noexcept { return pop<bool>(); }
    bool setup_com_service() noexcept { return pop<bool>(); }
    bool setup_stm_service() noexcept { return pop<bool>(); }
    bool setup_exm_service() noexcept { return pop<bool>(); }
    bool setup_arc_service() noexcept { return pop<bool>(); }
    bool setup_sec_service() noexcept { return pop<bool>(); }
    bool setup_dev_service(bool) noexcept { return pop<bool>(); }
};

}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE_H_
