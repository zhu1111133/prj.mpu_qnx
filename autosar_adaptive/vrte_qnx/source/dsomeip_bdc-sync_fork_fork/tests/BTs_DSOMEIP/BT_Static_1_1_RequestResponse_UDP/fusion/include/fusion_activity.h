#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <mutex>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#define EVENT_DRIVEN
#endif

namespace fusion
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER    = "METHODS: ";
constexpr auto FIELDS_HEADER     = "FIELDS: ";
constexpr auto  EXCEPTION_HEADER = "APPLICATION_ERROR: ";

enum class TestCommand : char
{
    START = 'S',
    FIELD_GETTER = '1',
    METHOD_CALL = '2',
    FIND_SERVICE = '3',
    RECEIVED_OFFER = '4',
    SEND_SUBSCRIBE = '5',
    ADJUST_RESPONSE = '6',
    EXIT = 'E'
};

/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity {
 public:
    explicit FusionActivity(ara::core::String logPrefix);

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
        
    void brakeEventReceived();

    bool shouldQuit() const { return this->quit; }

 protected:
    bool quit{false};
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uint32_t m_async_count;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose));
    ara::com::FindServiceHandle m_handle;
    /*!
     * Asynchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00197}
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00193}
     */
    void asyncMethodCall();

    /*!
     * Synchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00192}
     */

    /*!
     * Field Getter.
     */
    void fieldGetter();
};
}  // namespace fusion
