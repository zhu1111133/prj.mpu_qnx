#ifndef _CLIENT_PAYLOAD_HPP_INCLUDED
#define _CLIENT_PAYLOAD_CLIENT_HPP_INCLUDED

#include <cstdint>

namespace overseer
{
namespace payload
{
enum class alignas(8) ClientPayload : int8_t
{
    kReady = 1,
    kDone,
    kContinue,

};
} // namespace payload
} // namespace overseer

#endif