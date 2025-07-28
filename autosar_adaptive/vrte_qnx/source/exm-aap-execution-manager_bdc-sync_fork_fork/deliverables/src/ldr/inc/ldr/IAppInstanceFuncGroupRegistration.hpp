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
/// @file      IAppInstanceFuncGroupRegistration.hpp
/// @brief     Declaration/Definition of IAppInstanceFuncGroupRegistration
/// @author    baetz
//====================================================================================
#ifndef LDR_IAPPINSTANCEFUNCGROUPREGISTRATION_HPP_
#define LDR_IAPPINSTANCEFUNCGROUPREGISTRATION_HPP_

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{

namespace ldr
{

/// @brief Interface to register an Application Instance at a certain FG State.
class IAppInstanceFuncGroupRegistration
{
public:
    /// @brief Virtual destructor for interface.
    virtual ~IAppInstanceFuncGroupRegistration() =
            default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IAppInstanceFuncGroupRegistration() = default;
    IAppInstanceFuncGroupRegistration(const IAppInstanceFuncGroupRegistration&) = delete;
    IAppInstanceFuncGroupRegistration(IAppInstanceFuncGroupRegistration&&) = delete;
    IAppInstanceFuncGroupRegistration& operator=(const IAppInstanceFuncGroupRegistration&) = delete;
    IAppInstanceFuncGroupRegistration& operator=(IAppInstanceFuncGroupRegistration&&) = delete;

    /// @brief Add an application reference to an existing Function Group and Function Group State.
    /// @param[in] funcGroupId  ID of the function group to which the application shall be added.
    /// @param[in] state        ID of the state to which the application shall be added.
    /// @param[in] application  ID of the application to add.
    /// @return OK on success, any other code indicates an error.
    virtual StdReturnType AddApplicationToState(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application) = 0;

    /// @brief Remove an application reference from a FunctionGroupState
    /// @param[in] funcGroupId  ID of the function group from which the application shall be removed from.
    /// @param[in] state        ID of the state from which the application shall be removed from.
    /// @param[in] application  ID of the application to remove.
    /// @return OK on success, any other code indicates an error.
    virtual StdReturnType RemoveApplicationFromState(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application) = 0;

    /// @brief Remove all application reference from a FunctionGroupState
    /// @param[in] application  ID of the application to remove.
    /// @return OK on success, any other code indicates an error.
    virtual StdReturnType AllRemoveApplicationFromState(AppInstId application) = 0;
};

} // namespace ldr

} // namespace exm

#endif // IAPPINSTANCEFUNCGROUPREGISTRATION_HPP_
