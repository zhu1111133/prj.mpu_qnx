//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKDEVICEIF_HPP_INCLUDED
#define MOCKDEVICEIF_HPP_INCLUDED

#include "bosch/vrte/saf/watchdog/DeviceIf.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace watchdog
{

class MockDeviceIf
{
public:
    MOCK_METHOD(std::int32_t, ioctl, (std::int32_t, DeviceIf::IoctlRequestType, std::int32_t*), (noexcept));
    MOCK_METHOD(std::int64_t, write, (std::int32_t, const char* const, size_t), (noexcept));
    MOCK_METHOD(std::int32_t, open, (const char*, std::int32_t), (noexcept));
    MOCK_METHOD(std::int32_t, close, (std::int32_t), (noexcept));
};

MockDeviceIf* s_mockDeviceIf_p = new MockDeviceIf();

std::int32_t DeviceIf::ioctl(std::int32_t f_fd, DeviceIf::IoctlRequestType f_request,
                             std::int32_t* f_payload_p) noexcept
{
    return s_mockDeviceIf_p->ioctl(f_fd, f_request, f_payload_p);
}
std::int64_t DeviceIf::write(std::int32_t f_fd, const char* const f_buf_p, size_t f_count) noexcept
{
    return s_mockDeviceIf_p->write(f_fd, f_buf_p, f_count);
}
std::int32_t DeviceIf::open(const char* f_pathname_p, std::int32_t f_flags) noexcept
{
    return s_mockDeviceIf_p->open(f_pathname_p, f_flags);
}
std::int32_t DeviceIf::close(std::int32_t f_fd) noexcept
{
    return s_mockDeviceIf_p->close(f_fd);
}

}  // namespace watchdog
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
