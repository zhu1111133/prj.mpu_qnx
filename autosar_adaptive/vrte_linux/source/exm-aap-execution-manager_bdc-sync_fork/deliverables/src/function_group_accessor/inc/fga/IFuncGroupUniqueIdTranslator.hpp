//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      IFuncGroupUniqueIdTranslator.hpp
/// @brief     Interface between FuncGroupController and Manifest Frontend
/// @author    baetz
//=============================================================================

#ifndef EXM_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_INCLUDED
#define EXM_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_INCLUDED

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/StdReturnType.hpp"

#include "FuncGroupName.hpp"

#include <stdint.h>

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
    virtual ~IFuncGroupUniqueIdTranslator()
    {
    }; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IFuncGroupUniqueIdTranslator() = default;
    IFuncGroupUniqueIdTranslator(const IFuncGroupUniqueIdTranslator&) = delete;
    IFuncGroupUniqueIdTranslator(IFuncGroupUniqueIdTranslator&&) = delete;
    IFuncGroupUniqueIdTranslator& operator=(const IFuncGroupUniqueIdTranslator&) = delete;
    IFuncGroupUniqueIdTranslator& operator=(IFuncGroupUniqueIdTranslator&&) = delete;

    /// @brief Get the Function Group Name
    ///
    /// @param[in]  funcGroupId            Function Group Id
    /// @param[out] funcGroup              Reference to the Function Group
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    ///
    virtual StdReturnType GetFuncGroup(FuncGroupId funcGroupId, FuncGroupName& funcGroupName) = 0;

    /// @brief Get the Function Group Id
    ///
    /// @param[in]   functionGroup           Pointer to the Function Group
    ///
    /// @return  FuncGroupId                 Function Group Id
    ///

    virtual FuncGroupId GetFuncGroupId(const char * const functionGroup) = 0;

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
    virtual StdReturnType GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateName& funcGroupState) = 0;

    /// @brief Get the Function Group State Id
    ///
    /// @param[in] funcGroupId            Function Group Id
    /// @param[in] funcGroupState         Pointer to Function Group State
    ///
    /// @return  FuncGroupStateId         Function Group State Id
    ///
    virtual FuncGroupStateId GetFuncGroupStateId(FuncGroupId funcGroupId, const char * const funcGroupState) = 0;

};
} // namespace fga
} // namespace exm
#endif // EXM_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_INCLUDED
