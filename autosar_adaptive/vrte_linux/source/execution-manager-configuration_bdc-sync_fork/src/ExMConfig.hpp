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
#include "SecurityPolicy.hpp"

namespace exm {
namespace ldr {

/// @brief realization of interface between LDR and ExMConfig
///
/// This class is used to provide the configuration necessary for ExM
/// The configuration is provided by projects
/// Here its only an empty configuration so that exmd can link to it during build
class ExMConfig: public ILoaderControl
{
public:
    virtual ~ExMConfig() {}
    ExMConfig() {}

    /// @brief loads ExM configuration
    /// @param[in] reg = reference to realization of interface ILoaderRegistrar
    /// @return StdReturnType
    /// @retval OK = loading success
    /// @retval GENERAL_ERROR = loading failed
    StdReturnType start(ILoaderRegistrar& reg);

    /// @brief Function to join
    /// @return StdReturnType
    StdReturnType join();

    /// @brief Function to join
    /// @return StdReturnType
    StdReturnType cancel();


    /// @brief Get the scheduling policy and priority
    /// @param[in] sch_policy = reference to the scheduling policy
    /// @param[in] sch_param = reference to the scheduling priority
    /// @return StdReturnType
    /// @retval OK = cancelling success
    /// @retval NOT_APPLICABLE = Don't change the scheduling
    /// @retval GENERAL_ERROR = Getting the scheduling policy and priority failed
    StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param)
    {
        #ifdef __linux__
            // Scheduling policy of the EM
            sch_policy = SCHED_RR;
            // Priority of the EM
            sch_param.sched_priority = 1;
            // Don't change the scheduling parameters for the EM
            return StdReturnType::OK;
        #else   //__QNX___
            // Scheduling policy of the EM
            (void) sch_policy;
            // Priority of the EM
            (void) sch_param;
            // Don't change the scheduling parameters for the EM
            return StdReturnType::NOT_APPLICABLE;
	#endif
    };

    /// @brief Get a pointer to the utils::ISecurityPolicy interface realization.
    /// @return Interface realization. It may be a nullptr if it is not available.
    utils::ISecurityPolicy* getISecurityPolicy() { return &securityPolicy; }

private:
    utils::clSecurityPolicy securityPolicy;
};

} /* namespace */
} /* namespace */

#endif /* header include protection */
