
#include <mutex>
#include <string>
#include <random>

#include "ara/log/logger.h"
#include "client_sock_utils.h"

#include "ara/core/future.h"
#include "aubist/com_app/radarswcinterface_proxy.h"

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
    START_CLIENT = '1',
    SEND_SUBSCRIBE = '2',
    SEND_UNSUBSCRIBE = '3',
    RECEIVED_OFFER = '4',
    SEND_TP = 'T',
    GET_SUBSCRIPTION_STATE = 'S',
    IS_SUBSCRIBED = 'Y',
    NOT_SUBSCRIBED = 'N',
    TRY_STATE_SUBSCRIPTION = 'W',
    SUBSCRIBE_PARKING_BRAKE_EVENT = 'B',
    UNSUBSCRIBE_PARKING_BRAKE = 'C',
    IS_PARKING_BRAKE_SUBSCRIBED = 'D',
    EXIT_CLIENT = '5'
};

/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity {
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
            ara::com::FindServiceHandle) {
        for (auto it : handles) {
            m_pLogger->LogInfo() << m_logPrefix.c_str()
                                 << std::string("Instance ")
                                 << it.GetInstanceId().ToString()
                                 << std::string(" is available");
        }
        if (handles.size() > 0) {
            std::lock_guard<std::mutex> lock(m_proxy_mutex);
            if (nullptr == m_proxy) {
                for (auto it : handles) {
                    //Search for Service instance Id is 19. If found, create proxy Object accordingly.
                    if (19 == static_cast<std::uint32_t>(it.GetInstanceId().getInstanceId())) {
                       m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                       m_pLogger->LogInfo() << m_logPrefix.c_str()
                                     << std::string("Created proxy from handle with instance: ")
                                     << it.GetInstanceId().ToString();
                       this->control_channel->send_message(TestCommand::RECEIVED_OFFER);
                    }
                }
            }
        }
    }

    void BrakeEventReceived(){

        ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->brakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Callback: BrakeEvent: FreeSample: ")
                             << freeSample.Value();

        m_proxy->brakeEvent.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                if (f.Get() != nullptr)
                    {
                        if (!f->active)
                        {
                            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("NOT active");
                        }
                        else
                        {
                            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("active");
                        }
                        aubist::com_app::types::ByteArray l_dataVector = f->objectVector;
                        if (!l_dataVector.empty())
                        {
                            logMsg << m_logPrefix.c_str() << std::string("data: ");

                            for (auto b : l_dataVector)
                            {
                               logMsg << +b << std::string(" ");
                            }
                            this->control_channel->send_message(reinterpret_cast<const uint8_t*>(&l_dataVector[0]),l_dataVector.size());
                            logMsg.Flush();
                        }
                    }
                }, 3);
    }

    void parkingBrakeEventReceived() {
        ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->parkingBrakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Callback: ParkingBrake: FreeSample: ")
                             << freeSample.Value();

        m_proxy->parkingBrakeEvent.GetNewSamples(
              [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {

            if (f.Get() != nullptr) {
                if (!f->active) {
                    m_pLogger->LogInfo() << m_logPrefix.c_str()
                                         << std::string("NOT active");
                } else {
                    m_pLogger->LogInfo() << m_logPrefix.c_str()
                                         << std::string("active");
                }

                auto l_dataVector = f->objectVector;
                if (!l_dataVector.empty()) {
                    logMsg << m_logPrefix.c_str()
                           << std::string("data: ")
                           << +l_dataVector[0]
                           << std::string(", ");
                    this->control_channel->send_message(reinterpret_cast<const uint8_t*>(&l_dataVector[0]),l_dataVector.size());
                    logMsg.Flush();
                }
            }
        }, 1);

        freeSample = m_proxy->parkingBrakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Remaining: ")
                             << freeSample.Value();
    }
    /*!
     * \brief Callback Received when the Field Update Rate is changed.
     *
     * Callback Received when the Field Update Rate is changed.
     */

    void updateRateReceived() {
        ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->UpdateRate.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Callback: UpdateRate: FreeSample: ")
                             << freeSample.Value();

        m_proxy->UpdateRate.GetNewSamples(
              [this, &logMsg](ara::com::SamplePtr<uint32_t const> f) {

            if (f.Get() != nullptr) {
                logMsg << m_logPrefix.c_str()
                       << std::string(FIELDS_HEADER)
                       << std::string("Callback: Sample: ")
                       << static_cast<std::uint32_t>(*f);
                control_channel->send_message(*f);
            } else {
                logMsg << m_logPrefix.c_str()
                       << std::string("Callback: No Sample");
            }
            logMsg.Flush();

        }, 1);

        freeSample = m_proxy->UpdateRate.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Remaining: ")
                             << freeSample.Value();
    }

    /*!
     * \brief Callback Received when the Front Object Distance is is changed.
     *
     * Callback Received when the Field Front Object Distance is changed.
     */

    void frontObjectDistanceReceived() {
        ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->FrontObjectDistance.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Callback: FrontObjectDistance: FreeSample: ")
                             << freeSample.Value();

        m_proxy->FrontObjectDistance.GetNewSamples(
              [this, &logMsg](ara::com::SamplePtr<uint16_t const> f) {

            if (f.Get() != nullptr) {
                logMsg << m_logPrefix.c_str()
                       << std::string(FIELDS_HEADER)
                       << std::string("Callback: Sample: ")
                       << static_cast<std::uint16_t>(*f);
                control_channel->send_message(static_cast<uint16_t>(*f));
            } else {
                logMsg << m_logPrefix.c_str()
                       << std::string("Callback: No Sample");
            }
            logMsg.Flush();

        }, 1);

        freeSample = m_proxy->FrontObjectDistance.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Remaining: ")
                             << freeSample.Value();
    }

    void rearObjectDistanceReceived()
    {
        ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->RearObjectDistance.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Callback: RearObjectDistance: FreeSample: ")
                             << freeSample.Value();

        m_proxy->RearObjectDistance.GetNewSamples(
              [this, &logMsg](ara::com::SamplePtr<uint16_t const> f) {

            if (f.Get() != nullptr) {
                logMsg << m_logPrefix.c_str()
                       << std::string(FIELDS_HEADER)
                       << std::string("Callback: Sample: ")
                       << static_cast<std::uint16_t>(*f);
                control_channel->send_message(static_cast<uint16_t>(*f));
            } else {
                logMsg << m_logPrefix.c_str()
                       << std::string("Callback: No Sample");
            }
            logMsg.Flush();

        }, 1);

        freeSample = m_proxy->RearObjectDistance.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Remaining: ")
                             << freeSample.Value();
    }

    bool shouldQuit() const {return this->quit;}

 protected:
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    bool quit{false};
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uint32_t m_sync_count = 0;
    std::uint32_t m_async_count;
    std::uint32_t m_act_count;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::int16_t>  m_ud_min_500_500;
    std::uniform_int_distribution<std::uint16_t> m_ud_5_30;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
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
    void syncMethodCall();

    /*!
     * Subscribe to Update Rate Field.
     */
    void updateRateSubscription();

    /*!
     * Subscribe to Front Object Distance Field.
     */
    void frontObjectDistanceSubscription();

    /*!
     * Field Getter.
     */
    void fieldGetter();

    /*!
     * Field Setter.
     */
    void fieldSetter();
};
}  // namespace fusion


