//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   Helper_ProcessDriver.hpp
/// @brief  wrapper for ProcessDriver class to override iexecinfo
//=============================================================================

#ifndef _HELPER_PROCESSDRIVER_HPP_
#define _HELPER_PROCESSDRIVER_HPP_

#include "prd/ProcessDriver.hpp"

namespace exm {
namespace testing {

class Helper_ProcessDriver : public prd::ProcessDriver {
public:
    Helper_ProcessDriver(
            rep::ICriticalError& rep,
            fds::IProcessFd& procFd,
            fds::IFileDescriptor& fdGetter,
            prd::IExecInstanceStaticDataAccessor& stat,
            prd::IResourceGroupStaticDataAccessor& resGrpstat,
            prd::IExecInfo* ieinfo) :
        ProcessDriver(rep, procFd, fdGetter, stat, resGrpstat)
    {
        iexecinfo = ieinfo;
    }
};

}}

#endif
