#include <string>
#include <random>
#include <memory>

#include "ara/log/logger.h"

#include "aubist/com_app/radarswcinterface_skeleton.h"
#include "aubist/com_app/radarswcinterface_common.h"

namespace radar
{

class radarImp : public aubist::com_app::skeleton::RadarSwcInterfaceSkeleton {
 public:
    radarImp(
        const ara::com::InstanceIdentifier& f_instance) :
            aubist::com_app::skeleton::RadarSwcInterfaceSkeleton(f_instance) {
    }
    ~radarImp() {
        m_finished = true;
        m_worker.join();
    }

 protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

 private:
    void ProcessRequests();
    bool checkConfigString(const std::string&);
    std::atomic<bool> m_finished { false };
    std::thread m_worker;
    std::uint32_t m_adjust_count = 0;
};

class RadarActivity {
 public:
    RadarActivity(ara::core::String logPrefix);
    ~RadarActivity();

    /*!
     *  \brief Initializes radar activity.
     *
     *  Initializes radar activity. This is called during initialization of the runtime.
     */
    void init();

     /*!
     *  \brief deInitializes radar activity.
     *
     *  deInitializes radar activity. This is called during deinitialization of the runtime.
     */
    void deinit();

    /*!
     *  \brief Runs radar activity.
     *
     *  Executable unit triggered to perform radar activity.
     */
    void act();

 protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    std::unique_ptr<ara::log::Logger> m_pLogger;

    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton> m_skeleton;
};
}  // namespace radar
