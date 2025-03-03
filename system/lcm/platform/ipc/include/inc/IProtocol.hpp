#ifndef PROTOCOL_H_INCLUDED
#define PROTOCOL_H_INCLUDED

#include "inc/IMessage.hpp"
#include <vector>

namespace stm
{
namespace ipc
{

class Protocol
{
public:
     virtual ~Protocol() = default;
     virtual bool Parse(uint8_t id, const std::vector<uint8_t> &raw_data) = 0;
     virtual bool Serialize(IOutMessage &msg, std::vector<uint8_t> &out) = 0;
};

}  // namespace inc
}  // namespace stm


#endif  // PROTOCOL_H_INCLUDED
