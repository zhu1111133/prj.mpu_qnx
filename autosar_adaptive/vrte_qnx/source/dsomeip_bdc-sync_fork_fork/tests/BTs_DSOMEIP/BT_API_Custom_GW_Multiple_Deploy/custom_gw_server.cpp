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
ara::com::someip::runtime_manager runtimeManager_;
static const char* kProcessId = "/COMSIPGATEWAY";
static std::shared_ptr<ara::com::someip::application> m_app;
static std::atomic<uint16_t> session_id_gw{5};
static std::atomic<int> counter{0};
std::unique_ptr<sock_utils::ServSock> control_channel;

enum class TestCommand : char
{
    OFFER       = '1',
    SEND_EVENTS = '2',
    QUIT        = 'Q',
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

void execute_command(std::shared_ptr<ara::com::someip::application> app,
                     std::shared_ptr<ara::com::someip::message> message_tp,
                     int nmessages)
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
        for (uint16_t i = 0x63; i <= 0xB2; i++)
        {
            app->offer_service(i, 19, 1, 0);
        }
        control_channel->send_message(TestCommand::OFFER);
        break;
    }
    case TestCommand::SEND_EVENTS:
    {
        while (counter < nmessages)
        {
            Logger::GetInstance().LogInfo() << "Sending Brake event.";
            ara::core::Vector<uint8_t> payload{0x01, 0x02, 0x03, 0x04};
            std::shared_ptr<ara::com::someip::message> message = init_message(session_id_gw.load(), 0x8001, payload);
            message->set_message_type(ara::com::someip::e_message_type::NOTIFICATION);
            for (uint16_t i = 0x63; i <= 0xB2; i++)
            {
                message->set_service_id(i);
                message->set_session_id(session_id_gw);
                app->send_message(message);
                session_id_gw++;

                message_tp->set_service_id(i);
                message_tp->set_session_id(session_id_gw);
                app->send_message(message_tp);
                session_id_gw++;
            }
            counter++;
        }
        control_channel->send_message(TestCommand::SEND_EVENTS);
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
    for (uint16_t i = 0x63; i <= 0xB2; i++)
    {
        app->stop_offer_service(i, 19, 1, 0);
    }
    runtimeManager_.delete_application(kProcessId);
}

void sig_handler(int sig)
{
    (void)sig;
    exit(0);
}

std::shared_ptr<ara::com::someip::application> init_app()
{
    auto app = runtimeManager_.create_application(kProcessId);
    if (app)
    {
        app->init();
        app->start();
    }
    return app;
}

int main(int argc, char* argv[])
{
    control_channel = std::make_unique<sock_utils::ServSock>("192.168.111.10", 31338);
    int nmessages{0};
    int tp_size{0};
    static struct option long_options[] = {{"nmessages", required_argument, 0, 'n'},
                                           {"size", required_argument, 0, 's'},
                                           {nullptr, 0, nullptr, 0}};

    int option_index = 0;
    int c;

    while ((c = getopt_long_only(argc, argv, "n:", long_options, &option_index)) != -1)
    {
        switch (c)
        {
        case 'n':
            nmessages = atoi(optarg);
            break;
        case 's':
            tp_size = atoi(optarg);
            break;
        default:
            Logger::GetInstance().LogError() << "Invalid arguments provided, --nmessages <number of messages> --size "
                                                "<size of the message> are required";
            exit(EXIT_FAILURE);
        }
    }

    ara::core::Vector<uint8_t> payload{};
    for (auto j = 0; j < tp_size; j++)
    {
        payload.push_back((uint8_t)(j % 0x100));
    }
    std::shared_ptr<ara::com::someip::message> message = init_message(session_id_gw.load(), 0x8002, payload);
    message->set_message_type(ara::com::someip::e_message_type::NOTIFICATION);

    Logger::GetInstance().LogDebug() << "NMESSAGES IS SERVER " << nmessages;
    Logger::GetInstance().LogDebug() << "SIZE IS SERVER" << tp_size;

    signal(SIGINT, sig_handler);
    (void)argc;
    (void)argv;
    ara::core::Initialize();
    m_app = init_app();
    std::thread run_thread([&message, &nmessages]() {
        while (!quit.load())
        {
            execute_command(m_app, message, nmessages);
            std::this_thread::sleep_for(50ms);
        }
    });
    if (run_thread.joinable())
    {
        run_thread.join();
    }
    stop_app(m_app);
    ara::core::Deinitialize();
    return 0;
}
