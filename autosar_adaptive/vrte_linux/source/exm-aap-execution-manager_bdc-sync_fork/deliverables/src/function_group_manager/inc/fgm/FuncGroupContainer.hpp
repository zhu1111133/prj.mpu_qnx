//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      FuncGroupContainer.hpp
///  @brief     Function Group Container Header
///  @copyright Robert Bosch GmbH  2018
///  @author


#ifndef _FUNCGROUPCONTAINER_HPP_INCLUDED
#define _FUNCGROUPCONTAINER_HPP_INCLUDED

#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "fgm/FuncGroup.hpp"
#include "rep/ICriticalError.hpp"
#include "utils/Mutex.hpp"
#include "utils/FuncGroupId.hpp"
namespace exm
{
namespace fgm
{
class AppInstanceController;

///  @class    FuncGroupContainer
///  @brief    Container class for function groups. Holds the memory of the function group instances.

class FuncGroupContainer
{
public:
    /// @brief Default Constructor is deleted

    FuncGroupContainer() = delete;

    /// @brief Constructor
    ///
    /// @param[in]   appInstanceCtrler       Reference to the AppInstanceController instance
    /// @param[in]   staticDataAccssr        Reference to the FuncGroupStaticDataAccessor instance
    /// @param[in]   setErrorReporter        See description of ICriticalError

    FuncGroupContainer(
            AppInstanceController &appInstanceCtrler,
            fga::IFuncGroupStaticDataAccessor &staticDataAccssr,
            rep::ICriticalError &setErrorReporter);

    /// @brief Destructor

    ~FuncGroupContainer();

    /// @brief No copy constructor needed.
    
    FuncGroupContainer(const FuncGroupContainer&) = delete;

    /// @brief No copy assignment operator needed.
    
    FuncGroupContainer& operator=(const FuncGroupContainer&) = delete;

    // rule of five
    FuncGroupContainer(FuncGroupContainer&&) = delete;
    FuncGroupContainer& operator=(FuncGroupContainer&&) = delete;

    /// @brief Getter for FuncGroup instances
    /// @param [in]   group      Id of the Function Group
    /// @param [out] funcGroup   Pointer to a FuncGroup object.
    /// @return  StdReturnType
    /// @retval  OK                      OK
    /// @retval  INSUFFICIENT_RESOURCES  Not enough resources to allocate FuncGroup
    /// @retval  FATAL_ERROR             Mutex could not be acquired or released.

    StdReturnType GetFuncGroupInstance(const FuncGroupId &group, FuncGroup** funcGroup);

private:

    /// @brief Retrieves the index of the function
    ///
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  index       Index of the functionGroups array
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Index not found

    StdReturnType GetIndexOfFunctionGroupInstance(const FuncGroupId &group, uint32_t * const index);

    /// @brief Creates a new function group instance
    ///
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  index       Index of the functionGroups array
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Index not found

    StdReturnType CreateNewFunctionGroup(const FuncGroupId &group, uint32_t * const index);

    /// @brief   Array of FuncGroup instances which can be retrieved by GetFuncGroupInstance()
    FuncGroup functionGroups[config::noOfSupportedFunctionGroups];
    /// @brief   Next free element in the functionGroups array
    uint32_t nextFreeFunctionGroupIndex;
    /// @brief   Reference to the appInstanceController to start and top AppInstIds
    AppInstanceController &appInstanceController;
    /// @brief   Interface FGM <-> MFE for accessing static function group data
    fga::IFuncGroupStaticDataAccessor &staticDataAccessor;
    /// @brief   Mutex to limit the access to the functionGroups array
    utils::Mutex funcGroupFinderGuard;
    /// @brief   Reference to error reporter for critical errors.
    rep::ICriticalError& errorReporter;

};

} // namespace fgm
} // namespace exm

#endif
