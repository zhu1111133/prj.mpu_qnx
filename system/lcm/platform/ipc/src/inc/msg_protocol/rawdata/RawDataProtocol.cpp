#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "inc/msg_protocol/rawdata/RawDataProtocol.h"
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"


namespace stm
{
namespace ipc
{

bool RawDataProtocol::Parse(uint8_t id, const std::vector<uint8_t> &raw_data)
{
    CFdbRawMsgParser parser;
    std::ignore = parser.parse(raw_data.data(), static_cast<int32_t>(raw_data.size()));

    return _router.EnqueueMsg(id, parser);
}

bool RawDataProtocol::Serialize(IOutMessage &msg, std::vector<uint8_t> &out)
{
    CFdbRawMsgBuilder builder;
    msg.serialize(builder);

    const auto size = builder.bufferSize();

    // no data
    if (size == 0) {
        LOG_ERROR << "msg serialize failed: No data";
        return false;
    }

    const auto buffer = builder.buffer();

    out.assign(buffer, buffer + size);     /*PRQA S 3705*/

    return true;
}

}  // namespace ipc
}  // namespace stm
