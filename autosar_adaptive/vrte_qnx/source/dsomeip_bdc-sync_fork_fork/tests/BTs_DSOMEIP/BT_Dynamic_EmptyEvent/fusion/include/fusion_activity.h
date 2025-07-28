#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <thread>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

namespace fusion
{

enum class TestCommand : char
{
    START            = 'S',
    SEND_SUBSCRIBE   = '1',
    GET_SAMPLES      = '2',
    SEND_FIND        = '3',
    RECEIVED_OFFER   = '4',
    SEND_UNSUBSCRIBE = '5',
    EXIT             = 'E'
};
/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity
{
public:
    FusionActivity(ara::core::String logPrefix);

    /*!
     *  \brief Initializes fusion activity.
     *
     *  Initializes fusion activity. This is called during initialization of the runtime.
     */
    void init();

    /*!
     *  \brief deInitializes fusion activity.
     *
     *  deInitializes fusion activity. This is called during deinitialization of the runtime.
     */
    void deinit();

    /*!
     *  \brief Runs fusion activity.
     *
     *  Executable unit triggered to perform fusion activity.
     */
    void act();

    /*!
     *  \brief Callback to change to radar service offer changes.
     *
     *  Callback executed whenever a change for radar service offers happen.
     *
     */
    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
        ara::com::FindServiceHandle);

    bool shouldQuit() const
    {
        return this->quit;
    }

    void flushLogger();

protected:
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uint32_t m_act_count;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_handle;

    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};
};
} // namespace fusion
