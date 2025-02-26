#include "ara/core/initialization.h"
#include "serv_sock_utils.h"
#include "com-someip/application.h"
#include "com-someip/message.h"
#include "com-someip/runtime_manager.h"
#include "utils/Logger.hpp"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <getopt.h>
#include <mutex>
#include <signal.h>
#include <thread>

using namespace std::chrono_literals;
using Logger = com::utils::Logger;
std::atomic<bool> quit{false};
ara::com::someip::runtime_manager runtimeManager_;
static const char* kProcessId = "/COMSIPGATEWAY";
static std::shared_ptr<ara::com::someip::application> m_app;
std::unique_ptr<sock_utils::ServSock> control_channel;

enum class TestCommand : char
{
    FIND      = '1',
    SUBSCRIBE = '2',
    QUIT      = 'Q',
};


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
        control_channel->send_message(TestCommand::QUIT);
        quit.store(true);
        break;
    }
    case TestCommand::FIND:
    {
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
            Logger::GetInstance().LogDebug() << "Registered availability handler, starting find service";
        };
        for(uint16_t i = 0x63; i<= 0xB2; i++)
        {
            app->register_availability_handler(i, 19, handler, 1, 0, false);
        }
        control_channel->send_message(TestCommand::FIND);
        break;
    }
    case TestCommand::SUBSCRIBE:
    {
        for(uint16_t i = 0x63; i <= 0xB2; i++)
        {
            app->subscribe(i, 19, 1, 0x8001);
            app->subscribe(i, 19, 1, 0x8002);
        }
        control_channel->send_message(TestCommand::SUBSCRIBE);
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
    for(uint16_t i=0x63; i<=0xB2; i++)
    {
        app->unregister_message_handler(i, 19, 1, 0x8002);
        app->unsubscribe(i, 19, 0x8002, 1);
        app->unregister_message_handler(i, 19, 1, 0x8001);
        app->unsubscribe(i, 19, 0x8001, 1);
    }
    runtimeManager_.delete_application(kProcessId);
}

void sig_handler(int sig)
{
    (void)sig;
    exit(0);
}

void message_handler_control(const std::shared_ptr<ara::com::someip::message>& message)
{
    Logger::GetInstance().LogDebug() << "!!!!! LENGTH IS !!! " << message->get_length();
    Logger::GetInstance().LogDebug() << "!!!!! MESSAGE IS !!! ";
    for (uint16_t x : message->get_message())
        Logger::GetInstance().LogDebug() << x << " ";
}

std::shared_ptr<ara::com::someip::application> init_app()
{
    auto app = runtimeManager_.create_application(kProcessId);
    if (app)
    {
        app->init();
        for(uint16_t i = 0x63; i<=0xB2; i++)
        {
            app->register_message_handler(i, 19, 1, 0x8001, message_handler_control);
            app->register_message_handler(i, 19, 1, 0x8002, message_handler_control);
        }
        app->start();
    }
    return app;
}

int main(int argc, char* argv[])
{
    control_channel = std::make_unique<sock_utils::ServSock>("192.168.111.11", 31338);
    int nmessages{0};
    int tp_size{0};
    static struct option long_options[] = {{"nmessages", required_argument, 0, 'n'}, {"size", required_argument, 0, 's'}, {nullptr, 0, nullptr, 0}};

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
            Logger::GetInstance().LogError() << "Invalid arguments provided, --nmessages <number of messages> --size <size of the message> are required";
            exit(EXIT_FAILURE);
        }
    }

    Logger::GetInstance().LogDebug() << "NMESSAGES IS CLIENT " << nmessages;
    Logger::GetInstance().LogDebug() << "SIZE IS CLIENT " << tp_size;

    signal(SIGINT, sig_handler);
    (void)argc;
    (void)argv;
    ara::core::Initialize();
    m_app        = init_app();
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
    return 0;
}
