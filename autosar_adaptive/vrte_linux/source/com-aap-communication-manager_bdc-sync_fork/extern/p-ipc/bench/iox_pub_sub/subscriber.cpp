#include "iceoryx_posh/popo/subscriber.hpp"

#include "DataContainer.hpp"
#include "Metrics.hpp"
#include "common.hpp"
#include "iceoryx_posh/popo/listener.hpp"
#include "iceoryx_posh/popo/user_trigger.hpp"
#include "iceoryx_posh/runtime/posh_runtime.hpp"
#include "iceoryx_utils/cxx/optional.hpp"
#include "iceoryx_utils/posix_wrapper/semaphore.hpp"
#include "iceoryx_utils/posix_wrapper/signal_handler.hpp"
#include "nop.hpp"
#include "pipc/shmem/MappedPtr.hpp"

#include <benchmark/benchmark.h>
#include <iostream>

/** @brief No. of NOPs used for workload simulation. */
#define N_WORK_NOPS 100
/** @brief The payload to be sent. */
#define NBYTES 32U
using PAYLOAD_DATA = DataContainer<32>;

/**
 * @brief The receive callback of the iox subscrier.
 *
 * @remark
 * Iceoryx looks a lot slower than expected. Due to the problem of loosing
 * event callbacks, in case of 10 samples being sent at once they all
 * seem to be worked on in just one callback. This should make processing
 * faster, but it's still quite slow.
 *
 * @todo
 * We should touch the shared memory once.
 */

void onSampleReceivedCbk(iox::popo::Subscriber<PAYLOAD_DATA>* subscriber)
{
    // HINT:
    // iceoryx looses events if they come in too fast, we need to loop here
    // size_t i = 0;
    do
    {
        auto sample{subscriber->take()};
        if (!sample.has_error())
        {
            statusExchange->cnt--;
            // i++;
        }
        else
        {
            // if (i > 5) {
            //   std::cout << "Samples processed in this callback: " << i <<
            //   std::endl;
            // }
            return;
        }
    } while (true);
}

int main()
{
    iox::runtime::PoshRuntime::initRuntime("iox_pub_sub_BM_subscriber");
    // Wait for the statusExchange to become available
    // std::cout << "Waiting for publisher proc to come up" << std::endl;
    Barrier.wait();
    // Set everything up now
    // std::cout << "Setting up subscriber and listener" << std::endl;
    statusExchange.open();
    iox::popo::Listener listener;
    iox::popo::Subscriber<PAYLOAD_DATA> subscriber({"foo", "foo", "foo"});

    listener
        .attachEvent(subscriber,
                     iox::popo::SubscriberEvent::DATA_RECEIVED,
                     iox::popo::createNotificationCbk(onSampleReceivedCbk))
        .or_else([](auto) {
            std::cerr << "unable to attach subscriber" << std::endl;
            std::exit(EXIT_FAILURE);
        });

    // std::cout << "Subscribing..." << std::endl;
    subscriber.subscribe();
    do
    {
    } while (subscriber.getSubscriptionState() != iox::SubscribeState::SUBSCRIBED);

    // std::cout << "Subscribed and ready!" << std::endl;
    statusExchange->subscribed = true;

    // Check whether we should quit every 500ms
    do
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    } while (!statusExchange->quit);

    // std::cout << "Signal to quit received, shutting down" << std::endl;

    listener.detachEvent(subscriber, iox::popo::SubscriberEvent::DATA_RECEIVED);
}
