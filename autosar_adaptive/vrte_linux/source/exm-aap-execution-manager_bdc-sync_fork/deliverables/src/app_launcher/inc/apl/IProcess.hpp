//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        IProcess.hpp
/// @brief       Abstract interface between APL and PRD
/// @copyright   Robert Bosch GmbH 2018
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
    virtual ~IProcess()
    {
    } // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief Constructor
    IProcess()
    {
    }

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
};
}
}

#endif
