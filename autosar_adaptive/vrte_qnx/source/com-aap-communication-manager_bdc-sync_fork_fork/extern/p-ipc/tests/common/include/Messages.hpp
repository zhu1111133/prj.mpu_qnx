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

#ifndef TESTS_COMMON_MESSAGES_HPP
#define TESTS_COMMON_MESSAGES_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/loan/LoanId.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/network/Socket.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/Message.hpp"
#include "pipc/pub_sub/PublisherMsg.hpp"
#include "pipc/pub_sub/SubscriberMsg.hpp"
#include "pipc/pub_sub/SubscriberPtpLayer.hpp"
#include "pipc/rpc/RequestMsg.hpp"
#include "pipc/session/ProviderMsg.hpp"
#include "pipc/session/ProviderPtpLayer.hpp"
#include "pipc/session/SessionId.hpp"
#include "pipc/session/UserMsg.hpp"
#include "pipc/session/UserPtpLayer.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/transport/Port.hpp"
#include "pipc/transport/PtpLayer.hpp"

#include <gtest/gtest.h>

using namespace pipc;

/**
 * @brief Collection of helper functions for test messages.
 *
 * This collection provides helpers to create messages of the default
 * message format we use in pipc, meaning with the actually used session layers.
 * They can be used to provide messages for CTs easily, while for messages within
 * UTs and possibly reduced layers these helplets are not usable.
 *
 * @todo
 * These messages can be used to reduce some boilerplate in the CTs, but we don't have
 * a clear concept which types of messages (valid, invalid, related to endpoint, all infos given separately, etc...)
 * we want to support here. Also not how the API looks like, dstPort first seems a little weird..
 * Providing 'something' is still better than having all the repetitive code in the tests, though.
 */

/** @brief Create a connection request message. */
inline auto ConnectionRequestMsg(transport::Port dstPort, transport::Port srcPort, const session::ProviderId& providerId)
{
    protocol::Message<session::UserMsg,
                      static_cast<size_t>(protocol::LayerType::kSession),
                      network::PtpLayer,
                      transport::PtpLayer,
                      session::UserPtpLayer>
        pdu;
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(
        srcPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(
        dstPort);
    pdu.header().sessionId                                 = session::NO_SESSION_ID;
    pdu.payload().template emplace<session::UserMsgs::ConnectionRequest>(providerId);
    return pdu;
}

/** @brief Create a disconnect notification message. */
inline auto DisconnectNotificationMsg(transport::Port srcPort, transport::Port dstPort)
{
    protocol::Message<session::UserMsg,
                      static_cast<size_t>(protocol::LayerType::kSession),
                      network::PtpLayer,
                      transport::PtpLayer,
                      session::UserPtpLayer>
        pdu;
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(
        srcPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(
        dstPort);
    pdu.header().sessionId                                 = session::NO_SESSION_ID;
    pdu.payload().template emplace<session::UserMsgs::DisconnectNotification>();
    return pdu;
}

/** @brief Create a connection acknowledge message. */
template<typename TEndpoint>
auto ConnectionAcknowledgeMsg(TEndpoint& dstEndpoint, transport::Port srcPort, session::SessionId sessionId)
{
    typename TEndpoint::PtpEndpoint::template Message<session::ProviderMsg,
                                                      static_cast<size_t>(protocol::LayerType::kSession)>
        pdu;
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(
        srcPort);
    auto dstPort = dstEndpoint.getTransportLayer().getSrcPort();
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(
        dstPort);
    pdu.header().sessionId                                 = session::NO_SESSION_ID;
    pdu.payload().template emplace<session::ProviderMsgs::ConnectionAcknowledge>(
        static_cast<session::SessionId>(sessionId));
    return pdu;
}

/** @brief Send a connection acknowledge message. */
template<typename TEndpoint>
void SendConnectionAcknowledgeMsg(TEndpoint& dstEndpoint,
                                  network::Socket& srcSocket,
                                  transport::Port srcPort,
                                  session::SessionId sessionId,
                                  ReturnCode returnCode)
{
    auto pdu = ConnectionAcknowledgeMsg(dstEndpoint, srcPort, sessionId);
    ASSERT_EQ(dstEndpoint.receive(pdu, srcSocket), returnCode);
}

/** @brief Create a subscription request message. */
inline auto SubscriptionRequestMsg(transport::Port dstPort, transport::Port srcPort, session::SessionId sessionId)
{
    protocol::Message<pub_sub::SubscriberMsg,
                      static_cast<size_t>(protocol::LayerType::kApp),
                      network::PtpLayer,
                      transport::PtpLayer,
                      session::UserPtpLayer,
                      pub_sub::SubscriberPtpLayer<>>
        pdu;
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(
        srcPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(
        dstPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId = sessionId;
    pdu.payload().template emplace<pub_sub::SubscriberMsgs::SubscriptionIndication>();
    return pdu;
}

/** @brief Create a unsubscription request message. */
inline auto UnsubscriptionRequestMsg(transport::Port dstPort, transport::Port srcPort, session::SessionId sessionId)
{
    protocol::Message<pub_sub::SubscriberMsg,
                      static_cast<size_t>(protocol::LayerType::kApp),
                      network::PtpLayer,
                      transport::PtpLayer,
                      session::UserPtpLayer,
                      pub_sub::SubscriberPtpLayer<>>
        pdu;
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(
        srcPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(
        dstPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId = sessionId;
    pdu.payload().template emplace<pub_sub::SubscriberMsgs::UnsubscriptionIndication>();
    return pdu;
}

/** @brief Send a subscription request message. */
template<typename TEndpoint>
void SendSubscriptionRequestMsg(TEndpoint& dstEndpoint,
                                network::Socket& srcSocket,
                                transport::Port srcPort,
                                session::SessionId sessionId,
                                ReturnCode returnCode)
{
    auto pdu = SubscriptionRequestMsg(dstEndpoint, srcPort, sessionId);
    ASSERT_EQ(dstEndpoint.receive(pdu, srcSocket), returnCode);
}

/** @brief Create a subscription acknowledge message. */
template<typename TEndpoint>
auto SubscriptionAcknowledgeMsg(TEndpoint& dstEndpoint, transport::Port srcPort, session::SessionId sessionId)
{
    typename TEndpoint::PtpEndpoint::template Message<pub_sub::PublisherMsg,
                                                      static_cast<size_t>(protocol::LayerType::kApp)>
        pdu;
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(
        srcPort);
    auto dstPort = dstEndpoint.getTransportLayer().getSrcPort();
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(
        dstPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId = sessionId;
    pdu.payload().template emplace<pub_sub::PublisherMsgs::SubscriptionAcknowledge>();
    return pdu;
}

/** @brief Create a unsubscription acknowledge message. */
inline auto UnsubscriptionAcknowledgeMsg(transport::Port dstPort, transport::Port srcPort, session::SessionId sessionId)
{
    protocol::Message<pub_sub::PublisherMsg,
                      static_cast<size_t>(protocol::LayerType::kApp),
                      network::PtpLayer,
                      transport::PtpLayer,
                      session::ProviderPtpLayer,
                      protocol::DefaultLayer>
        pdu;
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(
        srcPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(
        dstPort);
    pdu.template getHeader<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId = sessionId;
    pdu.payload().template emplace<pub_sub::PublisherMsgs::UnsubscriptionAcknowledge>();
    return pdu;
}

/** @brief Send a subscription acknowledge message. */
template<typename TEndpoint>
void SendSubscriptionAcknowledgeMsg(TEndpoint& dstEndpoint,
                                    network::Socket& srcSocket,
                                    transport::Port srcPort,
                                    session::SessionId sessionId,
                                    ReturnCode returnCode)
{
    auto pdu = SubscriptionAcknowledgeMsg(dstEndpoint, srcPort, sessionId);
    ASSERT_EQ(dstEndpoint.receive(pdu, srcSocket), returnCode);
}

/** @brief Get the loanId from a RequestMsg sent to a socket. */
inline loan::LoanId GetLoanIdFromRequestDatagram(const void* msg)
{
    using RequestDatagram = transport::Datagram<rpc::RequestMsg<loan::LoanId>>;
    auto* request         = reinterpret_cast<const RequestDatagram*>(msg);
    return request->payload().data;
}

#endif // TESTS_COMMON_MESSAGES_HPP
