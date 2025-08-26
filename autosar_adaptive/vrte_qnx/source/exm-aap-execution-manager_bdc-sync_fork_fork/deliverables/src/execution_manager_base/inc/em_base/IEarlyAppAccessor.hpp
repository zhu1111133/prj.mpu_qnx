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

/// @file      IEarlyAppAccessor.hpp
/// @brief     Interface Definition: EM <-> MFE Early application accessor interface
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef _IEARLYAPPACCESSOR_HPP_INCLUDED
#define _IEARLYAPPACCESSOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/AppRole.hpp"
#include "utils/StdReturnType.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"

namespace exm
{
namespace em
{

/// @class    IEarlyAppAccessor
/// @brief    Abstract class defines the interface between EM and MFE
class IEarlyAppAccessor
{
public:
    /// @brief Destructor
    virtual ~IEarlyAppAccessor() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IEarlyAppAccessor() = default;
    IEarlyAppAccessor(const IEarlyAppAccessor&) = delete;
    IEarlyAppAccessor(IEarlyAppAccessor&&) = delete;
    IEarlyAppAccessor& operator=(const IEarlyAppAccessor&) = delete;
    IEarlyAppAccessor& operator=(IEarlyAppAccessor&&) = delete;

    /// @brief Get the list of application based on their roles
    /// @param[in]   role                    Application role
    /// @param[out]  appInstIds              Reference to vector of AppInstId
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetListOfAppByRole(utils::AppRole role, AppInstIds& appInstIds) = 0;

    /// @brief Get the full list of configured applications.
    /// @param[out]  appInstIds              Reference to vector of AppInstId
    /// @return OK, if the list could successfully be returned, an error code otherwise.
    virtual StdReturnType GetFullListOfApps(AppInstIds& appInstIds) = 0;

    /// @brief Get the Execution Management Daemon Configuration from the model
    /// @param[out]   emProcessConfig     reference to the Execution Management Daemon Configuration
    /// @return StdReturnType
    /// @retval  OK              OK
    /// @retval  NOT_APPLICABLE  Configuration not found
    virtual StdReturnType GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig) = 0;

}; // class IEarlyAppAccessor
} // namespace em
} // namespace exm
#endif
