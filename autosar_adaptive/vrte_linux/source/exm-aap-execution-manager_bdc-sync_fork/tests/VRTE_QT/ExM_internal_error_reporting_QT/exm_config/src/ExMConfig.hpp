//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ExMConfig.hpp
/// @brief  Definition of class ExMConfig
//=============================================================================

#ifndef _LDR_EXMCONFIG_HPP_
#define _LDR_EXMCONFIG_HPP_

#include "ldr/ILoaderControl.hpp"

extern id_t App_EnterTimeout_id;
extern id_t App_ExitTimeout_id;
extern id_t App_ChangeToRunningError_id;
extern id_t App_ChangeToTerminatingError_id;
extern id_t App_UnexpectedTermination_id;

namespace exm {
namespace ldr {

class ExMConfig: public ILoaderControl {
public:
    ~ExMConfig() override { }
    ExMConfig() {}

    // rule of five
    ExMConfig(const ExMConfig&) = delete;
    ExMConfig(ExMConfig&&) = delete;
    ExMConfig& operator=(const ExMConfig&) = delete;
    ExMConfig& operator=(ExMConfig&&) = delete;

    /// @brief loads ExM configuration
    /// @param[in] reg = reference to realization of interface ILoaderRegistrar
    /// @param[out] NA
    /// @retval OK = loading success
    /// @retval GENERAL_ERROR = loading failed
    StdReturnType start(ILoaderRegistrar& reg) override;

    StdReturnType join() override;
    StdReturnType cancel() override;

    /// @brief Get the scheduling policy and priority
    /// @param[in] sch_policy = reference to the scheduling policy
    /// @param[in] sch_param = reference to the scheduling priority
    /// @return StdReturnType
    /// @retval OK = cancelling success
    /// @retval NOT_APPLICABLE = Don't change the scheduling
    /// @retval GENERAL_ERROR = Getting the scheduling policy and priority failed
    StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) override;
    utils::ISecurityPolicy* getISecurityPolicy() override { return nullptr; }
};

} /* namespace */
} /* namespace */

#endif /* header include protection */
