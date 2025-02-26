//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COMMON_HPP
#define COMMON_HPP

#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/pub_sub/Publisher.hpp"
#include "pipc/pub_sub/Subscriber.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;
using namespace pub_sub;

using TestPublisher  = sd::App<pub_sub::Publisher<DATA_CONTAINER>>;
using TestSubscriber = sd::App<Subscriber<DATA_CONTAINER>>;

static constexpr session::ProviderId publisherIdDisconnect{12, 10, 1};
static constexpr session::ProviderId publisherIdAbort{12, 11, 1};

static inline void runPublisher(const session::ProviderId& providerId, SharedBarrier& barrier, bool abort = false)
{
    TestPublisher publisher{providerId, pipc::sd::Runtime::GetInstance()};
    publisher.startOffer();

    // Sync on subscriber subscribed
    barrier.wait();

    PIPC_LOG_DEBUG() << "Sending data";
    publisher.send({42});
    publisher.send({43});

    // Sync on data received
    barrier.wait();

    if (abort)
    {
        // We can't call abort, as an exit code != 0 will make the test fail.
        // We would need a separate test runner for this.
        // _Exit(0) skips the destructors and works similar, though.
        // std::abort();
        _Exit(0);
    }
}

#endif
