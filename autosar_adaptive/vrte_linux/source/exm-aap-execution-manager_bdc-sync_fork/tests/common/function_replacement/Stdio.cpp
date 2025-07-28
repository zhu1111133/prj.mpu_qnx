//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Stdio.cpp
/// @brief      Replacements for stdio
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#include "Stdio.hpp"
#include "FunctionReplacement.hpp"
#include <unistd.h>
#include <poll.h>
#include <errno.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement write_data;
    std::atomic<ssize_t> write_ret_val{ -1 };
    ssize_t write(int fd, const void* buf, size_t n)
    {
        if (auto fn = write_data.GetFn<decltype(write)>("write"))
        {
            return fn(fd, buf, n);
        }
        return write_ret_val.load();
    }

    FunctionReplacement read_data;
    std::atomic<ssize_t> read_ret_val{ -1 };
    std::atomic<int> read_errno{ 0 };
    ssize_t read(int fd, void* buf, size_t nbytes)
    {
        if (auto fn = read_data.GetFn<decltype(read)>("read"))
        {
            return fn(fd, buf, nbytes);
        }
        errno = read_errno.load();
        return read_ret_val.load();
    }

    FunctionReplacement poll_data;
    std::atomic<int> poll_ret_val{ -1 };
    int poll(struct pollfd* fds, nfds_t nfds, int timeout)
    {
        if (auto fn = poll_data.GetFn<decltype(poll)>("poll"))
        {
            return fn(fds, nfds, timeout);
        }
        return poll_ret_val.load();
    }
}

void FailWriteIn(int callCount, ssize_t returnValue)
{
    write_ret_val.store(returnValue);
    write_data.FailsIn(callCount);
}

void FailReadIn(int callCount, ssize_t returnValue, int errnoValue)
{
    read_errno.store(errnoValue);
    read_ret_val.store(returnValue);
    read_data.FailsIn(callCount);
}

void FailPollIn(int callCount, int returnValue)
{
    poll_ret_val.store(returnValue);
    poll_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm
