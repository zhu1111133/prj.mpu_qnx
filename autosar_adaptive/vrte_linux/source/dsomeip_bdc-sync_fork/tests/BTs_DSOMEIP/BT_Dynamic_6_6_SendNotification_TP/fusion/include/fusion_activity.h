#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <random>

#include "ara/log/logger.h"

#include "ara/core/future.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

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
    SEND_FIND = '0',
    RECEIVED_OFFER = '1',
    SEND_SUBSCRIBE = '2',
    SEND_UNSUBSCRIBE = '3',
    TP_OK = '4',
    EXIT = 'E'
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
        ara::com::FindServiceHandle)
    {
        for (const auto& it : handles) {
            m_pLogger->LogInfo() << m_logPrefix.c_str()
                                 << std::string("Instance ")
                                 << it.GetInstanceId().ToString()
                                 << std::string(" is available");
        }
        if (!handles.empty()) {
            std::lock_guard<std::mutex> lock(m_proxy_mutex);
            if (nullptr == m_proxy) {
                for (auto it : handles) {
                    //Search for Service instance Id is 19. If found, create proxy Object accordingly.
                    if ( 19 == static_cast<std::uint32_t>(it.GetInstanceId())) {
                       m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                       m_pLogger->LogInfo() << m_logPrefix.c_str()
                                     << std::string("Created proxy from handle with instance: ")
                                     << it.GetInstanceId().ToString();
                       control_channel->send_message(TestCommand::RECEIVED_OFFER);
                    }
                }
            }
        }
    }

    void BrakeEventReceived()
    {
        ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy->brakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: BrakeEvent: FreeSample: ")
                             << freeSample.Value();

        static_cast<void>(m_proxy->brakeEvent.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                if (f.Get() != nullptr)
                {
                    bool isCorrect = true;
                    if (!f->active)
                    {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("NOT active");
                    }
                    else
                    {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("active");
                    }
                    auto &l_dataVector = f->objectVector;

                    if (!l_dataVector.empty())
                    {
                        logMsg << m_logPrefix.c_str() << std::string("data: ");

                        for (auto b : l_dataVector)
                        {
                            logMsg << +b << std::string(" ");
                        }
                        m_pLogger->LogDebug() << m_logPrefix << "data size: " << l_dataVector.size();
                        for(size_t i = 0U; i < l_dataVector.size() - 5U; i++)
                        {
                            if(l_dataVector[i + 5U] != static_cast<uint8_t>(i % 0x100U))
                            {
                                isCorrect = false;
                                break;
                            }
                        }
                        logMsg.Flush();
                    }
                    else
                    {
                        isCorrect = false;
                    }
                    control_channel->send_message(isCorrect ? TestCommand::TP_OK : TestCommand::EXIT);
                }
            },
            3U));
    }

    bool shouldQuit() const { return this->quit; }

 protected:
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    bool quit{false};
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uniform_int_distribution<std::int16_t>  m_ud_min_500_500;
    std::uniform_int_distribution<std::uint16_t> m_ud_5_30;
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
