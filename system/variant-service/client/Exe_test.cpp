#include <iostream>
#include <thread>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>

int main()
{
    /* Initalize adaptive AUTOSAR middleware components */
    ara::core::Result<void> rt { ara::core::Initialize() };
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec { rt.Error() };
        std::cout << "ara::core could not be initialized. Error: " << ec.Message() << "["
                            << ec.SupportData() << "]";
        return EXIT_FAILURE;
    }

    /*Create the Logger "myLogger" */
    ara::log::Logger myLogger { ara::log::CreateLogger("APA", "context id with APA",
                                                    ara::log::LogLevel::kVerbose) };

    int i = 0;
    while(true)
    {
        myLogger.LogVerbose() << "variant_client error message" << i;
        myLogger.LogInfo() << "variant_client error message" << i;
        myLogger.LogDebug() << "variant_client debug message" << i;
        myLogger.LogWarn() << "variant_client warn message" << i;
        myLogger.LogError() << "variant_client error message" << i;
        std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        ++i;
    }

    myLogger.LogInfo() << "shutdown";

    /* all File Storages are persisted, and that not persisted
       values in all Key-Value Storages are dropped */
    ara::core::Deinitialize();

    return EXIT_SUCCESS;
}
