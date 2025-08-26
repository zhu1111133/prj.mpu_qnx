//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "bosch/vrte/saf/watchdog/DeviceIf.hpp"

#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <unistd.h>

#include <cassert>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace watchdog
{

std::int32_t DeviceIf::ioctl(std::int32_t f_fd, IoctlRequestType f_request, std::int32_t* f_payload_p) noexcept
{
    return ::ioctl(f_fd, f_request, f_payload_p);
}

std::int64_t DeviceIf::write(std::int32_t f_fd, const char* const f_buf_p, size_t f_count) noexcept
{
    return ::write(f_fd, f_buf_p, f_count);
}

std::int32_t DeviceIf::open(const char* f_pathname_p, std::int32_t f_flags) noexcept
{
#ifndef __QNXNTO__
    // O_CREAT and O_TMPFILE flags not supported (additional mode argument required).
    assert((f_flags & O_CREAT) == 0 && (f_flags & O_TMPFILE) == 0);
#endif
    return ::open(f_pathname_p, f_flags);
}

std::int32_t DeviceIf::close(std::int32_t f_fd) noexcept
{
    return ::close(f_fd);
}

}  // namespace watchdog
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
