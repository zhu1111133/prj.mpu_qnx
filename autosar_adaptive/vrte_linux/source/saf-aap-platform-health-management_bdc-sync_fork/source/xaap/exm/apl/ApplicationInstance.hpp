//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationInstance.hpp
/// @brief       Abstract interface between APL and PRT
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#ifndef APPLICATIONINSTANCE_HPP_
#define APPLICATIONINSTANCE_HPP_
#include <cstdint>

// WARNING: This dummy header is to be removed from this repository after EXM libraries for these headers are available.

namespace xaap
{
namespace exm
{
namespace apl
{
/// @brief Manages the instance of an application
class ApplicationInstance
{
public:
    /// @brief State of an ApplicationInstance.
    enum class State : uint8_t
    {
        IDLE = 0,      ///< ApplicationInstance is idle (not started).
        STARTING,      ///< ApplicationInstance is starting (not yet spawned).
        INITIALIZING,  ///< ApplicationInstance is initializing (spawned, still didn't report
                       ///< running).
        RUNNING,       ///< ApplicationInstance is running (spawned, reported running).
        TERMINATING,   ///< ApplicationInstance is terminating (spawned, SIGTERM sent by Execution Management).
        TERMINATED     ///< ApplicationInstance is terminated (stopped).
    };
};

}  // namespace apl
}  // namespace exm
}  // namespace xaap
#endif
