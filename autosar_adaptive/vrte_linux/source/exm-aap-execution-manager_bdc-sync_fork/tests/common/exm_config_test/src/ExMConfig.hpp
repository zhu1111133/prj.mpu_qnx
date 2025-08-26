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
/// @brief  dummy configuration used for test build
//=============================================================================

#ifndef _LDR_EXMCONFIG_HPP_
#define _LDR_EXMCONFIG_HPP_

#include "ldr/ILoaderControl.hpp"

namespace exm {
namespace ldr {

/// @brief realization of interface between LDR and ExMConfig
///
/// This class is used to provide the configuration necessary for ExM
/// The configuration is provided by projects
/// Here its only an empty configuration so that exmd can link to it during test build
/// Its kept in test\common folder so that all tests can re-use it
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

    StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) override;

    utils::ISecurityPolicy* getISecurityPolicy() override { return nullptr; }
};

} /* namespace */
} /* namespace */

#endif /* header include protection */
