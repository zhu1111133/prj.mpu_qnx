//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "RootlessExecution.hpp"
#include "SharedBarrier.hpp"
#include "pipc/Config.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

using namespace pipc;
template<typename TReq, typename TRep>
struct Sample
{
    /** @brief The request. */
    TReq request{};
    /** @brief The reply. */
    TRep reply{};

    /** @brief Get the offset where the reply data starts. */
    constexpr static size_t GetReplyOffset()
    {
        return offsetof(Sample, reply);
    }
};
static SharedBarrier Barrier{"barrier_3_procs", 3};
static session::ProviderId NegotiationProviderId{1, 2, 3};
static const transport::Port ServerPort = PIPC_MAX_STATIC_PORTS;
