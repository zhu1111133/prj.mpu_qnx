#include "radar_activity.h"

#include "ara/core/future.h"
#include "client_sock_utils.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

static std::unique_ptr<sock_utils::ClientSock> control_channel;

namespace radar
{
void radarImp::FireAndForget(const aubist::com_app::types::Position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::FireAndForget");
}

ara::core::Future<aubist::com_app::OutputAdjust> radarImp::Adjust(const aubist::com_app::types::Position target_position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust");
    struct aubist::com_app::OutputAdjust output;

    // Increment the counter.
    m_adjust_count++;

    // Show the target position.

    // Introduce a delay.
    if ((m_adjust_count % 7) == 0)
    {
        // Sleep for 10 secs.
        std::this_thread::sleep_for(std::chrono::seconds(10));

        // Adjusting position took too long, set success to false & deviate the effective position.
        output.effective_position.x = target_position.x + m_ud_0_100(m_rand_eng);
        output.effective_position.y = target_position.y + m_ud_0_100(m_rand_eng);
        output.effective_position.z = target_position.z + m_ud_0_100(m_rand_eng);

        output.success = false;
    }
    else
    {
        // Adjusting position was successful, set success to true and show the effective position.
        output.effective_position.x = target_position.x;
        output.effective_position.y = target_position.y;
        output.effective_position.z = target_position.z;

        output.success = true;
    }

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputCalibrate> radarImp::Calibrate(const aubist::com_app::types::calibConfig,
                                                                        const aubist::com_app::types::FusionVariant)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::methodExecuteCalibrate");
    aubist::com_app::OutputCalibrate output;

    // Increment the counter.
    m_calibrate_count++;

    // Introduce a delay.
    if ((m_calibrate_count % 8) == 0)
    {
        // Sleep for 10 secs.
        std::this_thread::sleep_for(std::chrono::seconds(10));

        // Calibration took too long, set result to false.
        output.result = false;
    }
    else
    {
        // Calibration was successful, set result to true.
        output.result = true;
    }

    // Set the promise value or raise the exception in case calibration went wrong.
    ara::core::Promise<aubist::com_app::OutputCalibrate> promise;
    promise.set_value(std::move(output));

    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    ara::com::InstanceIdentifier l_instance("19");
    m_skeleton.reset(new radarImp(l_instance));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
}

ara::core::Future<std::uint32_t> RadarActivity::getUpdateRate()
{
    m_update_rate = 0x00112233; // m_ud_0_100(m_rand_eng);

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(m_update_rate));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::getRearObjectDistance()
{
    std::uint16_t distance = 0x0011; // m_ud_0_50(m_rand_eng);

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(distance));
    return promise.get_future();
}

ara::core::Future<std::uint32_t> RadarActivity::setUpdateRate(std::uint32_t field)
{
    m_update_rate = field;

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::setObjectDetectionLimit(std::uint16_t field)
{
    m_object_limit = field;

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

template<typename T>
constexpr auto to_char(T test_state) -> typename std::underlying_type_t<T>
{
    return static_cast<typename std::underlying_type_t<T>>(test_state);
}

void RadarActivity::get_message(enum TestState* current_state)
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("get_message()");

    char msg;
    unsigned int timeout = 30;
    int result           = control_channel->get_message_timeout(&msg, 1, timeout);
    if (result > 0)
    {
        *current_state = static_cast<TestState>(msg);
    }
    else
    {
        throw std::invalid_argument("Failed to receive test status from peer");
    }
}

void RadarActivity::send_event()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("send_event()");

    auto allocation_result = m_skeleton->brakeEvent.Allocate();
    if (!allocation_result)
    {
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << "brakeEvent allocation failed with error: " << allocation_result.Error();
    }
    else
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("set l_sampleRadar");
        auto l_sampleRadar    = std::move(allocation_result).Value();
        l_sampleRadar->active = true;
        l_sampleRadar->objectVector.push_back(0x10);
        l_sampleRadar->objectVector.push_back(0x20);
        l_sampleRadar->objectVector.push_back(0x30);
        l_sampleRadar->objectVector.push_back(0x40);
        l_sampleRadar->objectVector.push_back(0x01);
        m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
    }
}

void RadarActivity::send_notification()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("send_notification()");
    m_update_rate = 1000;
    m_skeleton->UpdateRate.Update(m_update_rate);
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Init cached version of the Update Rate field.
    control_channel     = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);
    this->m_update_rate = 0;

    // Register Field Getters.
    m_skeleton->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

    m_skeleton->RearObjectDistance.RegisterGetHandler([this]() { return this->getRearObjectDistance(); });

    // Register Field Setters.
    m_skeleton->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });

    m_skeleton->ObjectDetectionLimit.RegisterSetHandler(
        [this](const std::uint16_t& val) { return this->setObjectDetectionLimit(val); });

    // Initialize Fields Values before Offering Service.
    m_skeleton->UpdateRate.Update(0);
    m_skeleton->FrontObjectDistance.Update(0);
    m_skeleton->RearObjectDistance.Update(0);
    m_skeleton->ObjectDetectionLimit.Update(0);

    // Offering Service.
    m_skeleton->OfferService();
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService.
    m_skeleton->StopOfferService();
}

void RadarActivity::act()
{
    static TestState state{};
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar");

    get_message(&state);
    switch (state)
    {
    case TestState::CALL_OFFER_SERVICE:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "CALL_OFFER_SERVICE";
        m_skeleton->OfferService();
    }
    break;

    case TestState::SEND_EVENT:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "SEND_EVENT";
        send_event();
    }
    break;

    case TestState::SEND_NOTIFICATION:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "SEND_NOTIFICATION";
        send_notification();
    }
    break;

    case TestState::CALL_STOP_OFFER_SERVICE:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "CALL_STOP_OFFER_SERVICE";
        m_skeleton->StopOfferService();
    }
    break;

    case TestState::SEND_NOTIFICATION_IS_FAIL:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "SEND_NOTIFICATION_IS_FAIL";
        constexpr char reply[1] = {to_char(TestState::SEND_NOTIFICATION_IS_FAIL)};
        control_channel->send_message(&reply[0], 1);

        send_event();
        // wait for receive timeout(5s) on side Scapy.
        std::this_thread::sleep_for(std::chrono::seconds(5));

        send_notification();
        // wait for receive timeout(5s) on side Scapy.
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
    break;

    case TestState::WAIT_SUBSCRIBE_TTL_EXPIRE:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "WAIT_SUBSCRIBE_TTL_EXPIRE";
        // wait for Subscribe ttl expire timeout(10s).
        std::this_thread::sleep_for(std::chrono::seconds(10));
    }
    break;

    case TestState::WAIT_OFFER_SERVICE_TTL_EXPIRE:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "WAIT_OFFER_SERVICE_TTL_EXPIRE";
        // The OfferService ttl is set to 60s and it about 30s have already passed. So wait 30s.
        std::this_thread::sleep_for(std::chrono::seconds(30));
    }
    break;

    default:
        break;
    }
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
} // namespace radar
