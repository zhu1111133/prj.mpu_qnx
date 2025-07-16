// =============================================================================================
// C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
/// (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#include <thread>

#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "ara/core/vector.h"
#include "ara/core/map.h"
#include "ara/core/pmr/safe_memory_resource.h"

/// @brief Future/promise demonstration
///
/// This is a small example which demonstrates how to use the ara::core::Future/Promise types.
/// It also includes an example of how `Future.then()` API can be applied to construct a chain of continuation calls.
/// 
/// The expected output of the example looks as follows:
///
/// Demonstration of ara::core future/promise, thread ID: 7f18d54ea740
/// Worker thread started: 7f18d4316700
/// Got authentication result, thread ID: 7f18d4316700
/// Authentication succeed! Pulling some data
/// Pulling data from server
/// Pulled data from server, thread ID: 7f18d4316700
/// Got data from server, 4 bytes:
/// deadbeef
/// Worker thread completed: 7f18d4316700
/// Got final result: Success, thread ID: 7f18d54ea740

template <typename T, typename E = ara::core::ErrorCode>
using Promise = ara::core::Promise<T, E>;
template <typename T, typename E = ara::core::ErrorCode>
using Future = ara::core::Future<T, E>;
template <typename T>
using Vector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

void authenticate(Promise<bool>&& promise) {
    std::cout << "Worker thread started: " << std::this_thread::get_id() << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    promise.set_value(15);
    std::cout << "Worker thread completed: " << std::this_thread::get_id() << std::endl;
}

int main() {
    std::size_t cap = static_cast<std::size_t>(16777216);

    // creating the safe memory resource
    ara::core::pmr::safe_memory_resource smr(cap);

    using T = bool;
    ara::core::pmr::polymorphic_allocator<T> allocator(&smr);
    std::cout << "Demonstration of ara::core future/promise"
              << ", thread ID: " << std::hex << std::this_thread::get_id() << std::endl;

    Promise<bool> authenticatePromise(std::allocator_arg, allocator);
    auto authenticateFuture = authenticatePromise.get_future();
    auto workerThread = std::thread(&authenticate, std::move(authenticatePromise));

    auto operationResult =
        authenticateFuture
            .then([&allocator](Future<bool> f) {
                std::cout << "Got authentication result, thread ID: " << std::this_thread::get_id() << std::endl;
                if (f.GetResult().Value()) {
                    std::cout << "Authentication succeed! Pulling some data" << std::endl;

                } else {
                    std::cout << "Failed to authenticate!" << std::endl;
                    return Vector<int>(allocator);
                }

                std::cout << "Pulling data from server" << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                return Vector<int>{{0xDE, 0xAD, 0xBE, 0xEF}, allocator};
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
