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
/// @file      SetStateRequestMsg.hpp
/// @brief     Declaration of Set State Message
/// @copyright Robert Bosch GmbH  2018
/// @author    Bastian Baetz
//=============================================================================
#ifndef EXM_SETSTATEREQUESTMSG_HPP_INCLUDED
#define EXM_SETSTATEREQUESTMSG_HPP_INCLUDED

#include "bosch/vrte/exm/StateClient.hpp"
#include "fgchnl/FuncGroupMessage.hpp"
#include "utils/SerializableExternalString.hpp"
namespace exm
{

/// @brief Specialization of FuncGroupMessage for a "Set State" request.
class SetStateRequestMsg : public FuncGroupMessage
{
public:
    /// @brief Default constructor is deleted, because message should either
    /// be constructed with content or from already parsed FuncGroupMessage.
    SetStateRequestMsg() = delete;

    /// @brief Initializing constructor for sending a message.
    /// Does not serialize the content, but only sets the fields.
    /// Warning: The string buffers transported in StateClient::TransitionRequests must persist until the message
    /// was sent over a channel, as the content is not copied until #PrepareMessage is called.
    /// @param[in] transactionId    Transaction ID of the message.
    /// @param[in] requests         The vector of FuncGroupTransitions to transport in the message.
    SetStateRequestMsg(uint8_t transactionId, const ::bosch::vrte::exm::StateClient::TransitionRequests& requests);

    /// @brief Copy constructor to make a specific message from a general one.
    /// Sets all header fields and copies the entire message content.
    /// However, #ParsePayload must be called to fill the payload data fields.
    /// @param base  Base message with valid content.
    SetStateRequestMsg(const FuncGroupMessage& base);

    /// @brief Default destructor.
    ~SetStateRequestMsg() override;

    /// @brief Copy constructor
    SetStateRequestMsg(const SetStateRequestMsg&);

    /// @brief No copy assignment operator needed.
    SetStateRequestMsg& operator=(const SetStateRequestMsg&) = delete;

    // rule of five
    SetStateRequestMsg(SetStateRequestMsg&&) = delete;
    SetStateRequestMsg& operator=(SetStateRequestMsg&&) = delete;

    /// @brief Parse function group name and function group state from message content.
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

     /// @brief Small helper class to handle pair of string pointers.
     class StringPair
     {
     public:
         /// @brief Empty constructor.
         StringPair();

         /// @brief Initializing constructor where group and state are set.
         /// @param funcGroupName The name of the function group
         /// @param funcGroupStateName The name of the function group state
         StringPair(const char* funcGroupName, const char* funcGroupStateName);

         utils::SerializableExternalString<uint16_t> funcGroup; ///< A serializable reference to a string containing the function group name.

         utils::SerializableExternalString<uint16_t> funcGroupState; ///< A serializable reference to a string containing the function group state name.
    };
    /// @brief Vector to hold variable number of requests
    utils::vector<StringPair, ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest> content;

    uint8_t nrOfRequests; ///< Counter for nr of Group/State pairs in the requsts.
};

} // namespace exm

#endif // EXM_SETSTATEREQUESTMSG_HPP_INCLUDED
