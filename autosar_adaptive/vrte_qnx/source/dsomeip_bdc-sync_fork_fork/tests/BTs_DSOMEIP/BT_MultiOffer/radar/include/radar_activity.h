#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_common.h"
#include "aubist/com_app/radarswcinterface_skeleton.h"
#include "client_sock_utils.h"

#include <memory>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

namespace radar
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

enum class TestCommand : char
{
    START            = 'S',
    SEND_OFFER       = '0',
    SEND_BRAKE_EVENT = '6',
    EXIT             = 'E'
};

class radarImp : public aubist::com_app::skeleton::RadarSwcInterfaceSkeleton
{
public:
    radarImp(const ara::com::InstanceIdentifier& f_instance)
        : aubist::com_app::skeleton::RadarSwcInterfaceSkeleton(f_instance)
    {
    }
    ~radarImp()
    {
        m_finished = true;
        if (m_worker.joinable())
        {
            m_worker.join();
        }
    }
protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

private:
    std::atomic<bool> m_finished{false};
    std::thread m_worker;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;
};

class RadarActivity
{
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
    bool shouldQuit() const { return this->quit;}

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;

    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};

    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton> m_skeleton;
    std::uint32_t m_update_rate;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_50;
    void flushLogger();
};
} // namespace radar
