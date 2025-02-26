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
/// @file      IShutdownAccessor.hpp
/// @brief     Interface between Shutdown Manager and Manifest Frontend
/// @author    Jyothi Kuntegowda
//====================================================================================

#ifndef _ISHUTDOWNACCESSOR_HPP_INCLUDED
#define _ISHUTDOWNACCESSOR_HPP_INCLUDED

#include "utils/StdReturnType.hpp"

namespace exm
{
namespace fga
{
/// @class    IShutdownAccessor
/// @brief    Abstract class which defines the Interface between the SHM and the MFE
///
class IShutdownAccessor
{
public:
    /// @brief Destructor
    ///
    virtual ~IShutdownAccessor() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IShutdownAccessor() = default;
    IShutdownAccessor(const IShutdownAccessor&) = delete;
    IShutdownAccessor(IShutdownAccessor&&) = delete;
    IShutdownAccessor& operator=(const IShutdownAccessor&) = delete;
    IShutdownAccessor& operator=(IShutdownAccessor&&) = delete;

    /// @brief Retrieve the list of function group Id's
    ///
    /// @param[out]  f_pFuncGroupIdList     Pointer to store the retrieved function group id list
    /// @param[out]  f_pFuncGroupIdListSize Size of funcGroupIdList
    /// @param[in]   f_funcGroupIdListMaxSize  Max number of function group Id's in funcGroupIdList
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    /// @brief Get the List of Function Group Id's
    virtual StdReturnType GetListOfFuncGroupIds(
            FuncGroupId* const f_pFuncGroupIdList, uint32_t* f_pFuncGroupIdListSize, const uint32_t f_funcGroupIdListMaxSize) = 0;
};
} // namespace fga
} // namespace exm
#endif
