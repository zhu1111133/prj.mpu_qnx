//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      IShutdownAccessor.hpp
/// @brief     Interface between Shutdown Manager and Manifest Frontend
/// @author    Jyothi Kuntegowda
//=============================================================================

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
    virtual ~IShutdownAccessor()
    {
    }; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IShutdownAccessor() = default;
    IShutdownAccessor(const IShutdownAccessor&) = delete;
    IShutdownAccessor(IShutdownAccessor&&) = delete;
    IShutdownAccessor& operator=(const IShutdownAccessor&) = delete;
    IShutdownAccessor& operator=(IShutdownAccessor&&) = delete;

    /// @brief Retrieve the list of function group Id's
    ///
    /// @param[out]  funcGroupIdList     Pointer to store the retrieved function group id list
    /// @param[out]  funcGroupIdListSize Size of funcGroupIdList
    /// @param[in]   funcGroupIdListMaxSize  Max number of function group Id's in funcGroupIdList
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    /// @brief Get the List of Function Group Id's
    virtual StdReturnType GetListOfFuncGroupIds(FuncGroupId * const funcGroupIdList,
          uint32_t *funcGroupIdListSize, const uint32_t funcGroupIdListMaxSize) = 0;
};
} //namespace fga
} //namespace exm 
#endif

