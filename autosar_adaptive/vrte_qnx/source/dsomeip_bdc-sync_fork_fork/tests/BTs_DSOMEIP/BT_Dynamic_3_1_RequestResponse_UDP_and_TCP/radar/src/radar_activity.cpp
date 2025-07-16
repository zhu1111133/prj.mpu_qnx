#include "radar_activity.h"

#include "ara/core/future.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
using std::this_thread::sleep_for;
namespace radar
{
radarImp::~radarImp()
{
    m_finished = true;
    if (m_worker.joinable())
    {
        m_worker.join();
    }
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
        // Sleep for 1 secs.
        std::this_thread::sleep_for(std::chrono::seconds(1));

        // Adjusting position took too long, set success to false & deviate the
        // effective position.
        output.effective_position.x = target_position.x + m_ud_0_100(m_rand_eng);
        output.effective_position.y = target_position.y + m_ud_0_100(m_rand_eng);
        output.effective_position.z = target_position.z + m_ud_0_100(m_rand_eng);

        output.success = false;
    }
    else
    {
        // Adjusting position was successful, set success to true and show the
        // effective position.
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
        // Sleep for 1 secs.
        std::this_thread::sleep_for(std::chrono::seconds(1));
        // Calibration took too long, set result to false.
        output.result = false;
    }
    else
    {
        // Calibration was successful, set result to true.
        output.result = true;
    }

    // Set the promise value or raise the exception in case calibration went
    // wrong.
    ara::core::Promise<aubist::com_app::OutputCalibrate> promise;
    promise.set_value(std::move(output));

    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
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
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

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
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    control_channel->send_message(radar::TestCommand::START); // start the tests
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();

    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(radar::TestCommand::EXIT); // stop the tests
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar waiting for command");
    static uint8_t i = 0;
    char msg;
    control_channel->get_message(&msg, sizeof msg);

    switch (static_cast<radar::TestCommand>(msg))
    {
    case radar::TestCommand::EXIT:
    {
        quit = true;
        return;
    }
    case radar::TestCommand::SEND_OFFER:
    {
        // Offering Service.
        m_skeleton->OfferService();
        control_channel->send_message(radar::TestCommand::SEND_OFFER);
        break;
    }
    case TestCommand::SEND_REAR_OBJECT_DISTANCE:
    {
        control_channel->send_message(TestCommand::SEND_REAR_OBJECT_DISTANCE);
        std::uint16_t distance = m_ud_0_50(m_rand_eng);
        if (distance < m_object_limit)
        {
            m_skeleton->RearObjectDistance.Update(distance);
        }
        else
        {
            m_skeleton->RearObjectDistance.Update(-1);
        }
        break;
    }
    case radar::TestCommand::SEND_UPDATE_RATE:
    {
        m_update_rate = i * 1000;
        m_skeleton->UpdateRate.Update(m_update_rate);
        control_channel->send_message(radar::TestCommand::SEND_UPDATE_RATE);
        break;
    }
    case radar::TestCommand::SEND_FRONT_OBJECT_DISTANCE:
    {
        std::uint16_t distance = m_ud_0_50(m_rand_eng);
        if (distance < m_object_limit)
        {
            m_skeleton->FrontObjectDistance.Update(distance);
        }
        else
        {
            m_skeleton->FrontObjectDistance.Update(-1);
        }
        control_channel->send_message(radar::TestCommand::SEND_FRONT_OBJECT_DISTANCE);
        break;
    }
    default:
    {
        m_pLogger->LogError() << "Unknown command received from peer";
        break;
    }
    }
    i++;

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
}
} // namespace radar
