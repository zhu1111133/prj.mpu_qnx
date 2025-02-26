//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// (c) [2024] by ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/vector.h>

#include <thread>

template <class T>
using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

int main() {
    // Number of parallel threads
    const std::size_t num_threads = 8;
    // required capacity in bytes
    const std::size_t cap = static_cast<std::size_t>(16777216);
    // Maximum number of data points
    const std::size_t data_points_cap = static_cast<std::size_t>(1e4);
    bool sensor_is_active = true;  // is defined here only for this example, no actual sensor is used

    // creating the thread safe memory resource
    ara::core::pmr::thread_safe_memory_resource tsmr(cap);
    ara::core::pmr::polymorphic_allocator<long double> allocator(&tsmr);

    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    // Run the same test as for the safe_memory_resource, but now using multiple threads in parallel
    for (std::size_t i = 0; i < num_threads; ++i) {
        threads.emplace_back([&allocator, &sensor_is_active, &data_points_cap, i] {
            PmrVector<long double> vec(allocator);
            std::size_t data_point_counter = 0UL;
            do {
                vec.push_back(static_cast<long double>(data_point_counter) *
                              static_cast<long double>(data_point_counter) * 3.14);
                ++data_point_counter;
            } while (sensor_is_active && (data_point_counter < data_points_cap));
            std::cout << "Calculation finished on thread " << i << std::endl;
        });
    }
    for (auto& t : threads) {
        t.join();
    }
}
