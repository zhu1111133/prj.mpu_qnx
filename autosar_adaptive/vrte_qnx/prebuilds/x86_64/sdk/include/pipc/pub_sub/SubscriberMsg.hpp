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

#ifndef PIPC_PUB_SUB_SUBSCRIBERMSG_HPP
#define PIPC_PUB_SUB_SUBSCRIBERMSG_HPP

#include "pipc/utils/TrivialVariant.hpp"

namespace pipc
{
namespace pub_sub
{
/** @brief The types of messages a Subscriber can send. */
namespace SubscriberMsgs
{
/** @brief Inform the publisher that we want to subscribe. */
// clang-format off
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
// clang-format on
struct SubscriptionIndication
{
    /** @brief The max Sample Count requested from the Publisher. */
    size_t maxSampleCount;
};

/** @brief Inform about unsubscription. */
struct UnsubscriptionIndication
{
};

enum class Type : uint8_t
{
    kSubscriptionIndication,
    kUnsubscriptionIndication
};
using Container = utils::TrivialVariant<SubscriptionIndication, UnsubscriptionIndication>;
} // namespace SubscriberMsgs

using SubscriberMsg = SubscriberMsgs::Container;

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBERMSG_HPP
