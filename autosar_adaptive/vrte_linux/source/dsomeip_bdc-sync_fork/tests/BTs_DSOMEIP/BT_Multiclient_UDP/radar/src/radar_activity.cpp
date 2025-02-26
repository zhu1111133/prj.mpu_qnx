#include "radar_activity.h"

#include "ara/core/future.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using std::this_thread::sleep_for;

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
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("adjust_count:") << m_adjust_count;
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

    // Method Data check
    uint32_t el_count = 0;
    for (auto el : target_position.objectVectorMethod)
    {
        if ((el_count & 0xff) != el)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("methodExecuteAdjust:ERROR el= ") << el;
            output.success = false;
            break;
        }
        el_count++;
    }

    // Method Data Length check
    if (el_count != 65536)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << std::string("methodExecuteAdjust:ERROR el_count= ") << el_count;
        output.success = false;
    }

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputAdjust1> radarImp::Adjust1(
    const aubist::com_app::types::Position target_position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust1");
    struct aubist::com_app::OutputAdjust1 output;
    output.success = true;

    uint32_t el_length = 16384;
    uint8_t el_chkdat  = 0x55;
    uint8_t el_dat     = 0;
    uint32_t el_count  = 0;

    if (target_position.x == 0x10203040)
    {
        el_length = 65536; // 0x10000
    }
    else
    {
        el_length = 0x0fa000; // 1024000
    }
    m_pLogger->LogError() << m_logPrefix.c_str() << std::string("methodExecuteAdjust1:target_position.x:")
                          << target_position.x << std::string("methodExecuteAdjust1:len:") << el_length;

    // Method Data check
    for (uint8_t el : target_position.objectVectorMethod)
    {
        if (target_position.x == 0x10203040)
        {
            el_chkdat = static_cast<unsigned char>(el);
            el_dat    = static_cast<unsigned char>(el_count);
        }
        else
        {
            el_chkdat = 0x55;
            el_dat    = el;
        }

        if ((el_dat & 0xff) != el_chkdat)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("methodExecuteAdjust1:ERROR chk:") << el_chkdat
                                  << std::string(" dat:") << el_dat;
            output.success = false;
            break;
        }
        el_count++;
    }

    // Method Data Length check
    if (el_count != el_length)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << std::string("methodExecuteAdjust1:ERROR len:") << el_length
                              << std::string("methodExecuteAdjust1:ERROR count:") << el_count;
        output.success = false;
    }

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust1> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputAdjust2> radarImp::Adjust2(
    const aubist::com_app::types::Position target_position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust2");
    struct aubist::com_app::OutputAdjust2 output;
    output.success = true;

    // Method Data check
    uint32_t el_count = 0;
    for (auto el : target_position.objectVectorMethod)
    {
        if ((el & 0xff) != 0xAA)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("methodExecuteAdjust2:ERROR el= ") << el;
            output.success = false;
            break;
        }
        el_count++;
    }

    // Method Data Length check
    if (el_count != 16384)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << std::string("methodExecuteAdjust2:ERROR el_count= ")
                              << el_count;
        output.success = false;
    }

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust2> promise;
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

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.12", 31337);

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

    control_channel->send_message(TestCommand::START_SERVER);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(TestCommand::EXIT_SERVER);
}

void RadarActivity::act() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("radar waiting for command");

    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);
    if(rv == -1)
    {
        sleep_for(std::chrono::milliseconds(16));
        return;
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT_SERVER); // EXIT is also used for errors
        return;
    }
    static uint8_t i = 0;

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT_SERVER:
    {
        quit = true;
        return;
    }
    case TestCommand::SEND_BRAKE_EVENT:
    {
        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT);
        auto allocation_result = m_skeleton->brakeEvent.Allocate();
        if (!allocation_result) {
            m_pLogger->LogError() << m_logPrefix.c_str() << "brakeEvent allocation failed with error: " << allocation_result.Error();
        } else
        {
            auto l_sampleRadar = std::move(allocation_result).Value();

            // write data
            l_sampleRadar->active = true;
            l_sampleRadar->objectVector.push_back(0x10);
            l_sampleRadar->objectVector.push_back(0x20);
            l_sampleRadar->objectVector.push_back(0x30);
            l_sampleRadar->objectVector.push_back(0x40);
            l_sampleRadar->objectVector.push_back(i);

            // send sample
            auto send_result = m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
            if (send_result)
            {
                m_pLogger->LogInfo() << m_logPrefix.c_str() << "brakeEvent sent";
            }
            else
            {
                m_pLogger->LogError() << m_logPrefix.c_str()
                                      << "brakeEvent.Send failed with error: " << send_result.Error();
            }
            i++;
        }
        break;
    }
    case TestCommand::SEND_OFFER:
    {
        // Offering Service.
        control_channel->send_message(TestCommand::SEND_OFFER);
        m_skeleton->OfferService();
        break;
    }
    case TestCommand::SEND_PARKING_BRAKE_EVENT:
    {
        control_channel->send_message(TestCommand::SEND_PARKING_BRAKE_EVENT);
        auto pb_allocation_result = m_skeleton->parkingBrakeEvent.Allocate();
        if (!pb_allocation_result) {
            m_pLogger->LogError() << "parkingBrakeEvent allocation failed with error: " << pb_allocation_result.Error();
        } else {
            auto l_sampleParkingBrake = std::move(pb_allocation_result).Value();
            l_sampleParkingBrake->active = true;
            l_sampleParkingBrake->objectVector.push_back(
                static_cast<unsigned char>(static_cast<unsigned char>(255) - static_cast<unsigned char>(i)));

            // send sample
            auto send_result = m_skeleton->parkingBrakeEvent.Send(std::move(l_sampleParkingBrake));
            if (send_result) {
                m_pLogger->LogInfo() << "parkingBrakeEvent sent";
            } else {
                m_pLogger->LogError() << "parkingBrakeEvent.Send failed with error: " << send_result.Error();
            }
            i++;
        }
        break;
    }
    case TestCommand::SEND_UPDATE_RATE:
    {
        control_channel->send_message(TestCommand::SEND_UPDATE_RATE);
        // Update Field Value and send notification.
        m_update_rate = i * 1000;
        m_skeleton->UpdateRate.Update(m_update_rate);
        i++;
        break;
    }
    case TestCommand::SEND_FRONT_OBJECT_DISTANCE:
    {
        control_channel->send_message(TestCommand::SEND_FRONT_OBJECT_DISTANCE);
        std::uint16_t distance = m_ud_0_50(m_rand_eng);
        if (distance < m_object_limit) {
            m_skeleton->FrontObjectDistance.Update(distance);
        } else {
            m_skeleton->FrontObjectDistance.Update(-1);
        }
        break;
    }
    default:
    {
        m_pLogger->LogError() << "Unknown command from control channel";
        break;
    }
    }

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
} // namespace radar
