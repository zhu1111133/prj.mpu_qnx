// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/vrte/processing_vrte.h
/// @brief
/// @copyright    Robert Bosch and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte

#ifndef UCM_AAP_PROCESSING_VRTE_H_
#define UCM_AAP_PROCESSING_VRTE_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include <gtest/gtest_prod.h>
#endif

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

class ProcessingVRTE : public lib::app::SuppModule
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_processing_vrte, setupConfigDerived_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setupLogService_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setupLogService_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupExmService_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setupExmService_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupStmService_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setupStmService_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupComService_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setupComService_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setupModuleDerived_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Failure1);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Failure2);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Failure3);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Failure4);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Failure5);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Failure6);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSysService_Failure7);
    FRIEND_TEST(Test_ucm_processing_vrte, setupModuleDerived_Success);
    FRIEND_TEST(Test_ucm_processing_vrte,
                setupModuleDerived_Success_without_STM_EXM);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSecService_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupSecService_Failure1);
    FRIEND_TEST(Test_ucm_processing_vrte, startoffModuleDerived_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, startoffNotifyDerived_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, shutdownNotifyDerived_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, shutdownModuleDerived_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, factoryProcessingVRTE_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, parse_config_derived_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, parse_config_derived_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_sys_service_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_arc_service_Success);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_arc_service_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupModuleDerived_Failure1);
    FRIEND_TEST(Test_ucm_processing_vrte, setupModuleDerived_Failure2);
    FRIEND_TEST(Test_ucm_processing_vrte, setupModuleDerived_Failure3);
    FRIEND_TEST(Test_ucm_processing_vrte, setupModuleDerived_Failure3b);
    FRIEND_TEST(Test_ucm_processing_vrte, setupModuleDerived_Failure4);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_config_derived_ok);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_exm_service_ok);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_exm_service_ko);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_stm_service_ok);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_stm_service_ko);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_stm_service_exception);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_com_service_ok);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_com_service_ko);
    FRIEND_TEST(Test_ucm_processing_vrte, setup_sys_service);
    FRIEND_TEST(Test_ucm_processing_vrte, setupDevService_Failure);
    FRIEND_TEST(Test_ucm_processing_vrte, setupDevService_Failure2);
#endif

public:
    explicit ProcessingVRTE(ucm::lib::app::CoreContext& context,
                            ucm::lib::upd::TransactionsManager& tmanager);

    ProcessingVRTE(ProcessingVRTE&&) noexcept   = delete;
    ProcessingVRTE& operator=(ProcessingVRTE&&) = delete;

    ProcessingVRTE(const ProcessingVRTE&)            = delete;
    ProcessingVRTE& operator=(const ProcessingVRTE&) = delete;

    virtual ~ProcessingVRTE() = default;

protected:
    bool setup_config_derived() noexcept override;
    bool parse_config_derived() noexcept override;
    bool setup_module_derived() noexcept override;
    bool startoff_module_derived() noexcept override;
    bool shutdown_module_derived() noexcept override;

private:
    std::shared_ptr<ara::core::InstanceSpecifier> sec_instance_{};
    std::shared_ptr<ara::core::InstanceSpecifier> key_instance_{};

    bool setup_dev_service(bool ipc_device_enable) noexcept;
    bool setup_sys_service() noexcept;
    bool setup_log_service() noexcept;
    bool setup_com_service() noexcept;
    bool setup_stm_service() noexcept;
    bool setup_exm_service() noexcept;
    bool setup_arc_service() noexcept;
    bool setup_sec_service() noexcept;
};

}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE_H_
