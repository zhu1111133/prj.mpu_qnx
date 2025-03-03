//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) [2023] by Robert Bosch GmbH and ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <thread>
#include <chrono> 
#include <iostream>
#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/promise.h>

using ara::core::Future;
using ara::core::Promise;

struct SensorData {
    double volt;
    std::uint32_t grid_no;
};

void PrintSensorData(const  SensorData & sd) {
    std::cout << "SensorData: " << sd.volt << "V  \ngrid no: "  << sd.grid_no << std::endl;
}

void NotifySomeoneOrDoSomething(Future<SensorData> f) {
    auto sensor_data = f.get();
    PrintSensorData(sensor_data);
}

int main() {
    ara::core::pmr::thread_safe_memory_resource res(3200);
    ara::core::pmr::polymorphic_allocator<SensorData> allocator(&res);
    Promise<SensorData> promise_sensor_data(std::allocator_arg, allocator);
    auto future_sensor_data = promise_sensor_data.get_future();
    std::thread sensor_runner_thread(
        [](Promise<SensorData> prom) {
            std::this_thread::sleep_for(std::chrono::seconds(10));
            bool success = false;
            // Read data
            success = true;
            if (success) {
                prom.SetResult(ara::core::Result<SensorData>{SensorData{3.1, 42U}});
            } else {
                prom.SetError(ara::core::CoreErrc{});
            }
        },
        std::move(promise_sensor_data));

    sensor_runner_thread.detach();
    // Pass allocator to then() in order to use it to allocate the continuation
    future_sensor_data.then(allocator, NotifySomeoneOrDoSomething);
    std::cout << "Waiting" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(20));
}
