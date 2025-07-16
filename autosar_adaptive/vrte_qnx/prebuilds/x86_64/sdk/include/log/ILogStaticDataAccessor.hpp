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

/// @file      ILogStaticDataAccessor.hpp
/// @brief     Interface Definition: Log <-> MFE IStaticDataAccessor
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#ifndef LOG_ILOGSTATICDATAACCESSOR_HPP_INCLUDED
#define LOG_ILOGSTATICDATAACCESSOR_HPP_INCLUDED

#include <cstdint>

#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "utils/ApplicationInfo.hpp"

namespace exm
{
namespace log
{
/// @class    ILogStaticDataAccessor
/// @brief    Abstract class which defines the Interface between the Log and the MFE
class ILogStaticDataAccessor
{
public:
    /// @brief Destructor
    virtual ~ILogStaticDataAccessor() = default;

    /// @brief Get the instance/process name for application instance
    /// @param[in]    appId                Application Instance Id
    /// @param[out]   processName          Name of the  Process/Instance
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    virtual StdReturnType GetProcessName(AppInstId appId, char** processName) = 0;

}; /* class ILogStaticDataAccessor */
} // namespace log
} /* namespace exm */
#endif
