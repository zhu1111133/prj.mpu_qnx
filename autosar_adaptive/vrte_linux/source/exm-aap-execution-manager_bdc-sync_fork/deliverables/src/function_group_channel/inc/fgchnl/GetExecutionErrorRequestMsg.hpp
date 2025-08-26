//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       GetExecutionErrorRequestMsg.hpp
/// @brief      Specialization of FuncGroupMessage for a "GetExecutionError" request
/// @copyright  Robert Bosch GmbH  2021
/// @author     Avnish Kasbi

#ifndef EXM_GETEXECUTIONERRORREQUESTMSG_HPP_INCLUDED
#define EXM_GETEXECUTIONERRORREQUESTMSG_HPP_INCLUDED

#include "fgchnl/FuncGroupMessage.hpp"
#include "utils/SerializableExternalString.hpp"

namespace exm
{


/// @brief Specialization of FuncGroupMessage for a "GetExecutionError" request.

class GetExecutionErrorRequestMsg: public FuncGroupMessage
{
public:

    /// @brief Default constructor is deleted, because message should either
    /// be constructed with content or from already parsed FuncGroupMessage.

    GetExecutionErrorRequestMsg() = delete;


    /// @brief Initializing constructor for sending a message.
    /// Does not serialize the content, but only sets the fields.
    /// Warning: The string buffers of funcGroupName must persist until the message
    /// was sent over a channel, as the content is not copied until #PrepareMessage is called.
    /// @param transactionId             Transaction ID of the message.
    /// @param funcGroupName             Pointer to null-terminated string identifying the affected function group.

    GetExecutionErrorRequestMsg(uint8_t transactionId, const char* funcGroupName);


    /// @brief Copy constructor to make a specific message from a general one.
    /// Sets all header fields and copies the entire message content.
    /// However, #ParsePayload must be called to fill the payload data fields.
    /// @param base  Base message with valid content.

    GetExecutionErrorRequestMsg(const FuncGroupMessage& base);


    /// @brief Empty destructor.

    ~GetExecutionErrorRequestMsg() override;

    /// @brief No copy constructor needed.
    GetExecutionErrorRequestMsg(const GetExecutionErrorRequestMsg&) = delete;

    /// @brief No copy assignment operator needed.
    GetExecutionErrorRequestMsg& operator=(const GetExecutionErrorRequestMsg&) = delete;

    // rule of five
    GetExecutionErrorRequestMsg(GetExecutionErrorRequestMsg&&) = delete;
    GetExecutionErrorRequestMsg& operator=(GetExecutionErrorRequestMsg&&) = delete;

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

#endif // EXM_GETEXECUTIONERRORREQUESTMSG_HPP_INCLUDED
