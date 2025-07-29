//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       GetStateRequestMsg.hpp
/// @brief      Specialization of FuncGroupMessage for a "Get State" request
/// @copyright  Robert Bosch GmbH  2018
/// @author     baetz

#ifndef EXM_GETSTATEREQUESTMSG_HPP_INCLUDED
#define EXM_GETSTATEREQUESTMSG_HPP_INCLUDED

#include "fgchnl/FuncGroupMessage.hpp"
#include "utils/SerializableExternalString.hpp"

namespace exm
{


/// @brief Specialization of FuncGroupMessage for a "Get State" request.

class GetStateRequestMsg: public FuncGroupMessage
{
public:

    /// @brief Default constructor is deleted, because message should either
    /// be constructed with content or from already parsed FuncGroupMessage.

    GetStateRequestMsg() = delete;


    /// @brief Initializing constructor for sending a message.
    /// Does not serialize the content, but only sets the fields.
    /// Warning: The string buffers of funcGroupName must persist until the message
    /// was sent over a channel, as the content is not copied until #PrepareMessage is called.
    /// @param transactionId             Transaction ID of the message.
    /// @param funcGroupName             Pointer to null-terminated string identifying the affected function group.

    GetStateRequestMsg(uint8_t transactionId, const char* funcGroupName);


    /// @brief Copy constructor to make a specific message from a general one.
    /// Sets all header fields and copies the entire message content.
    /// However, #ParsePayload must be called to fill the payload data fields.
    /// @param base  Base message with valid content.

    GetStateRequestMsg(const FuncGroupMessage& base);


    /// @brief Empty destructor.

    ~GetStateRequestMsg() override;

    /// @brief No copy constructor needed.
    GetStateRequestMsg(const GetStateRequestMsg&) = delete;

    /// @brief No copy assignment operator needed.
    GetStateRequestMsg& operator=(const GetStateRequestMsg&) = delete;

    // rule of five
    GetStateRequestMsg(GetStateRequestMsg&&) = delete;
    GetStateRequestMsg& operator=(GetStateRequestMsg&&) = delete;

    /// @brief Parse function group name from message content.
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

     utils::SerializableExternalString<uint16_t> funcGroup; //!< The function group addressed by this message.
};

} // namespace exm

#endif // EXM_GETSTATEREQUESTMSG_HPP_INCLUDED
