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
/// @file      FuncGroupChecker.hpp
/// @brief     Definition of FuncGroupChecker
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================

#ifndef FuncGroupChecker_HPP_INCLUDED
#define FuncGroupChecker_HPP_INCLUDED

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "utils/StdReturnType.hpp"
#include "exm/psc/common.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/PmrTypes.hpp"

namespace exm
{
namespace state_client
{

/// @brief Class FuncGroupChecker
class FuncGroupChecker
{
public:
    /// @brief Constructor
    FuncGroupChecker();

    /// @brief Destructor
    virtual ~FuncGroupChecker() = default;

    /// @brief Initialize connection to the shared memory and populate the map
    StdReturnType Init();

    /// @brief copy construction not needed
    FuncGroupChecker(const FuncGroupChecker&) = delete;

    /// @brief copy assignment not needed
    FuncGroupChecker& operator=(const FuncGroupChecker&) = delete;

    /// @brief move constructor not needed
    FuncGroupChecker(FuncGroupChecker&&) = delete;

    /// @brief move assignment not needed
    FuncGroupChecker& operator=(FuncGroupChecker&&) = delete;

    /// @brief Checks if the Function Group name is present in the ProcessDatabase
    /// @param[in] functionGroupName name of the Function Group that we want to check
    /// @return StdReturnType
    /// @retval StdReturnType::OK Function Group exists in the ProcessDatabase
    /// @retval Any other values: Function Group doesn't exists in the ProcessDatabase or other errors occured
    StdReturnType TryValidateFgName(ara::core::StringView functionGroupName);

    /// @brief Checks if the Function Group State name is present in the ProcessDatabase
    /// @param[in] functionGroupStateName name of the Function Group State that we want to check
    /// @param[in] functionGroupName name of the Function Group associated with the Function Group State
    /// @return StdReturnType
    /// @retval StdReturnType::OK Function Group State exists in the ProcessDatabase
    /// @retval Any other values: Function Group State doesn't exists in the ProcessDatabase or other errors occured
    StdReturnType TryValidateFGStateForGrp(ara::core::StringView functionGroupStateName, ara::core::StringView functionGroupName);

private:
    /// @brief Stores the AUTOSAR PATH of the Function Group States
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the FunctionGroupState name.
    utils::PmrVector<utils::PmrString> m_FunctionGroupsPaths;
    pipc_sa::shmem::MappedPtr<const exm::psc::ProcessDatabase> m_processDatabaseMap;

}; // class FuncGroupChecker
} // namespace state_client
} // namespace exm
#endif
