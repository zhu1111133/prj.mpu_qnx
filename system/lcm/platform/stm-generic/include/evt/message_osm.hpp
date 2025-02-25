#ifndef MESSAGE_OSM_HPP
#define MESSAGE_OSM_HPP

#include "message.hpp"

using stm::msg_loop::MessageOneWayBase; /*PRQA S 2523*/

namespace stm
{
namespace evt
{

enum class OsmState : std::uint8_t
{
    OSM_STATE_RUN,
    OSM_STATE_RUN_LEGACY,

    OSM_STATE_PREPARE_SHUTDOWN,
    OSM_STATE_PREPARE_SHUTDOWN_LEGACY,
    OSM_STATE_ALL_CMP_PREPARE_SHUTDOWN,

    OSM_STATE_SHUTDOWN,
    OSM_STATE_OS_SHUTDOWN,
};

class OsmStateMsg : public MessageOneWayBase
{
public:
    explicit OsmStateMsg(OsmState sts)
        : MessageOneWayBase{MsgId::kOsmState}
        , m_OsmSts{sts}
    {
    }

    OsmState getOsmState() const
    {
        return m_OsmSts;
    }

private:
    OsmState m_OsmSts;
};


}  // namespace evt
}  // namespace stm  

#endif  //MESSAGE_ETH_HPP
