//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      StateResponseMsg.hpp
/// @brief     Declaration of Set State Message
/// @copyright Robert Bosch GmbH  2018
/// @author    Bastian Baetz
//=============================================================================

#ifndef EXM_STATERESPONSEMSG_HPP_INCLUDED
#define EXM_STATERESPONSEMSG_HPP_INCLUDED

#include "fgchnl/FuncGroupMessage.hpp"
#include "utils/SerializableExternalString.hpp"
#include "bosch/vrte/exm/StateClientResult.hpp"

namespace exm
{

/// @brief Specialization of FuncGroupMessage for a "Get State" or "Set State" response.
class StateResponseMsg: public FuncGroupMessage
{
public:
    /// @brief Default constructor is deleted, because message should either
    /// be constructed with content or from already parsed FuncGroupMessage.
        StateResponseMsg() = delete;

    /// @brief Initializing constructor for sending a message.
    /// Does not serialize the content, but only sets the fields.
    /// Warning: The string buffers of funcGroupName must persist until the message
    /// was sent over a channel, as the content is not copied until #PrepareMessage is called.
    /// @param[in] transactionId             Transaction ID of the message.
    /// @param[in] type                      Message type. Allowed values are GET_ and SET_STATE_RESPONSE.
    /// @param[in] setResult                 The result of the request message.
    /// @param[in] funcGroupName             Pointer to string identifying the function group of that request.
    /// @param[in] funcGroupStateName        Pointer to string identifying the function group state the group is in.
        StateResponseMsg(uint8_t transactionId, MessageType type, ::bosch::vrte::exm::StateClientResult setResult, const char* funcGroupName, const char* funcGroupStateName);

    /// @brief Copy constructor to make a specific message from a general one.
    /// Sets all header fields and copies the entire message content.
    /// However, #ParsePayload must be called to fill the payload data fields.
    /// @param base  Base message with valid content.
        StateResponseMsg(const FuncGroupMessage& base);

    /// @brief Empty destructor.
        ~StateResponseMsg() override;

        /// @brief No copy constructor needed.
        StateResponseMsg(const StateResponseMsg&) = delete;

    /// @brief No copy assignment operator needed.
        StateResponseMsg& operator=(const StateResponseMsg&) = delete;

        // rule of five
        StateResponseMsg(StateResponseMsg&&) = delete;
        StateResponseMsg& operator=(StateResponseMsg&&) = delete;

        /// @brief Parse stateResult and function group state from message content.
        /// @return  StdReturnType
        /// @retval  OK if successful.
        /// @retval  INVALID_STATE if messageType is incorrect.
        /// @retval  GENERAL_ERROR if reading from stream failed (e.g. stream too short).
        StdReturnType ParsePayload() override;

        /// @brief Prepare the entire message for sending.
        /// Serializes header and content into message buffer.
        /// @return  StdReturnType
        /// @retval  OK if successful.
        /// @retval  GENERAL_ERROR if writing to stream failed (e.g. buffer too short).
        StdReturnType PrepareMessage() override;

        ::bosch::vrte::exm::StateClientResult stateResult;          ///< Result of the state request.
        utils::SerializableExternalString<uint16_t> funcGroup;      ///< The function group for which the request was intended.
        utils::SerializableExternalString<uint16_t> funcGroupState; ///< The received or new function group state.
};

} // namespace exm

#endif // EXM_STATERESPONSEMSG_HPP_INCLUDED
