#include <algorithm>

#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "alivesupervision.hpp"
#include "isupervisionhandler.hpp"

#include "evt/message_sh.hpp"

namespace stm
{
namespace sh
{

static constexpr std::chrono::milliseconds g_logHeartbeatPeriod{5000u};

AliveSupervision::AliveSupervision(EventId event_id, ISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod)
    : _event_helper{event_id}
    , m_sh(f_sh)
    , m_heartbeatCounter{0}
    , _heartbeat_timer{nullptr}
    , m_heartbeatPeriod(f_heartbeatPeriod)
    , m_accumulatedHeartbeatPeriod{std::chrono::milliseconds(0)}
    , m_maxAliveTokenResponse{std::chrono::milliseconds(0)}
    , m_aliveTokensSent(std::chrono::time_point<std::chrono::steady_clock>())
    , m_supervisedComponents()
    , m_unconfirmedComponents()
{
    LOG_DEBUG;
    registerClient();
    _event_helper.RegisterEventCallback(MsgId::kAliveTokenRsp,
                                      std::bind(&AliveSupervision::handleAliveTokenRspMsg, this, std::placeholders::_1));

    _heartbeat_timer  = std::make_unique<OneshotTimer>(static_cast<int32_t>(m_heartbeatPeriod.count()), *this, &AliveSupervision::heartBeatTimeout);
    _event_helper.AttachTimer(*_heartbeat_timer);

    _event_helper.Start();
}

void AliveSupervision::handleAliveTokenRspMsg(Message &msg)
{
    //LOG_DEBUG;
    auto& msgAliveRsp = static_cast<evt::AliveTokenRsp&>(msg);      /*PRQA S  3076*/
    const auto ComponentName = msgAliveRsp.getReponseCompoentName();

    handleEvent(ALIVE_TOKEN_RESPONSE,ComponentName);
}

void AliveSupervision::heartBeatTimeout()
{
    handleEvent(HEARTBEAT_TIMER_EXPIRED,"");
}

void AliveSupervision::registerClient()
{
    LOG_DEBUG;

    handleEvent(CLIENT_REGISTERED,"EventPowerManager");
    handleEvent(CLIENT_REGISTERED,"EventEcuResetRequest");
    handleEvent(CLIENT_REGISTERED,"EventLauncher");
    handleEvent(CLIENT_REGISTERED,"EventUpdateRequest");
}

void AliveSupervision::unregisterClient()
{
    LOG_DEBUG;

    handleEvent(CLIENT_DEREGISTERED,"EventPowerManager");
    handleEvent(CLIENT_DEREGISTERED,"EventEcuResetRequest");
    handleEvent(CLIENT_DEREGISTERED,"EventLauncher");
    handleEvent(CLIENT_DEREGISTERED,"EventUpdateRequest");
}

void AliveSupervision::startHeartbeatTimer() const
{
    //LOG_DEBUG;
    std::ignore = _heartbeat_timer->Enable();
}

void AliveSupervision::DeInit()
{
    LOG_DEBUG;
    _event_helper.Stop();
    unregisterClient();
}

void AliveSupervision::stopHeartbeatTimer() const
{
    LOG_DEBUG << "stop heart timer and event helper ";

    std::ignore = _heartbeat_timer->Disable();
}

void AliveSupervision::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case CLIENT_REGISTERED:
    {
        //LOG_DEBUG;
        m_supervisedComponents.push_back(f_data);

        LOG_INFO << "Client " << quote(f_data) << " registered at alive supervision";
    }
    break;

    case CLIENT_DEREGISTERED:
    {
        //LOG_DEBUG;
        const auto it = std::remove(m_supervisedComponents.begin(), m_supervisedComponents.end(), f_data);

        if (it == m_supervisedComponents.end())
        {
            LOG_ERROR << "Client " << quote(f_data)
                        << " deregistered from alive supervision although it is not registered";
        }
        else
        {
            std::vector<std::string>::iterator ret = m_supervisedComponents.erase(it, m_supervisedComponents.end());

            // Also remove the entry (if one exists) in the unconfirmed components
            // vector for the just de-registered component.
            ret = m_unconfirmedComponents.erase(
                std::remove(m_unconfirmedComponents.begin(), m_unconfirmedComponents.end(), f_data),
                m_unconfirmedComponents.end());

            std::ignore = ret;

            LOG_INFO << "Client " << quote(f_data) << " deregistered from alive supervision";
        }
    }
    break;

    case ALIVE_TOKEN_RESPONSE:
    {
        //LOG_DEBUG;
        const auto it = std::remove(m_unconfirmedComponents.begin(), m_unconfirmedComponents.end(), f_data);

        if (it == m_unconfirmedComponents.end())
        {
            LOG_ERROR << "Received alive token response from client " << quote(f_data)
                        << " although no alive token was sent";
        }
        else
        {
            std::vector<std::string>::iterator ret = m_unconfirmedComponents.erase(it, m_unconfirmedComponents.end());
            std::ignore = ret;
        }

        // All registered clients replied with an alive token response event. So we can report the heartbeat.
        if (m_unconfirmedComponents.empty())
        {
            // Measure the alive token response time for this particular client
            const auto l_aliveTokenResponse = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - m_aliveTokensSent);

            // Store highest alive token response time duration for statistical logging purposes
            if (l_aliveTokenResponse > m_maxAliveTokenResponse)
            {
                m_maxAliveTokenResponse = l_aliveTokenResponse;
            }

            if (0 == m_heartbeatCounter)
            {
                LOG_INFO << "Heartbeat (initial) (response time = " << m_maxAliveTokenResponse.count() << " ms for "
                           << m_supervisedComponents.size() << " clients)";
            }

            m_heartbeatCounter++;

            m_sh.reportAliveSupervisionHeartbeat();
        }
    }
    break;

    case HEARTBEAT_TIMER_EXPIRED:
    {
        if (m_unconfirmedComponents.empty())
        {
            m_accumulatedHeartbeatPeriod += m_heartbeatPeriod;

            if (m_accumulatedHeartbeatPeriod >= g_logHeartbeatPeriod)
            {
                //LOG_INFO << "Heartbeat ("
                //           << std::chrono::duration_cast<std::chrono::seconds>(g_logHeartbeatPeriod).count()
                //           << " seconds) (max response time = " << m_maxAliveTokenResponse.count() << " ms for "
                //           << m_supervisedComponents.size() << " clients)";

                m_accumulatedHeartbeatPeriod = std::chrono::milliseconds(0);
            }

            m_unconfirmedComponents = m_supervisedComponents;

            // Memorize the time when the alive tokens are send to the clients for later response time measurement
            m_aliveTokensSent = std::chrono::steady_clock::now();

            startHeartbeatTimer();

            _event_helper.SendEventTo<EventId::EventPowerManager>(std::make_unique<evt::AliveTokenReq>());
            _event_helper.SendEventTo<EventId::EventEcuResetRequest>(std::make_unique<evt::AliveTokenReq>());
            _event_helper.SendEventTo<EventId::EventLauncher>(std::make_unique<evt::AliveTokenReq>());
            _event_helper.SendEventTo<EventId::EventUpdateRequest>(std::make_unique<evt::AliveTokenReq>());
        }
        else
        {
            LOG_ERROR << "Heartbeat failure !";

            for (auto const& component : m_unconfirmedComponents)
            {
                LOG_ERROR << "Missing alive token response from component " << quote(component);
            }

            LOG_ERROR << "Number of heartbeats since system start = " << m_heartbeatCounter
                        << " with heartbeat timer = " << m_heartbeatPeriod.count() << " ms";

            // Below DLT log is used for binary tests to verify if the alive supervision was properly running
            // before a SIGSTOP was sent to one of the alive supervision clients to force a heartbeat failure.
            // With the below DLT log we run the "good case" test together with the "failure case" test.
            if (m_heartbeatCounter > 0)
            {
                LOG_DEBUG << "One or more heartbeats detected since system start";
            }
        }
    }
    break;

    default:
    {
        // Intentionally do nothing.
    }
    break;
    }
}

}  // namespace sh
}  // namespace stm
