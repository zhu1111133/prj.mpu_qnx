#include "ara/log/logger.h"
#include "aubist/com_app/servicecontrol_common.h"
#include "aubist/com_app/servicecontrol_skeleton.h"
#include "aubist/com_app/testmultiserviceinstance_common.h"
#include "aubist/com_app/testmultiserviceinstance_skeleton.h"

#include <memory>
#include <random>
#include <string>

namespace radar
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";
std::atomic<std::uint8_t> m_eventValue{0};

class IServiceControllerSkeletonImpl : public aubist::com_app::skeleton::ServiceControlSkeleton
{
public:
    IServiceControllerSkeletonImpl(const ara::com::InstanceIdentifier& f_instance,
                                   ara::com::InstanceIdentifier& t_instanceID)
        : aubist::com_app::skeleton::ServiceControlSkeleton(f_instance), testMultiServiceInstanceSkeleton(t_instanceID)
    {
    }

    ~IServiceControllerSkeletonImpl()
    {
        m_finished = true;
        m_worker.join();
    }

    ara::core::Future<aubist::com_app::OutputOfferServiceControl> OfferServiceControl()
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("offerServiceControl - OfferService");
        testMultiServiceInstanceSkeleton.OfferService();

        aubist::com_app::OutputOfferServiceControl output;
        output.result = true;
        ara::core::Promise<aubist::com_app::OutputOfferServiceControl> promise;
        promise.set_value(std::move(output));

        return promise.get_future();
    }

    ara::core::Future<aubist::com_app::OutputSendEventControl> SendEventControl(const uint8_t value)
    {
        // update the event value
        m_eventValue = value;
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("SendEventControl - value:") << value;

        aubist::com_app::OutputSendEventControl output;
        output.result = true;
        ara::core::Promise<aubist::com_app::OutputSendEventControl> promise;
        promise.set_value(std::move(output));

        // send Event1
        testMultiServiceInstanceSkeleton.Event1.Send(value);

        return promise.get_future();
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
    aubist::com_app::skeleton::TestMultiServiceInstanceSkeleton testMultiServiceInstanceSkeleton;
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

protected:
    std::uint32_t m_act_count;

    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    std::unique_ptr<ara::log::Logger> m_pLogger;

    /*!
     * \brief A pointer to the skeleton object.
     */
    std::unique_ptr<aubist::com_app::skeleton::ServiceControlSkeleton> m_ServiceControllerPrimarySkeleton;
    std::unique_ptr<aubist::com_app::skeleton::ServiceControlSkeleton> m_ServiceControllerSecondarySkeleton;
};
} // namespace radar
