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
/// @file      IFuncGroupUniqueIdTranslator.hpp
/// @brief     Interface between FuncGroupController and Manifest Frontend
/// @author    baetz
//====================================================================================

#ifndef EXM_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_INCLUDED
#define EXM_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_INCLUDED

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/StdReturnType.hpp"

#include "FuncGroupName.hpp"

namespace exm
{
namespace fga
{

/// @class    IFuncGroupUniqueIdTranslator
/// @brief    Abstract class which defines the Interface between the FGC and the MFE
///
class IFuncGroupUniqueIdTranslator
{
public:
    /// @brief Destructor
    ///
    virtual ~IFuncGroupUniqueIdTranslator() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IFuncGroupUniqueIdTranslator() = default;
    IFuncGroupUniqueIdTranslator(const IFuncGroupUniqueIdTranslator&) = delete;
    IFuncGroupUniqueIdTranslator(IFuncGroupUniqueIdTranslator&&) = delete;
    IFuncGroupUniqueIdTranslator& operator=(const IFuncGroupUniqueIdTranslator&) = delete;
    IFuncGroupUniqueIdTranslator& operator=(IFuncGroupUniqueIdTranslator&&) = delete;

    /// @brief Get the Function Group Name
    ///
    /// @param[in]  funcGroupId            Function Group Id
    /// @param[out] funcGroupName          Reference to the Function Group
    ///
    /// @return  StdReturnType
    /// @retval  OK                  OK
    /// @retval  INVALID_ARGUMENTS   FuctionGroupId index is out of list range
    /// @retval  GENERAL_ERROR       Disabled FunctionGroupId
    ///
    virtual StdReturnType GetFuncGroup(FuncGroupId funcGroupId, FuncGroupArPath& funcGroupName) = 0;

    /// @brief Get the Function Group Id
    ///
    /// @param[in]   functionGroup           Pointer to the Function Group
    ///
    /// @return  FuncGroupId                 Function Group Id
    ///

    virtual FuncGroupId GetFuncGroupId(const char* const functionGroup) = 0;

    /// @brief Get the Function Group State name
    ///
    /// @param[in]   funcGroupId            Function Group Id
    /// @param[in]   funcGroupStateId       Function Group State Id
    /// @param[out]  funcGroupState         Reference to Function Group State
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    ///
    virtual StdReturnType
    GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState) = 0;

    /// @brief Get the Function Group State Id
    ///
    /// @param[in] funcGroupId            Function Group Id
    /// @param[in] funcGroupState         Pointer to Function Group State
    ///
    /// @return  FuncGroupStateId         Function Group State Id
    ///
    virtual FuncGroupStateId
    GetFuncGroupStateId(FuncGroupId funcGroupId, const char funcGroupState[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH]) = 0;
};
} // namespace fga
} // namespace exm
#endif // EXM_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_INCLUDED
