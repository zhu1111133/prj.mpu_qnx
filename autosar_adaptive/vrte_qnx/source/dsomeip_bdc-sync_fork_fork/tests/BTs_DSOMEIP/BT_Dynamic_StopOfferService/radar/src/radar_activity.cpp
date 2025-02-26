#include "radar_activity.h"

#include "ara/core/future.h"
#include "ara/log/sync.h"
#include "client_sock_utils.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using namespace std::chrono_literals;

#define FLUSH(log_obj, args) \
    {                        \
        log_obj args;        \
        log_obj.Flush();     \
        ara::log::Sync();    \
    }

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
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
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

void RadarActivity::init()
{
    FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("enter init()"));
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    // Init cached version of the Update Rate field.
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
    FLUSH(m_pLogger->LogInfo(), << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()"));

    // StopOfferService
    m_skeleton->StopOfferService();
}

enum class TestState : char
{
    SENDING_EVENTS      = '0',
    EVENTS_SENT         = '1',
    EVENTS_RECEIVED     = '2',
    SENT_STOP_OFFER     = '3',
    RECEIVED_STOP_OFFER = '4',
    SENT_OFFER          = '5'
};

template<typename T>
constexpr auto to_char(T test_state) -> typename std::underlying_type_t<T>
{
    return static_cast<typename std::underlying_type_t<T>>(test_state);
}

void RadarActivity::act()
{
    static TestState state{TestState::SENDING_EVENTS};
    static uint8_t i      = 0;
    static uint8_t sent_i = 0;

    FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("radar"))

    static bool sent_brake{false};
    static bool sent_parking_brake{false};

    FLUSH(m_pLogger->LogInfo(),
          << "state"
          << "i"
          << "sent_i"
          << "sent_brake"
          << "sent_parking_brake"
          << "offering")
    FLUSH(m_pLogger->LogInfo(), << to_char(state) << i << sent_i << sent_brake << sent_parking_brake)

    switch (state)
    {
    case TestState::SENDING_EVENTS:
    {
        FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("sending events"));
        if (sent_brake && sent_parking_brake)
        {
            FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("events sent"))

            constexpr char msg_sent_events[1] = {to_char(TestState::EVENTS_SENT)};
            control_channel->send_message(&msg_sent_events[0], 1);
            state = TestState::EVENTS_SENT;
            FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("sent EVENTS_SENT on control channel"))
        }
    }
    break;
    case TestState::EVENTS_SENT:
    {
        // Workaround on problem with immediately sending events.
        if (0 == sent_i)
        {
            sent_i = i;
            return;
        }

        if (i > sent_i + 2)
        {
            char msg;
            control_channel->get_message(&msg, 1);

            if (msg == to_char(TestState::EVENTS_RECEIVED))
            {
                state = TestState::EVENTS_RECEIVED;
            }
            else
            {
                FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("wrong value received"));
                throw std::invalid_argument("Wrong test state received from peer");
            }
        }
    }
    break;
    case TestState::EVENTS_RECEIVED:
    {
        FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("events received"));
        FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "Stop Offer Service");
        m_skeleton->StopOfferService();

        constexpr char reply[1] = {to_char(TestState::SENT_STOP_OFFER)};
        control_channel->send_message(&reply[0], 1);
        state = TestState::SENT_STOP_OFFER;
        FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "Sent stop offer");
    }
    break;
    case TestState::SENT_STOP_OFFER:
    {
        char msg;
        control_channel->get_message(&msg, 1);
        if (msg == to_char(TestState::RECEIVED_STOP_OFFER))
        {
            state = TestState::RECEIVED_STOP_OFFER;

            FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "Restart Offer Service");
            m_skeleton->OfferService();
        }
        else
        {
            FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("wrong value received"));
            throw std::invalid_argument("Wrong test state received from peer");
        }
    }
    break;
    case TestState::RECEIVED_STOP_OFFER:
    {
    }
    break;
    default:
    {
    }
    break;
    }

    // allocate sample
    auto allocation_result = m_skeleton->brakeEvent.Allocate();
    if (!allocation_result)
    {
        FLUSH(m_pLogger->LogError(),
              << m_logPrefix.c_str() << "brakeEvent allocation failed with error: " << allocation_result.Error());
    }
    else
    {
        auto l_sampleRadar = std::move(allocation_result).Value();

        // write data
        if (i % 5 == 0)
        {
            l_sampleRadar->active = true;
        }
        l_sampleRadar->objectVector.push_back(0x10);
        l_sampleRadar->objectVector.push_back(0x20);
        l_sampleRadar->objectVector.push_back(0x30);
        l_sampleRadar->objectVector.push_back(0x40);
        l_sampleRadar->objectVector.push_back(i);

        // send sample
        auto send_result = m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
        if (send_result)
        {
            FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "brakeEvent sent");
            sent_brake = true;
        }
        else
        {
            FLUSH(m_pLogger->LogError(),
                  << m_logPrefix.c_str() << "brakeEvent.Send failed with error: " << send_result.Error());
        }
    }

    // same for parking brake
    auto pb_allocation_result = m_skeleton->parkingBrakeEvent.Allocate();
    if (!pb_allocation_result)
    {
        FLUSH(m_pLogger->LogError(),
              << "parkingBrakeEvent allocation failed with error: " << pb_allocation_result.Error());
    }
    else
    {
        auto l_sampleParkingBrake = std::move(pb_allocation_result).Value();

        if (i % 5 != 0)
        {
            l_sampleParkingBrake->active = true;
        }
        l_sampleParkingBrake->objectVector.push_back(
            static_cast<unsigned char>(static_cast<unsigned char>(255) - static_cast<unsigned char>(i)));

        // send sample
        auto send_result = m_skeleton->parkingBrakeEvent.Send(std::move(l_sampleParkingBrake));
        if (send_result)
        {
            FLUSH(m_pLogger->LogInfo(), << "parkingBrakeEvent sent");
            sent_parking_brake = true;
        }
        else
        {
            FLUSH(m_pLogger->LogError(), << "parkingBrakeEvent.Send failed with error: " << send_result.Error());
        }
    }

    m_update_rate = i * 1000;
    m_skeleton->UpdateRate.Update(m_update_rate);

    std::uint16_t distance = m_ud_0_50(m_rand_eng);
    if (distance < m_object_limit)
    {
        m_skeleton->FrontObjectDistance.Update(distance);
    }
    else
    {
        m_skeleton->FrontObjectDistance.Update(-1);
    }

    i++;
}
} // namespace radar
