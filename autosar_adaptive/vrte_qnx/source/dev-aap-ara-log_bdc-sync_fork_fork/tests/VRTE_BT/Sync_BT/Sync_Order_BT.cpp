//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2021-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/initialization.h>
#include <ara/log/common.h>
#include <ara/log/logger.h>
#include <ara/log/sync.h>
#include <string>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

using namespace ara::log;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    int num_msgs = 100;
    std::string delimiter = "#$#$&*@";

    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    {
        ara::log::Logger& logger = ara::log::CreateLogger("SBCL", "parallel thread context", LogLevel::kInfo);

        for (int i = 0; i < num_msgs; i++) {
            logger.LogInfo() << "SyncMessage - Test message i =" << i;
            if (i == num_msgs / 2 - 1) {
                ara::log::Sync();
                std::cout << delimiter;
            }
        }
    }

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return 0;
}
