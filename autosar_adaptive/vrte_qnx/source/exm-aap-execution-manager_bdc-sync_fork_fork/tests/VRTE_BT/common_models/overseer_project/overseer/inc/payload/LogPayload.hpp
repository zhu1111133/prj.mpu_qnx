#ifndef _LOG_PAYLOAD_HPP_INCLUDED
#define _LOG_PAYLOAD_CLIENT_HPP_INCLUDED

#include "ara/core/array.h"
#include "payload/common.hpp"
constexpr unsigned long LOG_SIZE = 96UL;

namespace overseer
{
namespace payload
{
struct LogPayload
{
    alignas(8) ara::core::Array<char, LOG_SIZE> log{};
};
} // namespace payload
} // namespace overseer

#endif