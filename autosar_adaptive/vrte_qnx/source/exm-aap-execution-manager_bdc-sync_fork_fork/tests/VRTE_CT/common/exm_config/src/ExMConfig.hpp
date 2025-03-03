//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   ExMConfig.hpp
/// @brief  Declaration of dummy ExMConfig class used for LDR_EM_CT
//====================================================================================

#ifndef _LDR_EXMCONFIG_HPP_
#define _LDR_EXMCONFIG_HPP_

#include "ldr/ILoaderControl.hpp"

namespace exm
{
namespace ldr
{

/// @brief Realization of interface between LDR and ExMConfig
///
/// This class is used to provide the configuration necessary for ExM
/// The configuration is provided by projects
/// This configuration is used for LDR_EM_CT
class ExMConfig : public ILoaderControl
{
public:
    ~ExMConfig() override = default;
    ExMConfig() noexcept : ILoaderControl() {}

    ExMConfig(const ExMConfig&) = delete;
    ExMConfig(ExMConfig&&) = delete;
    ExMConfig& operator=(const ExMConfig&) = delete;
    ExMConfig& operator=(ExMConfig&&) = delete;

    /// @brief Loads ExM configuration
    /// @param[in] reg = reference to realization of interface ILoaderRegistrar
    /// @return StdReturnType - always OK for this dummy configuration
    StdReturnType start(ILoaderRegistrar& reg) override;

    /// @brief Function to join
    /// @return StdReturnType - always OK for this dummy configuration
    StdReturnType join() override;

    /// @brief Function to join
    /// @return StdReturnType - always OK for this dummy configuration
    StdReturnType cancel() override;

    /// @brief Get the scheduling policy and priority
    /// @param[in] sch_policy = reference to the scheduling policy
    /// @param[in] sch_param = reference to the scheduling priority
    /// @return StdReturnType - always OK for this dummy configuration
    StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) override;

    /// @brief Get a pointer to the utils::ISecurityPolicy interface realization.
    /// @return Interface realization - always nullptr for this dummy configuration
    utils::ISecurityPolicy* getISecurityPolicy() override;
};

} // namespace ldr
} // namespace exm

#endif // _LDR_EXMCONFIG_HPP_
