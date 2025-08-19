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
/// @file   ILoaderRegistrar.hpp
/// @brief  Definition of class ILoaderRegistrar
//====================================================================================

#ifndef _ILOADERREGISTRAR_HPP_
#define _ILOADERREGISTRAR_HPP_

#include "ldr/InstanceIf.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/ResourceGroupId.hpp"
#include "utils/IMutex.hpp"
#include "utils/String.hpp"

namespace exm
{
namespace ldr
{

/// @brief interface to be called from configuration code
/// @details Abstract class used to define the Execution Management registration interface.
///          During integration a sub-class is defined that implements the abstract (pure virtual) methods in
///          the loader control interface ILoaderControl. The implementation in the sub-class of the abstract method
///          ILoaderControl::start is passed a reference to an instance of ILoaderRegistrar that can then be used to
///          initialize and register new application instances.
class ILoaderRegistrar
{
public:
    /// @brief virtual destructor
    virtual ~ILoaderRegistrar() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief create a new function group or retrieve it if exists
    /// @details Access a function group by name. If the function group does not already exist it is created.
    ///          The method returns a representation of a function group as an identifier. The reserved value
    ///          FuncGroupId ::INVALID indicates an error.
    ///          AUTOSAR defines a single function group, MachineFG . This standard function group can be
    ///          accessed using the identifier FuncGroup::MachineFG
    /// @param[in] FG_name name of the function group
    /// @return id of the function group
    virtual FuncGroupId FuncGroup_GetOrCreate(const char* FG_name) = 0;

    /// @brief remove an already existing function group
    /// @param[in] FG_name name of the function group
    /// @return StdReturnType::OK on success StdReturnType::GNENERAL_ERROR on failures
    virtual StdReturnType FuncGroup_Remove(const char* FG_name) = 0;

    /// @brief create a new function group or retrieve it if exists
    /// @details Access a function group state by name. If the function group state does not already within the
    ///          specified function group then it is created.
    ///          Note: The function group specified by the FunctionGroupName parameter must already exist.
    ///          The method returns a representation of a function group state as an identifier.
    ///          The reserved value FuncGroupStateId::INVALID indicates an error, e.g. attempting to access a state in
    ///          a non-existent function group.
    ///          The reserved value FuncGroupStateId::OFF indicates the Off state of the function group.
    /// @param[in] foundId = function group id
    /// @param[in] FGState_name = state name
    /// @return function group state id
    virtual FuncGroupStateId FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId foundId) = 0;

    /// @brief Get the Function Group Id
    /// @param[in]   functionGroup           Pointer to the Function Group
    /// @return  FuncGroupId                 Function Group Id
    virtual FuncGroupId GetFuncGroupId(const char* const functionGroup) = 0;

    /// @brief Get the Function Group State Id
    /// @param[in] funcGroupId            Function Group Id
    /// @param[in] funcGroupState         Pointer to Function Group State
    /// @return  FuncGroupStateId         Function Group State Id
    virtual FuncGroupStateId
    GetFuncGroupStateId(FuncGroupId funcGroupId, const char funcGroupState[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH]) = 0;

    /// @brief create a new resource group or retrieve it if exists
    /// @details Access a resource group by name. If the resource group does not already exist it is created.
    ///          The method returns a representation of a resource group as an identifier. The reserved value
    ///          ResourceGroupId::INVALID indicates an error.
    ///          AUTOSAR defines a single function group, MachineFG. This standard function group can be accessed
    ///          using the identifier FuncGroup::MachineFG.
    /// @param[in] ResGrp_name = Resource Group name
    /// @return Resource Group id
    virtual ResourceGroupId ResourceGroup_GetOrCreate(const char* ResGrp_name) = 0;

    /// @brief Sets budget for the resource group
    /// @details Set permitted CPU budget for a resource group. The minimum and maximum run-time budget is specified as a percentage.
    ///          Returns StdReturnType::OK on success.
    /// @param[in] rgid = Resource Group Id
    /// @param[in] min_guarantee_ = minimum guaranteed percentage of cpu time requested
    /// @param[in] max_budget  = max budget(percentage of the CPU ) requested
    /// @return StdReturnType::OK on success, StdReturnType::GNENERAL_ERROR during error scenarios
    virtual StdReturnType ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_) = 0;

    /// @brief Set Resource Group Global window size
    /// @details Set sliding window size (in milliseconds) for CPU budget measurement for resource groups.
    ///          Returns StdReturnType::OK on success.
    /// @param[in] windowSize = Resource Group window size in ms
    /// @return  StdReturnType::OK on success StdReturnType::GNENERAL_ERROR on failures
    virtual StdReturnType ResourceGroup_SetWindowSize(uint16_t windowSize) = 0;

    /// @brief DEPRECATED: create a new executable instance
    ///
    /// Instead use the overloaded version with paraemeters: getNewInstance(name_, path_)
    /// Returns a pointer to a new InstanceIf object. Each instance object defines an Adaptive Application instance
    /// and can therefore have separate arguments and dependencies.
    /// @return pointer to the newly created instance
    virtual InstanceIf* getNewInstance() = 0;

    /// @brief create a new executable instance
    /// @param[in] name_ = Name of the Process
    /// @param[in] path_ = Path to the executable
    /// @return pointer to the newly created instance
    virtual InstanceIf* getNewInstance(const char* name_, const char* path_) = 0;

    /// @brief register the instance
    /// @details Registers initialized InstanceIf object with Execution Management.
    /// @param[in]  instance = Instance name
    /// @retval -1   error
    /// @retval 0    succesful
    virtual int32_t registerInstance(ldr::InstanceIf* instance) = 0;

    /// @brief unregister the instance
    /// @param[in]  instance = Instance name
    /// @retval -1   error
    /// @retval 0    succesful
    virtual int32_t unregisterInstance(ldr::InstanceIf* instance) = 0;

    /// @brief reloadregister the instance
    /// @param[in]  instance = Instance name
    /// @param[in] name_ = Name of the Process
    /// @param[in] path_ = Path to the executable
    /// @retval -1   error
    /// @retval 0    succesful
    virtual int32_t reloadregisterInstance(ldr::InstanceIf* instance, const char* name_, const char* path_) = 0;

    /// @brief  Get a file descriptor lock variable
    ///         This can be used to perform operations on file descriptors in a safe manner.
    /// @return file descriptor lock variable
    virtual utils::IMutex& getFdGuard() = 0;

    /// @brief Access an already created app instance by its name.
    /// @return The app instance with the given name.
    /// @retval nullptr is returned if an app instance with the given name does not exist.
    /// @retval any other value, success
    virtual ldr::InstanceIf* GetAppInstanceByName(const char* name) = 0;

    /// @brief Access an already created app instance by its id.
    /// @return The app instance with the given id.
    /// @retval nullptr is returned if an app instance with the given id does not exist.
    /// @retval any other value, success
    virtual ldr::InstanceIf* GetAppInstanceById(const ldr::id_t id) = 0;

    /// @brief add function group state
    /// @param[in]   f_pInstIf             registered instance
    /// @param[in]   f_funcGroupId       Function Group ID
    /// @param[in]   f_funcGroupStateId  Function Group State ID
    /// @return status of the function call
    /// @retval 0    success
    /// @retval -1   failed
    virtual int32_t AddFuncGroupState(ldr::InstanceIf* f_pInstIf, FuncGroupId f_funcGroupId, FuncGroupStateId f_funcGroupStateId) = 0;
};

} // namespace ldr
} // namespace exm

#endif /* header include protection */
