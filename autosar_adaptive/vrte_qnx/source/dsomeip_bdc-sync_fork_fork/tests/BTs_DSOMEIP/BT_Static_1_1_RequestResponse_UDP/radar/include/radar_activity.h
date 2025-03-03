#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_common.h"
#include "aubist/com_app/radarswcinterface_skeleton.h"
#include "client_sock_utils.h"

#include <random>

#ifndef EVENT_DRIVEN
#define EVENT_DRIVEN
#endif

namespace radar
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

enum class TestCommand : char
{
    START = 'S',
    SEND_OFFER = '1',
    EXIT = 'E'
};

class radarImp : public aubist::com_app::skeleton::RadarSwcInterfaceSkeleton {
 public:
    explicit radarImp(
        const ara::com::InstanceIdentifier& f_instance) :
            aubist::com_app::skeleton::RadarSwcInterfaceSkeleton(f_instance) {
    }
    ~radarImp() override;
    void FireAndForget(aubist::com_app::types::Position target_position) override;
    ara::core::Future<aubist::com_app::OutputAdjust> Adjust(aubist::com_app::types::Position target_position) override;
    ara::core::Future<aubist::com_app::OutputCalibrate> Calibrate(aubist::com_app::types::calibConfig configuration,
                                                                    aubist::com_app::types::FusionVariant variant) override;

 protected:
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(ara::log::CreateLogger("RADARIMP", "radar's radarImp class", ara::log::LogLevel::kVerbose));

 private:
    std::atomic<bool> m_finished { false };
    std::thread m_worker;
    std::uint32_t m_adjust_count = 0;
    std::uint32_t m_calibrate_count = 0;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::uint16_t> m_ud_0_100;
};

class RadarActivity {
 public:
    explicit RadarActivity(ara::core::String logPrefix);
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

    bool shouldQuit() const { return this->quit; }

 protected:
    bool quit{false};
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose));

    /*!
     * Override the field Update Rate Getter, to be registered by RegisterGet.
     */
    ara::core::Future<std::uint32_t> getUpdateRate();

    /*!
     * Override the field RearObjectDistance Getter, to be registered by RegisterGet.
     */
    ara::core::Future<std::uint16_t> getRearObjectDistance();

    /*!
     * Override the field Update Rate Setter, to be registered by RegisterSet.
     */
    ara::core::Future<std::uint32_t> setUpdateRate(std::uint32_t field);

    /*!
     * Override the field RearObjectDistance Setter, to be registered by RegisterSet.
     */
    ara::core::Future<std::uint16_t> setObjectDetectionLimit(std::uint16_t field);

    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::RadarSwcInterfaceSkeleton> m_skeleton;
    std::uint32_t m_update_rate;
    std::uint16_t m_object_limit;
};
}  // namespace radar
