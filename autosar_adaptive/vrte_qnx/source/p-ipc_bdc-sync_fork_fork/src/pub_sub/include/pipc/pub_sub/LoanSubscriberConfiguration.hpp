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

#ifndef PIPC_LOANSUBSCRIBER_CONFIGURATION_HPP
#define PIPC_LOANSUBSCRIBER_CONFIGURATION_HPP

#include <cstddef>

namespace pipc
{
namespace pub_sub
{
/**
 * @brief LoanSubscriber configuration.
 *
 * Struct used to configure a subscriber with loan-restitute messaging.
 */
struct LoanSubscriberConfiguration
{
    /** @brief The size per element. */
    size_t sampleSize{};
    /** @brief Publisher's number of sample slots */
    size_t maxPublisherSlots{};
    /** @brief The max number of sample slots for the subscriber. */
    size_t maxSubscriberSlots{};
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_LOANSUBSCRIBER_CONFIGURATION_HPP
