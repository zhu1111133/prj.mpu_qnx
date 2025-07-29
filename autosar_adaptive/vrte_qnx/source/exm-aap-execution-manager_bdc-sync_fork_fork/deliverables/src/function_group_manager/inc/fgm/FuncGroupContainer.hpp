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

///  @file      FuncGroupContainer.hpp
///  @brief     Function Group Container Header
///  @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
///  @author

#ifndef _FUNCGROUPCONTAINER_HPP_INCLUDED
#define _FUNCGROUPCONTAINER_HPP_INCLUDED

#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "fgm/FuncGroup.hpp"
#include "fgm/FuncGroupSocket.hpp"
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
            AppInstanceController& appInstanceCtrler,
            fga::IFuncGroupStaticDataAccessor& staticDataAccssr,
            rep::ICriticalError& setErrorReporter);

    /// @brief Destructor

    ~FuncGroupContainer() = default;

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

    StdReturnType GetFuncGroupInstance(const FuncGroupId& group, FuncGroup*& funcGroup);

private:
    /// @brief Retrieves the index of the function
    ///
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  index       Index of the functionGroups array
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Index not found

    StdReturnType GetIndexOfFunctionGroupInstance(const FuncGroupId& group, uint32_t& index);

    /// @brief Creates a new function group instance
    ///
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  index       Index of the functionGroups array
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Index not found

    StdReturnType CreateNewFunctionGroup(const FuncGroupId& group, uint32_t& index);

    /// @brief   Array of FuncGroup instances which can be retrieved by GetFuncGroupInstance()
    FuncGroup functionGroups[config::noOfSupportedFunctionGroups];
    /// @brief   Next free element in the functionGroups array
    uint32_t nextFreeFunctionGroupIndex;
    /// @brief   Reference to the appInstanceController to start and top AppInstIds
    AppInstanceController& appInstanceController;
    /// @brief   Interface FGM <-> MFE for accessing static function group data
    fga::IFuncGroupStaticDataAccessor& staticDataAccessor;
    /// @brief   Mutex to limit the access to the functionGroups array
    utils::Mutex funcGroupFinderGuard;
    /// @brief   Reference to error reporter for critical errors
    rep::ICriticalError& errorReporter;
    /// @brief   Socket used to communicate with STM.
    FuncGroupSocket m_socket;
};

} // namespace fgm
} // namespace exm

#endif
