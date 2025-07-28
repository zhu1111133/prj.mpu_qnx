//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       DelayedExecInfo.hpp
/// @brief      Delay the setting of the PID
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef PRD_SPAWN_TERMINATE_RACE_DELAYEDEXECINFO_HPP_INCLUDED
#define PRD_SPAWN_TERMINATE_RACE_DELAYEDEXECINFO_HPP_INCLUDED

#include <prd_base/IExecInfo.hpp>

namespace exm
{
namespace testing
{

class DelayedExecInfo : public prd::IExecInfo
{
    prd::IExecInfo& inner;

public:
    DelayedExecInfo(prd::IExecInfo& inner_) : inner(inner_) {}

    utils::Mutex& getMutex() override { return inner.getMutex(); }
    AppInstId getAppId(pid_t pid) override { return inner.getAppId(pid); }
    StdReturnType getPid(AppInstId appId, pid_t& pid) override { return inner.getPid(appId, pid); }
    StdReturnType setPidUnsafe(AppInstId appId, pid_t pid) override
    {
        sleep(2);
        return inner.setPidUnsafe(appId, pid);
    }
    StdReturnType resetPid(AppInstId appId) override { return inner.resetPid(appId); }
};

} // namespace testing
} // namespace exm
#endif