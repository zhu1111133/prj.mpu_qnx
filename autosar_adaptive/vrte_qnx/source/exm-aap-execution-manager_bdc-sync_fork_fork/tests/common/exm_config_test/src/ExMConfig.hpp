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
/// @brief  dummy configuration used for test build
//====================================================================================

#ifndef _LDR_EXMCONFIG_HPP_
#define _LDR_EXMCONFIG_HPP_

#include "ldr/ILoaderControl.hpp"

namespace exm
{
namespace ldr
{

/// @brief realization of interface between LDR and ExMConfig
///
/// This class is used to provide the configuration necessary for ExM
/// The configuration is provided by projects
/// Here its only an empty configuration so that exmd can link to it during test build
/// Its kept in test\common folder so that all tests can re-use it
class ExMConfig : public ILoaderControl
{
public:
    ~ExMConfig() override {}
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

    StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) override;

    utils::ISecurityPolicy* getISecurityPolicy() override
    {
        return nullptr;
    }
};

} // namespace ldr
} // namespace exm

#endif /* header include protection */
