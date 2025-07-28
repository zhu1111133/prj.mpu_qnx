#include "ara/core/initialization.h"
#include "client_sock_utils.h"
#include "com-someip/application.h"
#include "com-someip/message.h"
#include "com-someip/runtime_manager.h"
#include "utils/Logger.hpp"

#include <atomic>
#include <chrono>
#include <signal.h>
#include <thread>
#include <cstring>

using namespace std::chrono_literals;
using Logger = com::utils::Logger;

std::unique_ptr<sock_utils::ClientSock> control_channel;
std::atomic<bool> quit{false};
ara::com::someip::runtime_manager runtimeManager_;
static const char* kProcessId = "/COMSIPGATEWAY";
static std::atomic<uint16_t> session_id_gw{5};
static std::shared_ptr<ara::com::someip::application> m_app;

enum class TestCommand : char
{
    START                    = 'S',
    SEND_BRAKE_EVENT         = '1',
    SEND_PARKING_BRAKE_EVENT = '2',
    SEND_50_EVENTS           = '3',
    SEND_OFFER               = '5',
    EXIT                     = 'E',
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

void execute_command(std::shared_ptr<ara::com::someip::application> app)
{
    char msg{0};
    int rv = control_channel->get_message(&msg, 1);
    if (rv == -1)
    {
        return;
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::SEND_OFFER:
    {
        Logger::GetInstance().LogInfo() << "Sending offer.";
        app->offer_service(0x63, 19, 1, 0);
        control_channel->send_message(TestCommand::SEND_OFFER);
        break;
    }
    case TestCommand::EXIT:
    {
        Logger::GetInstance().LogInfo() << "Exiting.";
        control_channel->send_message(TestCommand::EXIT);
        quit.store(true);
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
    case TestCommand::SEND_50_EVENTS:
    {
        control_channel->send_message(TestCommand::SEND_50_EVENTS);
        ara::core::Vector<uint8_t> payload{0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
        std::vector<std::shared_ptr<ara::com::someip::message>> messages;
        uint16_t sess_id = session_id_gw;
        for (int i = 0; i < 50; i++)
        {
            std::shared_ptr<ara::com::someip::message> msg = init_message(sess_id++, 0x8001, payload);
            msg->set_message_type(ara::com::someip::e_message_type::NOTIFICATION);
            messages.emplace_back(msg);
        }
        std::vector<std::thread> threads;
        for (auto& msg : messages)
        {
            threads.emplace_back([&msg, &app]() { app->send_message(msg); });
        }
        for (std::thread& th : threads)
        {
            if (th.joinable())
            {
                th.join();
            }
        }

        break;
    }
    default:
    {
        Logger::GetInstance().LogError() << "Unknown command!";
        break;
    }
    }
}

void message_handler(const std::shared_ptr<ara::com::someip::message>& message)
{
    Logger::GetInstance().LogInfo() << "GOT MESSAGE REQUEST FOR service ID " << message->get_service_id()
                                    << " event ID " << message->get_event_id() << " instance ID "
                                    << message->get_instance_id() << " method ID " << message->get_method_id()
                                    << " length " << message->get_length();

    control_channel->send_message(message->get_method_id());
}

void message_handler_getter(const std::shared_ptr<ara::com::someip::message>& message)
{
    Logger::GetInstance().LogInfo() << "GOT MESSAGE REQUEST FOR GETTER";
    std::shared_ptr<ara::com::someip::message> msg = runtimeManager_.create_message();
    ara::core::Vector<uint8_t> payload{0x00, 0x01};
    ara::com::someip::length_t payload_len{static_cast<ara::com::someip::length_t>(payload.size())};
    ara::com::someip::length_t header_len{8U};
    ara::com::someip::length_t length = payload_len + header_len;

    ara::core::Vector<uint8_t> message_vector(8 + 8 + payload.size());
    memcpy(message_vector.data() + 16, payload.data(), payload.size());
    msg->set_message(std::move(message_vector));

    msg->set_service_id(message->get_service_id());
    msg->set_instance_id(message->get_instance_id());
    msg->set_event_id(message->get_event_id());
    msg->set_method_id(message->get_method_id());
    msg->set_request_id(message->get_request_id());
    msg->set_length(length);
    msg->set_session_id(message->get_session_id());
    msg->set_interface_version(message->get_interface_version());
    msg->set_return_code(ara::com::someip::e_return_code::E_OK);
    msg->set_message_type(ara::com::someip::e_message_type::RESPONSE);
    msg->set_protocol_version(message->get_protocol_version());
    m_app->send_message(msg);
}

std::shared_ptr<ara::com::someip::application> init_app()
{
    auto app = runtimeManager_.create_application(kProcessId);
    if (app)
    {
        app->init();
        app->start();
        app->register_message_handler(0x63, 19, 1, 0x0bba, message_handler);
        app->register_message_handler(0x63, 19, 1, 0x0bc3, message_handler);
        app->register_message_handler(0x63, 19, 1, 0x0bb9, message_handler_getter);
        app->register_message_handler(0x63, 19, 1, 0x0bbe, message_handler_getter);
    }
    return app;
}

void stop_app(std::shared_ptr<ara::com::someip::application> app)
{
    app->stop_offer_service(0x63, 19, 1, 0);
    // give time to the app to delete from maps before deleting it
    std::this_thread::sleep_for(100ms);
    runtimeManager_.delete_application(kProcessId);
}

void sig_handler(int sig)
{
    (void)sig;
    exit(0);
}

int main(int argc, char* argv[])
{
    signal(SIGINT, sig_handler);
    (void)argc;
    (void)argv;
    ara::core::Initialize();
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);
    m_app           = init_app();
    std::thread run_thread([]() {
        while (!quit.load())
        {
            execute_command(m_app);
            std::this_thread::sleep_for(50ms);
        }
    });
    if (run_thread.joinable())
    {
        run_thread.join();
    }
    stop_app(m_app);
    ara::core::Deinitialize();
    std::this_thread::sleep_for(1s);
    return 0;
}
