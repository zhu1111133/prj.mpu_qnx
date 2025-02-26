//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       SleepyProcessDriver.hpp
/// @brief      Process Driver that is very slow at realizing a process is spawnned.
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef PRD_SPAWN_TERMINATE_RACE_SLEEPYPROCESSDRIVER_HPP_INCLUDED
#define PRD_SPAWN_TERMINATE_RACE_SLEEPYPROCESSDRIVER_HPP_INCLUDED

#include "prd/ProcessDriver.hpp"
#include "DelayedExecInfo.hpp"

namespace exm
{
namespace testing
{

class SleepyProcessDriver : public prd::ProcessDriver
{
    DelayedExecInfo delayed;

public:
    SleepyProcessDriver(
        rep::ICriticalError& rep,
        fds::IProcessFd& procFd,
        fds::IFileDescriptor& fdGetter,
        prd::IExecInstanceStaticDataAccessor& stat,
        prd::IResourceGroupStaticDataAccessor& iresGrpstat)
        : prd::ProcessDriver(rep, procFd, fdGetter, stat,iresGrpstat), delayed(*this->iexecinfo)
    {
        this->iexecinfo = &delayed;
    }
};

} // namespace testing
} // namespace exm
#endif
