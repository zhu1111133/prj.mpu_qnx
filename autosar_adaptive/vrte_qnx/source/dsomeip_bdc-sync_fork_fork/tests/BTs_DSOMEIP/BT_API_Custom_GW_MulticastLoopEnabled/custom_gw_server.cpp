#include "ara/core/initialization.h"
#include "ara/log/sync.h"
#include "com-someip/application.h"
#include "com-someip/message.h"
#include "com-someip/runtime_manager.h"
#include "serv_sock_utils.h"
#include "utils/Logger.hpp"

#include <atomic>
#include <chrono>
#include <getopt.h>
#include <signal.h>
#include <string.h>
#include <thread>

using namespace std::chrono_literals;
using Logger = com::utils::Logger;

std::atomic<bool> quit{false};
std::atomic<bool> quit2{false};
ara::com::someip::runtime_manager runtimeManager_;
static const char* kProcessId = "/COMSIPGATEWAY";
static std::shared_ptr<ara::com::someip::application> m_app;
static std::atomic<uint16_t> session_id_gw{5};
std::unique_ptr<sock_utils::ServSock> control_channel;
std::unique_ptr<sock_utils::ServSock> control_channel_client;

enum class TestCommand : char
{
    OFFER                    = '1',
    SEND_BRAKE_EVENT         = '2',
    SEND_PARKING_BRAKE_EVENT = '3',
    QUIT                     = 'Q',
};

enum class TestCommand2 : char
{
    FIND      = '1',
    SUBSCRIBE = '2',
    QUIT      = 'Q',
};

std::shared_ptr<ara::com::someip::message> init_message(uint16_t session_id,
                                                        uint16_t method_id,
                                                        ara::core::Vector<uint8_t> payload)
{
    std::shared_ptr<ara::com::someip::message> message = runtimeManager_.create_message();
    ara::com::someip::length_t payload_len{static_cast<ara::com::someip::length_t>(payload.size())};
    ara::com::someip::length_t header_len{8U};
    ara::com::someip::length_t length = payload_len + header_len;
    ara::core::Vector<uint8_t> m_msg(8 + 8 + payload.size());
    memcpy(m_msg.data() + 16, payload.data(), payload.size());
    message->set_message(std::move(m_msg));
    message->set_service_id(0x63);
    message->set_instance_id(0x13);
    if (method_id > 0x8000)
    {
        message->set_event_id(method_id);
    }
    else
    {
        message->set_method_id(method_id);
    }
    message->set_length(length);
    message->set_session_id(session_id);
    message->set_interface_version(0x01);
    message->set_return_code(ara::com::someip::e_return_code::E_OK);
    message->set_protocol_version(0x1);
    return message;
}

void execute_command_client(std::shared_ptr<ara::com::someip::application> app)
{
    char msg{};
    int rv = control_channel_client->get_message(&msg, 1);
    if (rv == -1)
    {
        return;
    }

    switch (static_cast<TestCommand2>(msg))
    {
    case TestCommand2::QUIT:
    {
        control_channel_client->send_message(TestCommand2::QUIT);
        quit2.store(true);
        break;
    }
    case TestCommand2::FIND:
    {
        Logger::GetInstance().LogInfo() << "Sending find.";
        ara::com::someip::availability_handler_t handler = [&](ara::com::someip::service_id_t service,
                                                               ara::com::someip::instance_id_t instance,
                                                               ara::com::someip::major_version_t major,
                                                               ara::com::someip::minor_version_t minor,
                                                               bool is_available,
                                                               bool is_expired) {
            (void)service;
            (void)instance;
            (void)major;
            (void)minor;
            (void)is_available;
            (void)is_expired;
            control_channel_client->send_message(is_available);
        };
        app->register_availability_handler(0x63, 19, handler, 1, 0, false);
        control_channel_client->send_message(TestCommand2::FIND);
        break;
    }
    case TestCommand2::SUBSCRIBE:
    {
        Logger::GetInstance().LogInfo() << " Send Subscribe eventgroup 0x01, 0x02.";
        app->subscribe(0x63, 19, 1, 0x8001);
        std::this_thread::sleep_for(5ms);
        app->subscribe(0x63, 19, 1, 0x8002);
        control_channel_client->send_message(TestCommand2::SUBSCRIBE);
        break;
    }
    default:
    {
        Logger::GetInstance().LogError() << "Unknown command!";
        exit(EXIT_FAILURE);
    }
    }
}

void execute_command(std::shared_ptr<ara::com::someip::application> app)
{
    char msg{};
    int rv = control_channel->get_message(&msg, 1);
    if (rv == -1)
    {
        return;
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::QUIT:
    {
        quit.store(true);
        control_channel->send_message(TestCommand::QUIT);
        break;
    }
    case TestCommand::OFFER:
    {
        Logger::GetInstance().LogInfo() << "Sending offer.";
        std::this_thread::sleep_for(100ms);
        app->offer_service(0x63, 19, 1, 0);
        control_channel->send_message(TestCommand::OFFER);
        break;
    }
    case TestCommand::SEND_BRAKE_EVENT:
    {
        Logger::GetInstance().LogInfo() << "Sending Brake event.";
        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT);
        ara::core::Vector<uint8_t> payload{0x01, 0x02, 0x03, 0x04};
        std::shared_ptr<ara::com::someip::message> message = init_message(session_id_gw.load(), 0x8001, payload);
        message->set_message_type(ara::com::someip::e_message_type::NOTIFICATION);
        app->send_message(message);
        session_id_gw++;
        break;
    }
    case TestCommand::SEND_PARKING_BRAKE_EVENT:
    {
        Logger::GetInstance().LogInfo() << "Sending Parking Brake event.";
        control_channel->send_message(TestCommand::SEND_PARKING_BRAKE_EVENT);
        ara::core::Vector<uint8_t> payload{0x04, 0x05, 0x06, 0x07};
        std::shared_ptr<ara::com::someip::message> message = init_message(session_id_gw.load(), 0x8002, payload);
        message->set_message_type(ara::com::someip::e_message_type::NOTIFICATION);
        app->send_message(message);
        session_id_gw++;
        break;
    }
    default:
    {
        Logger::GetInstance().LogError() << "Unknown command!";
        exit(EXIT_FAILURE);
    }
    }
}

void stop_app(std::shared_ptr<ara::com::someip::application> app)
{
    app->unregister_message_handler(0x63, 19, 1, 0x8002);
    app->unsubscribe(0x63, 19, 0x8002, 1);
    app->unregister_message_handler(0x63, 19, 1, 0x8001);
    app->unsubscribe(0x63, 19, 0x8001, 1);
    app->stop_offer_service(0x63, 19, 1, 0);

    runtimeManager_.delete_application(kProcessId);
}

void sig_handler(int sig)
{
    (void)sig;
    exit(0);
}

void message_handler_control(const std::shared_ptr<ara::com::someip::message>& message)
{
    Logger::GetInstance().LogDebug() << "length: " << message->get_length();
}

std::shared_ptr<ara::com::someip::application> init_app()
{
    auto app = runtimeManager_.create_application(kProcessId);
    if (app)
    {
        app->init();
        app->register_message_handler(0x63, 19, 1, 0x8001, message_handler_control);
        app->register_message_handler(0x63, 19, 1, 0x8002, message_handler_control);
        app->start();
    }
    return app;
}

int main(int argc, char* argv[])
{
    std::thread run_thread_control_channel(
        []() { control_channel = std::make_unique<sock_utils::ServSock>("192.168.111.10", 31338); });
    run_thread_control_channel.detach();
    control_channel_client = std::make_unique<sock_utils::ServSock>("192.168.111.10", 31337);

    signal(SIGINT, sig_handler);
    (void)argc;
    (void)argv;
    ara::core::Initialize();
    m_app = init_app();
    std::thread run_thread([]() {
        while (!quit.load())
        {
            execute_command(m_app);
        }
    });

    std::thread run_client_thread([]() {
        while (!quit2.load())
        {
            execute_command_client(m_app);
        }
    });
    if (run_client_thread.joinable())
    {
        run_client_thread.join();
    }
    if (run_thread.joinable())
    {
        run_thread.join();
    }
    stop_app(m_app);

    ara::core::Deinitialize();
    std::this_thread::sleep_for(50ms);
    return 0;
}
