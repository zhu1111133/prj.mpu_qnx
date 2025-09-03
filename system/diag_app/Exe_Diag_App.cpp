#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <iostream>
#include "diag_app_read.h"

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};

    class App
    {
    public:
        App(const ara::core::StringView& root_ctx) :mMyReadWrite(root_ctx)
        {
            std::cout << "[INFO] App constructor called" << std::endl;   
        }

        void Init() const
        {
            std::cout << "[INFO] Initializing application" << std::endl;
            mMyReadWrite.Offer();
            std::cout << "[INFO] Service offered" << std::endl;
            
        }

        void Run()
        {
           
        }

    private:
        diagapp::MyReadWrite mMyReadWrite;
        //ara::log::Logger& mrLoggerCtx;
    };

    static void signalHandler(std::int32_t signal)
    {
        static_cast<void>(signal);
        std::cout << "[INFO] Received signal, shutting down..." << std::endl;
        Executable::stopMain = true;
    }
} // namespace Executable

int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;

    // Initialize adaptive AUTOSAR middleware components
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware" << std::endl;
        ara::core::ErrorCode ec{rt.Error()};
        return EXIT_FAILURE;
    }

    // Register signal handlers
    auto signal_ret = std::signal(SIGINT, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGINT handler" << std::endl;
        return EXIT_FAILURE;
    }
    signal_ret = std::signal(SIGTERM, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        std::cerr << "[ERROR] Failed to register SIGINT Two handler" << std::endl;
        return EXIT_FAILURE;
    }
    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    // Report running state
    ara::exec::ExecutionClient exec_client;
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        std::cerr << "[ERROR] Failed to report running state" << std::endl;
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    // Main loop
    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(200)); // Using 1 second interval for simplicity
    }

    // Cleanup
     std::cout << "[INFO] Application shutting down" << std::endl;
    auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        std::cerr << "[ERROR] Failed to Deinitialize" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}