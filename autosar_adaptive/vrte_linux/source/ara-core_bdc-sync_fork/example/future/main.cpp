//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <thread>

#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "ara/core/vector.h"

using namespace ara::core;

void authenticate(Promise<bool>&& promise) {
    std::cout << "Worker thread started: " << std::this_thread::get_id() << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    promise.set_value(15);
    std::cout << "Worker thread completed: " << std::this_thread::get_id() << std::endl;
}

int main() {
    std::cout << "Demonstration of ara::core feature/promise"
              << ", thread ID: " << std::hex << std::this_thread::get_id() << std::endl;
    ara::core::Promise<bool> authenticatePromise;
    auto authenticateFuture = authenticatePromise.get_future();
    auto workerThread = std::thread(&authenticate, std::move(authenticatePromise));

    Future<std::string> operationResult =
        authenticateFuture
            .then([](Future<bool> f) {
                std::cout << "Got authentification result, thread ID: " << std::this_thread::get_id() << std::endl;
                if (f.GetResult().Value()) {
                    std::cout << "Authentification succeed! Pulling some data" << std::endl;

                } else {
                    std::cout << "Failed to authenticate!" << std::endl;
                    return Vector<int>();
                }

                std::cout << "Puliing data from server" << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                return Vector<int>{0xDE, 0xAD, 0xBE, 0xEF};
            })
            .then([](Future<Vector<int>> f) {
                std::cout << "Pulled data from server, thread ID: " << std::this_thread::get_id() << std::endl;
                auto result = f.GetResult().Value();
                if (result.size() != 0) {
                    std::cout << "Got data from server, " << result.size() << " bytes: " << std::endl;
                    for (std::size_t i = 0; i < result.size(); ++i) {
                        std::cout << std::hex << result[i];
                    }
                    std::cout << std::endl;
                } else {
                    std::cout << "Failed to get data from server" << std::endl;
                    return std::string("Failure");
                }

                return std::string("Success");
            });

    auto finalResult = operationResult.GetResult();
    std::cout << "Got final result: " << finalResult.Value() << ", thread ID: " << std::this_thread::get_id()
              << std::endl;
    workerThread.join();

    return 0;
}
