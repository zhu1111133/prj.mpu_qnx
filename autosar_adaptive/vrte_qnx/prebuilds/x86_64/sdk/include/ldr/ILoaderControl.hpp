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
/// @file   ILoaderControl.hpp
/// @brief  Definition of class ILoaderControl
//====================================================================================

#ifndef _ILOADERCONTROL_HPP_
#define _ILOADERCONTROL_HPP_

#include "ldr/ILoaderRegistrar.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/ISecurityPolicy.hpp"

namespace exm
{
namespace ldr
{

/// @brief interface between LDR and ExMConfig
///
/// This interface is called by LDR component to load the configuration of ExM
/// Abstract class used to define the Execution Management loader control interface.
///
/// Abstract class used to define the Execution Management loader control interface.
/// During integration a sub-class is defined that implements the abstract (pure virtual) methods in the loader interface.
/// An instance of the subclass must then be instantiated to define platform and user application initialization.
class ILoaderControl
{
public:
    /// @brief destructor
    virtual ~ILoaderControl() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief start the registration of processes
    /// @details Load Execution Management configuration – this method performs the initialization and
    ///          registration of an InstanceIf object for each Adaptive Application instance. Defined values are:
    ///          The method is passed parameter reg which is the instance of the Execution Management registration
    ///          interface ILoaderRegistrar to be used for registration.
    /// @param[in] reg = reference to realization of interface ILoaderRegistrar
    /// @return StdReturnType
    /// @retval OK = loading success
    /// @retval GENERAL_ERROR = loading failed
    virtual StdReturnType start(ILoaderRegistrar& reg) = 0;

    /// @brief join function
    /// @details This method is reserved for future use however it must be implemented by the sub-class of ILoaderControl
    /// @return StdReturnType
    /// @retval OK = joining success
    /// @retval GENERAL_ERROR = joining failed
    virtual StdReturnType join() = 0;

    /// @brief cancel function
    /// @details This method is reserved for future use however it must be implemented by the sub-class of ILoaderControl
    /// @return StdReturnType
    /// @retval OK = cancelling success
    /// @retval GENERAL_ERROR = cancelling failed
    virtual StdReturnType cancel() = 0;

    /// @brief Get the scheduling policy and priority
    /// @param[in] sch_policy = reference to the scheduling policy
    /// @param[in] sch_param = reference to the scheduling priority
    /// @return StdReturnType
    /// @retval OK = cancelling success
    /// @retval NOT_APPLICABLE = Don't change the scheduling
    /// @retval GENERAL_ERROR = Getting the scheduling policy and priority failed
    virtual StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) = 0;

    /// @brief Get a pointer to the utils::ISecurityPolicy interface realization.
    /// @return Interface realization. It may be a nullptr if it is not available.
    virtual utils::ISecurityPolicy* getISecurityPolicy() = 0;
};

} // namespace ldr
} // namespace exm

#endif /* header include protection */
