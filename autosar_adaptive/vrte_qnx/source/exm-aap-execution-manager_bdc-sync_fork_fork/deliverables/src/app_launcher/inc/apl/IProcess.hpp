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

/// @file        IProcess.hpp
/// @brief       Abstract interface between APL and PRD
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef DELIVERABLES_SRC_APP_LAUNCHER_INC_APL_IPROCESS_HPP_
#define DELIVERABLES_SRC_APP_LAUNCHER_INC_APL_IPROCESS_HPP_

#include "utils/c/signal.hpp"

#include "utils/AppInstId.hpp"

namespace exm
{
namespace apl
{

///  @brief    interface between APL and PRD
class IProcess
{
public:
    /// @brief Termination status of an application.
    enum class AppTermState : uint8_t
    {
        TERM_SUCCESS = 0, ///< Process terminated successfully.
        TERM_FAILURE      ///< Process terminated with an error.
    };

    /// @brief Destructor
    virtual ~IProcess() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief Constructor
    IProcess() = default;

    // rule of five
    IProcess(const IProcess&) = delete;
    IProcess(IProcess&&) = delete;
    IProcess& operator=(const IProcess&) = delete;
    IProcess& operator=(IProcess&&) = delete;

    /// @brief report application running
    /// @param appid Id of the application that is running.
    virtual void running(const AppInstId appid) = 0;

    /// @brief report application terminating
    /// @param appid Id of the application that is terminating.
    virtual void terminating(const AppInstId appid) = 0;

    /// @brief report application terminated
    /// @param appid Id of the application that is terminated.
    /// @param status State of the application that is terminated.
    /// @param errorinfo Debug info of the application that terminated.
    virtual void terminated(const AppInstId appid, AppTermState status, const siginfo_t* const errorinfo) = 0;

    /// @brief Return the state of application
    /// @param[in] appid    Application ID
    /// @return uint8_t
    virtual uint8_t GetApplicationState(const AppInstId appid) = 0;
};
} // namespace apl
} // namespace exm

#endif
