#ifndef BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

#include "EventHelper.hpp"
#include "inc/IMessage.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace sh
{

// using namespace std::chrono_literals;

constexpr const uint8_t CLIENT_REGISTERED           = 1u;
constexpr const uint8_t CLIENT_DEREGISTERED         = 2u;
constexpr const uint8_t ALIVE_TOKEN_RESPONSE        = 3u;
constexpr const uint8_t HEARTBEAT_TIMER_EXPIRED     = 4u;


class ISupervisionHandler;

class AliveSupervision final
{
public:
    AliveSupervision(EventId event_id, ISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod);

    ~AliveSupervision() = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(AliveSupervision);

    void DeInit();
    void startHeartbeatTimer() const;
    void stopHeartbeatTimer() const;
    void heartBeatTimeout();
    void handleEvent(uint64_t f_event, const std::string& f_data);

protected:
    msg_loop::EventHelper _event_helper;
    ISupervisionHandler&                               m_sh;
    uint64_t                                           m_heartbeatCounter;
    using OneshotTimer                                = msg_loop::OneshotTimer<AliveSupervision>;
    OneshotTimer::Ptr                                  _heartbeat_timer;
    std::chrono::milliseconds                          m_heartbeatPeriod;
    std::chrono::milliseconds                          m_accumulatedHeartbeatPeriod;
    std::chrono::milliseconds                          m_maxAliveTokenResponse;
    std::chrono::time_point<std::chrono::steady_clock> m_aliveTokensSent;
    std::vector<std::string>                           m_supervisedComponents;
    std::vector<std::string>                           m_unconfirmedComponents;

private:
    void registerClient();
    void unregisterClient();
    void handleAliveTokenRspMsg(Message &msg);

    mutable int32_t count;
};

}  // namespace sh
}  // namespace stm

#endif  // BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED
