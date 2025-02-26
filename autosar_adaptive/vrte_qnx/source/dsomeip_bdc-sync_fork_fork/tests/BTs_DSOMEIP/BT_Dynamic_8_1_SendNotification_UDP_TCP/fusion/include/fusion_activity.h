#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "ara/log/sync.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <mutex>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

enum class TestCommand : char
{
    START                  = 'S',
    RECEIVED_OFFER         = '1',
    GET_SUBSCRIPTION_STATE = '2',
    IS_SUBSCRIBED          = '3',
    NOT_SUBSCRIBED         = '4',
    SEND_SUBSCRIBE         = '5',
    SEND_UNSUBSCRIBE       = '6',
    SEND_FIND              = '7',
    PROXY_ALREADY_DONE     = 'P',
    EXIT                   = 'E'
};

namespace fusion
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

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

    void BrakeEventReceived();

    void parkingBrakeEventReceived();
    /*!
     * \brief Callback Received when the Field Update Rate is changed.
     *
     * Callback Received when the Field Update Rate is changed.
     */

    void updateRateReceived();

    /*!
     * \brief Callback Received when the Front Object Distance is is changed.
     *
     * Callback Received when the Field Front Object Distance is changed.
     */

    void frontObjectDistanceReceived();

    void flushLogger();

    inline bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    bool quit{false};
    std::unique_ptr<sock_utils::ClientSock> control_channel;

    struct proxy_control
    {
        std::mutex m_proxy_mutex;
        std::condition_variable m_proxy_cv;
        std::atomic<bool> usable{false};
        std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    } m_proxy_control;

    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_handle;

    /*!
     * Subscribe to Update Rate Field.
     */
    void updateRateSubscription();

    /*!
     * Subscribe to Front Object Distance Field.
     */
    void frontObjectDistanceSubscription();
};
} // namespace fusion
