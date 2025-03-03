#include <mutex>
#include <string>
#include <random>

#include "ara/log/logger.h"

#include "ara/core/future.h"
#include "aubist/com_app/radarswcinterface_proxy.h"

namespace fusion
{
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
                    if (19 == static_cast<std::uint32_t>(it.GetInstanceId())) {
                       m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                       m_pLogger->LogInfo() << m_logPrefix.c_str()
                                     << std::string("Created proxy from handle with instance: ")
                                     << it.GetInstanceId().ToString();
                    }
                }
            }
        }
    }

 protected:
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uint32_t m_act_count;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose));
    ara::com::FindServiceHandle m_handle;
};
}  // namespace fusion
