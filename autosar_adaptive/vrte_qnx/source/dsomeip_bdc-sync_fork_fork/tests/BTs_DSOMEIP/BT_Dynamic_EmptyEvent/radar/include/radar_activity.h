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

enum class TestCommand : char
{
    START            = 'S',
    SEND_OFFER       = '1',
    SEND_EMPTY_EVENT = '2',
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
    void ProcessRequests();
    bool checkConfigString(const std::string&);
    std::atomic<bool> m_finished{false};
    std::thread m_worker;
    std::uint32_t m_adjust_count = 0;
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

    bool shouldQuit() const
    {
        return this->quit;
    }

    void flushLogger();

protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;

    /*!
     * Override the field Update Rate Getter, to be registered by RegisterGet.
     */
    ara::core::Future<aubist::com_app::types::EmptyStruct> getEmptyField();

    /*!
     * Override the field Update Rate Setter, to be registered by RegisterSet.
     */
    ara::core::Future<aubist::com_app::types::EmptyStruct> setEmptyField(aubist::com_app::types::EmptyStruct field);
    
    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton> m_skeleton;

    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};
};
} // namespace radar
