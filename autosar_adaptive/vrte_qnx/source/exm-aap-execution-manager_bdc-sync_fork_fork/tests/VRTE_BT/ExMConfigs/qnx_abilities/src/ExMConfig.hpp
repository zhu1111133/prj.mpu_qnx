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
/// @file   MyLoader.hpp
/// @brief  Definition of class MyLoader
//====================================================================================

#ifndef _LDR_MYLOADER_HPP_
#define _LDR_MYLOADER_HPP_

#include "ldr/ILoaderControl.hpp"
#include "SecurityPolicy.hpp"

namespace exm
{
namespace ldr
{

class MyLoader : public ILoaderControl
{
public:
    virtual ~MyLoader() {}
    MyLoader() {}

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
    utils::ISecurityPolicy* getISecurityPolicy() override
    {
        return &secPolicy;
    }

private:
    utils::clSecurityPolicy secPolicy;
};

} // namespace ldr
} // namespace exm

#endif /* header include protection */
