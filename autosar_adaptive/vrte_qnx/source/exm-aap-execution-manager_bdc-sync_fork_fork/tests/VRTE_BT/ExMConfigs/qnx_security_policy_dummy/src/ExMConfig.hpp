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
/// @brief  dummy configuration used during build
//====================================================================================

#ifndef _LDR_EXMCONFIG_HPP_
#define _LDR_EXMCONFIG_HPP_

#include "ldr/ILoaderControl.hpp"
#include "SecurityPolicy.hpp"

namespace exm
{
namespace ldr
{

/// @brief realization of interface between LDR and ExMConfig
///
/// This class is used to provide the configuration necessary for ExM
/// The configuration is provided by projects
/// Here its only an empty configuration so that exmd can link to it during build
class ExMConfig : public ILoaderControl
{
public:
    ~ExMConfig() override {} // Not covered: Only the deleting destructor is not covered. We don't use the heap.
    ExMConfig() : ILoaderControl() {}

    // rule of five
    ExMConfig(const ExMConfig&) = delete;
    ExMConfig(ExMConfig&&) = delete;
    ExMConfig& operator=(const ExMConfig&) = delete;
    ExMConfig& operator=(ExMConfig&&) = delete;

    /// @brief loads ExM configuration
    /// @param[in] reg = reference to realization of interface ILoaderRegistrar
    /// @return StdReturnType
    /// @retval OK = loading success
    /// @retval GENERAL_ERROR = loading failed
    StdReturnType start(ILoaderRegistrar& reg) override;

    /// @brief Function to join
    /// @return StdReturnType
    virtual StdReturnType join() override;

    /// @brief Function to join
    /// @return StdReturnType
    virtual StdReturnType cancel() override;

    /// @brief Get the scheduling policy and priority
    /// @param[in] sch_policy = reference to the scheduling policy
    /// @param[in] sch_param = reference to the scheduling priority
    /// @return StdReturnType
    /// @retval OK = cancelling success
    /// @retval NOT_APPLICABLE = Don't change the scheduling
    /// @retval GENERAL_ERROR = Getting the scheduling policy and priority failed
    virtual StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) override;

    /// @brief Get a pointer to the utils::ISecurityPolicy interface realization.
    /// @return Interface realization. It may be a nullptr if it is not available.
    virtual utils::ISecurityPolicy* getISecurityPolicy() override;

private:
    utils::clSecurityPolicy_qt_dummy secPolicy;
};

} // namespace ldr
} // namespace exm

#endif /* header include protection */
