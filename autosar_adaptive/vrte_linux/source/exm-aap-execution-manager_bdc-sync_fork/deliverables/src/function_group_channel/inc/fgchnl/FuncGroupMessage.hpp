//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      FuncGroupMessage.hpp
///  @brief     Basic message implementation for messages to control function group states
///  @copyright Robert Bosch GmbH  2018
///  @author    baetz

#ifndef FGCHNL_FUNCGROUPMESSAGE_HPP_
#define FGCHNL_FUNCGROUPMESSAGE_HPP_

#include <stdint.h>

#include "utils/c/stddef.hpp"       //wrapper to prevent direct inclusion of libc headers

#include "bosch/vrte/exm/StateClientResult.hpp"
#include "utils/IChannelMessage.hpp"
#include "utils/ISerialize.hpp"
#include "utils/PrimaryConfig.hpp"

namespace exm
{


/// @brief Basic message implementation for messages to control function group states.
/// Message format:
/// [HEADER][PAYLOAD]
/// Where HEADER is:
/// [ protocol_ID    | transaction ID    | message type  | payload size  ]
/// [ uint8_t        | uint8_t           | uint8_t       | uint16_t      ]
/// Integer values are transferred in Big Endian format.
/// Payload format depends on the "message type" field and is described in the subclasses of
/// FuncGroupMessage.
/// The message allows reading and interpreting the header and contains a buffer for the encoded message.

class FuncGroupMessage: public IChannelMessage
{
public:

   /// @brief Enum to define message types.
    enum class MessageType
        : uint8_t
    {
        SET_STATE = 1,                      //!< SET_STATE
        GET_STATE = 2,                      //!< GET_STATE
        SET_STATE_RESPONSE = 3,             //!< SET_STATE_RESPONSE
        GET_STATE_RESPONSE = 4,             //!< GET_STATE_RESPONSE
        GET_EXECUTION_ERROR = 5,            //!< GET_EXECUTION_ERROR
        GET_EXECUTION_ERROR_RESPONSE = 6,   //!< GET_EXECUTION_ERROR_RESPONSE
        INVALID = 0xFF                      //!< INVALID
    };


    /// @brief Default constructor.
    /// Initializes transaction ID to 0 and message type to INVALID.
    /// Useful to read incoming messages.
    FuncGroupMessage();


    /// @brief Constructor which initializes key header fields.
    /// Header is not automatically serialized to #messageBuffer,
    /// this happens in implementations of #PrepareMessage.
    /// @param transactionId The transactionId of the message.
    /// @param type  The message type.
    FuncGroupMessage(uint8_t transactionId, MessageType type);

    /// @brief No copy assignment operator needed.
    FuncGroupMessage& operator=(const FuncGroupMessage&) = delete;

    // rule of five
    FuncGroupMessage(FuncGroupMessage&& other) = delete;
    FuncGroupMessage& operator=(FuncGroupMessage&&) = delete;

    /// @brief Default destructor
    ~FuncGroupMessage() override;

    /// @brief The header is located at the beginning of message buffer.
    /// @return messageBuffer
    uint8_t* GetHeaderBuffer() override;

    /// @brief Size of the serialized header.
    /// @return header.GetSerializedSize(), which is 5.
    uint32_t GetHeaderSize() const override;

    /// @brief Fills the header fields with content of #messageBuffer-
    /// Calls DeSerialize() of the header and also performs a basic
    /// header check.
    /// @return OK, if header was successfully parsed and is ok.
    StdReturnType ParseHeader() override;

    /// @brief Returns a pointer to the payload section in #messageBuffer.
    /// @return Pointer to payload data of the message.
    uint8_t* GetPayloadBuffer() override;

    /// @brief The payload size, as given in the header.
    /// Will only return a useful result after #ParseHeader was called.
    /// @return Value of the payload size header field.
    uint32_t GetPayloadSize() const override;

    /// @brief Subclasses parse payload content from #messageBuffer.
    /// Only dummy implementation provided, as payload format is unknown in this class.
    /// @return GENERAL_ERROR
    StdReturnType ParsePayload() override;

    /// @brief Prepares the message for sending.
    /// Only the header is serialized to #messageBuffer, as payload format is unknown.
    /// Subclass implementations may call this method, but additionally need to serialize the payload content.
    /// @return OK if header check was successful and serialization succeeded.
    StdReturnType PrepareMessage() override;

    /// @brief Get the entire message for sending.
    /// @return Pointer to #messageBuffer.
    const uint8_t* GetMessage() const override;

    /// @brief Returns size of the complete, serialized message.
    /// @return header size + payload size.
    uint32_t GetMessageSize() const override;

    /// @brief Getter
    /// @return header.transactionId
    uint8_t getTransactionId() const;

    /// @brief Getter
    /// @return header.messageType.
    FuncGroupMessage::MessageType GetMessageType() const;

protected:
    /// @brief Implementation of a copy constructor which correctly sets header fields and copies
    /// the #messageBuffer.
    /// @param other The message to copy from.
    FuncGroupMessage(const FuncGroupMessage& other);

    /// @brief Private class to support handling of the message header.
    class FuncGroupMessageHeader : public utils::ISerialize
    {
    public:
        /// @brief Basic constructor
        /// @param[in] transactionId_    Set transactionId
        /// @param[in] messageType_      Set message type
        FuncGroupMessageHeader(uint8_t transactionId_, MessageType messageType_);

        /// @brief Uses SerializeAdapter to serialize the header fields to a buffer.
        /// @param[in] buffer    Buffer to serialize to.
        /// @param[in] offset    Position within the buffer
        /// @param[in] maxSize   Maximum size of the entire message.
        /// @return  OK, if successful, GENERAL_ERROR if not enough space in buffer.
        StdReturnType Serialize(uint8_t* const buffer, uint32_t* const offset, uint32_t const maxSize) const override;

        /// @brief Uses SerializeAdapter to read the header fields from a buffer.
        /// @param[in] buffer    Buffer to read from
        /// @param[in] offset    Position within buffer
        /// @param[in] maxSize   Maxium available data to read the message
        /// @return OK, if successful, GENERAL_ERROR if not enough data available in buffer.
         StdReturnType DeSerialize(const uint8_t* const buffer, uint32_t* const offset, uint32_t const maxSize) override;

         /// @brief Returns the size of the header.
         /// @return HEADER_SERIAL_SIZE
         uint32_t GetSerializedSize() const override;

         /// @brief Performs basic check of the content of header fields.
         /// Checks protocolId and messageType
         /// @return OK, if values are plausible, i.e. protocolId is correct and messageType exists, GENERAL_ERROR else.
         StdReturnType check(const uint32_t max_payload_size) const;

         uint8_t protocolId;                                                                                                                          ///< Fixed vale for basic integrity checking.
         uint8_t transactionId;                                                                                                                       ///< Value identifying individual transactions.
         MessageType messageType;                                                                                                                     ///< Type of message as defined in enum.
         uint32_t payloadSize;                                                                                                                        ///< Overall size of payload in byte.
         static constexpr uint8_t PROTOCOL_ID = 0xAAU;                                                                                                //!< An identifier for basic message checking.
         static constexpr size_t HEADER_SERIAL_SIZE = (sizeof(protocolId)) + (sizeof(transactionId)) + (sizeof(messageType)) + (sizeof(payloadSize)); ///< Constant calculation of the header size.
    };

    FuncGroupMessageHeader header;  ///< Representation of the message header.
    
    /// @brief Maximum payload message size. sizeof(uint16_t) + 1 stems from encoding with length field and null.
    static constexpr uint32_t MAX_PAYLOAD_SIZE =
              (utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME + sizeof(uint16_t) + 1U)*utils::maxTransitionsPerRequest // for func group name
            + (utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME + sizeof(uint16_t) + 1U)*utils::maxTransitionsPerRequest // for func group state name
            + sizeof(::bosch::vrte::exm::StateClientResult);                                                                        // for the result
    
    static constexpr uint32_t MAX_MESSAGE_SIZE =
            FuncGroupMessageHeader::HEADER_SERIAL_SIZE + MAX_PAYLOAD_SIZE; ///< Calculation of maximum message size.
    
    uint8_t messageBuffer[MAX_MESSAGE_SIZE]; ///< Message buffer, which is used to hold the binary representation of the message.
};

} // namespace exm

#endif // FGCHNL_FUNCGROUPMESSAGE_HPP_
