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

#ifndef PIPC_PUB_SUB_PUBLISHERMSG_HPP
#define PIPC_PUB_SUB_PUBLISHERMSG_HPP

#include "pipc/utils/TrivialVariant.hpp"

namespace pipc
{
namespace pub_sub
{
/** @brief The types of messages a Publisher can send. */
namespace PublisherMsgs
{
/** @brief Inform subscription acknowledge. */
// clang-format off
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
// clang-format on
struct SubscriptionAcknowledge
{
    /** @brief The max Sample Count which can be supported by the Publisher. */
    size_t maxSampleCount;
};

/** @brief Inform about unsubscription acknowledge. */
struct UnsubscriptionAcknowledge
{
};

/** @brief Inform about a forced unsubscription. */
struct UnsubscriptionNotification
{
};

enum class Type : uint8_t
{
    kSubscriptionAcknowledge,
    kUnsubscriptionAcknowledge,
    kUnsubscriptionNotification
};
using Container = utils::TrivialVariant<SubscriptionAcknowledge, UnsubscriptionAcknowledge, UnsubscriptionNotification>;
} // namespace PublisherMsgs

using PublisherMsg = PublisherMsgs::Container;

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_PUBLISHERMSG_HPP
