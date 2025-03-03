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
/// @file      IFuncGroupData.hpp
/// @brief     Declaration/Definition of IFuncGroupData
/// @author    baetz
//====================================================================================
#ifndef IFUNCGROUPDATA_HPP_
#define IFUNCGROUPDATA_HPP_

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/AppInstId.hpp"

namespace exm
{

/// @class    IFuncGroupData
/// @brief    Create or Get a Function Group and Function Group State
class IFuncGroupData
{
public:
    virtual ~IFuncGroupData() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IFuncGroupData() = default;
    IFuncGroupData(const IFuncGroupData&) = delete;
    IFuncGroupData(IFuncGroupData&&) = delete;
    IFuncGroupData& operator=(const IFuncGroupData&) = delete;
    IFuncGroupData& operator=(IFuncGroupData&&) = delete;

    /// @brief Creates a new or gets an existing function group
    /// @param[in] FG_name name of the function group to be created
    /// @return FuncGroupId
    /// @retval FuncGroupId::INVALID, the operation failed
    /// @retval any other value, success
    virtual FuncGroupId FuncGroup_GetOrCreate(const char* FG_name) = 0;

    /// @brief Removes an already existing function group.
    /// @param[in]  FG_name           Name of the Function Group
    /// @return     StdReturnType
    virtual StdReturnType FuncGroup_Remove(const char* FG_name) = 0;

    /// @brief Creates a new or gets an existing function group state into an existing function group
    /// @param[in] FGState_name Name of the function group state to be created
    /// @param[in] foundId ID of the referenced function group. Must already exist.
    /// @return FuncGroupStateId
    /// @retval FuncGroupStateId::INVALID, the operation failed
    /// @retval any other value, success
    virtual FuncGroupStateId FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId foundId) = 0;

    /// @brief Remove an already existing function group state from an existing function group
    /// @param[in]  FGState_name        Name of the Function Group State
    /// @param[in]  foundId             Id of the Function Group
    /// @return     StdReturnType
    virtual StdReturnType FuncGroupState_Remove(const char* FGState_name, FuncGroupId foundId) = 0;
};

} // namespace exm

#endif // IFUNCGROUPDATA_HPP_
