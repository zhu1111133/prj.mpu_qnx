//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <semaphore.h>

#include <atomic>
#include <chrono>
#include <list>
#include <queue>
#include <sstream>
#include <thread>

#include "ara/core/extension/mutex.h"

using namespace std::chrono_literals;

template <typename T>
using Promise = ara::core::Promise<T>;
template <typename T>
using Future = ara::core::Future<T>;


// To keep this example as short as possible, global variables are used. 

sem_t g_signal_worker;
std::atomic_bool g_workers_quit{false};

ara::core::extension::Mutex g_mut_items;
std::queue<Promise<int>> g_items;

std::atomic_uint32_t g_total_shipments{0};

void StopWorkers() {
    g_workers_quit.store(true);
}

bool IsQuitting() {
    return g_workers_quit.load();
}

Promise<int> GetItem() {
    std::lock_guard<ara::core::extension::Mutex> l(g_mut_items);
    Promise<int> p = std::move(g_items.front());
    g_items.pop();
    return p;
}

void AddToWorkbench(Promise<int>&& p) {
    std::lock_guard<ara::core::extension::Mutex> l(g_mut_items);
    g_items.emplace(std::move(p));
    sem_post(&g_signal_worker);
}

void Worker(int id) {
    while (true) {
        sem_wait(&g_signal_worker);

        if(IsQuitting()) {  
            std::stringstream s;
            s << __FUNCTION__ << " " << id << " Quitting....";
            std::cout << s.str() << std::endl;
            return;
        }

        Promise<int> p = GetItem();
        // getting the shipment ready ...
        // done, fulfill the promise
        p.set_value(1);
        std::this_thread::sleep_for(100us);
    }
}

void Supervisor(int id) {
    int no_tasks = 1000;
    while (no_tasks > 0) {
        Promise<int> item;
        Future<int> shipment = item.get_future();
        AddToWorkbench(std::move(item));
        if (shipment.is_ready()) {
            shipment.get();
            g_total_shipments.fetch_add(1);
            // store shipment in the warehouse
        } else {
            // The supervisor is willing to wait 60us..
            std::this_thread::sleep_for(60us);
            // If the item is not ready, the worker must also store the shipment in the warehouse.
            // How function "then" works:
            // The continuation is executed before "then" returns, when the future that "then" calls is ready.
            // The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
            // future that "then" calls is not ready.  
            shipment.then([](Future<int> shipment) {
                shipment.get();
                g_total_shipments.fetch_add(1);
                // Store shipment in the warehouse
                std::this_thread::sleep_for(100us);
            });

            // all done
            // The "if" check below has been added to highlight the following.
            // The future on which the "then" function is called becomes invalid,
            // because by calling f.then(...) f is moved into the continuation.
            // The future returned by "then" can be used to access the result of
            // continuation (not shown in this example).
            if (shipment.valid()) {
                ara::core::Abort("The work is already distributed!");
            } 
        }

        no_tasks--;
    }

    std::stringstream s;
    s << __FUNCTION__ << " " << id << " ...Waiting for the shipments to be ready!";
    std::cout << s.str() << std::endl;

    while (g_total_shipments != 8000) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    sem_init(&g_signal_worker, 0, 0);

    std::thread worker[8];
    std::thread supervisor[8];

    for (int i = 0; i < 8; i++) {
        worker[i] = std::thread(Worker, i);
        supervisor[i] = std::thread(Supervisor, i);
    }

    for (int i = 0; i < 8; i++) {
        supervisor[i].join();
    }


    StopWorkers();

    for (int i = 0; i < 8; i++) {
        sem_post(&g_signal_worker);
    }

    for (int i = 0; i < 8; i++) {
        worker[i].join();
    } 
    
    std::cout << "Total amount of shipments: " << g_total_shipments << std::endl;

    return 0;
}
