//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED

#include <LogManager.h>
#include <NmChannelConfig.h>
#include <ara/core/array.h>
#include <ara/core/vector.h>
#include <atomic>
#include <config_types.h>
#include <memory>
#include <utility>

#define DEFAULT_BYTE 0x00U // Default byte for unsigned int
#define UDPNM_PDU_LENGTH_MAX \
    64U // UdpNm max PDU length(in bytes) this value is calculated by dividing the max value of pncIdentifier devided
        // by 8. (don't consider UserData because it is not supported)
#define UDPNM_PDU_OFF 0x7FFFFFFF     // UdpNm Off value to be used by cbvPosition and nidPosition
#define MAX_POS_SETTING 7            // Maximum number of combination for pos setting
#define DEFAULT_BUFFER_ADDR_OFFSET 2 // Default value for userBufferAddressOffset

#define DEFAULT_NID_POSITION 1 // Defines the default value of "nmNidPosition" config parameter.
#define DEFAULT_CBV_POSITION 0 // Defines the default value of "nmCbvPosition" config parameter.
#define NID_DATA_SIZE 1U       // Node identifier data size(in bytes)
#define CBV_DATA_SIZE 1U       // Control bit vector data size(in bytes)

// definition of bit mask in Control Bit Vector
#define RMR_BIT_MASK 0x01U  // Bit mask for Repeat Message Request Bit
#define PNSR_BIT_MASK 0x02U // Bit mask for PN Shutdown Request Bit
// 0x04U is reserved bit
#define NMCSR_BIT_MASK 0x08U // Bit mask for NM Coordinator Sleep Ready Bit
#define AW_BIT_MASK 0x10U    // Bit mask for Active Wakeup Bit
#define PNL_BIT_MASK 0x20U   // Bit mask for Partial Network Learning Bit
#define PNI_BIT_MASK 0x40U   // Bit mask for Partial Network Information Bit
// 0x80 is reserved bit

namespace nm
{
const ara::core::Array<std::pair<int32_t, int32_t>, MAX_POS_SETTING> k_udpNmPduValidPosSettings{
    {std::make_pair(UDPNM_PDU_OFF, UDPNM_PDU_OFF),
     std::make_pair(0, 1),
     std::make_pair(1, 0),
     std::make_pair(UDPNM_PDU_OFF, 0),
     std::make_pair(0, UDPNM_PDU_OFF),
     std::make_pair(UDPNM_PDU_OFF, 1),
     std::make_pair(1, UDPNM_PDU_OFF)}};

using PduLengthType = uint16_t;

/// @brief: Stores pniBit data
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CBVInfo
{
    bool m_pniBit;
};

/// @brief: Stores NM message data after parsing NM message payload
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CNmMessageData
{
    /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    CBVInfo m_cbvInfo;
    ara::core::Vector<uint32_t> m_requestedPncIdentifiers;
    bool m_hasNodeId;
    uint8_t m_nodeId;
};

/// @brief: Stores NM message configuration
class CNmMessageConfig
{
public:
    explicit CNmMessageConfig(const CNmChannelConfig& f_channelConfig);
    ~CNmMessageConfig();
    // rule of five
    CNmMessageConfig()                                   = delete;
    CNmMessageConfig(const CNmMessageConfig&)            = delete;
    CNmMessageConfig(CNmMessageConfig&&)                 = delete;
    CNmMessageConfig& operator=(const CNmMessageConfig&) = delete;
    CNmMessageConfig& operator=(CNmMessageConfig&&)      = delete;

public:
    /* RULECHECKER_comment(1, 7, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    int32_t m_nmNidPosition;
    int32_t m_nmCbvPosition;
    bool m_allNmMessagesKeepAwake;
    bool m_nmPncParticipation;
    uint32_t m_pncVectorLength;
    uint32_t m_pncVectorOffset;
    ara::core::Vector<uint32_t> m_pncIdentifiers;
};

/// @brief: Parse NM message
class CNmMessageParser
{
public:
    explicit CNmMessageParser(const CNmMessageConfig& f_config);
    ~CNmMessageParser();
    // rule of five
    CNmMessageParser()                                   = delete;
    CNmMessageParser(const CNmMessageParser&)            = delete;
    CNmMessageParser(CNmMessageParser&&)                 = delete;
    CNmMessageParser& operator=(const CNmMessageParser&) = delete;
    CNmMessageParser& operator=(CNmMessageParser&&)      = delete;

    /// parse NM message payload
    /// @param f_messageSrc NM message payload that is parse target
    /// @param f_messageLength NM message length that is parse target
    /// @param f_messageDst NM message data after parsed (out param)
    /// @return parsing result (true: success , false: failure)
    bool parse(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_messageSrc,
               uint32_t f_messageLength,
               CNmMessageData& f_messageDst) const;

private:
    /// parse PNI bit in NM message payload
    /// @param f_messageSrc NM message payload that is parse target
    /// @param f_messageLength NM message length that is parse target
    /// @param f_pniBit PNI bit (out param)
    /// @return parsing result (true: success , false: failure)
    bool parsePniBit(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_messageSrc,
                     uint32_t f_messageLength,
                     bool& f_pniBit) const;
    /// parse PNInfo bit in NM message payload
    /// @param f_messageSrc NM message payload that is parse target
    /// @param f_messageLength NM message length that is parse target
    /// @param f_requestedPncIdentifiers requested PncIdentifiers (out param)
    /// @return parsing result (true: success , false: failure)
    bool parseRequestedPncidentifiers(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_messageSrc,
                                      uint32_t f_messageLength,
                                      ara::core::Vector<uint32_t>& f_requestedPncIdentifiers) const;

private:
    const CNmMessageConfig& m_config;
};

/// @brief: Determine whether to filter received messages
class CNmMessageFilter
{
public:
    explicit CNmMessageFilter(const CNmMessageConfig& f_config);
    ~CNmMessageFilter();
    // rule of five
    CNmMessageFilter()                                   = delete;
    CNmMessageFilter(const CNmMessageFilter&)            = delete;
    CNmMessageFilter(CNmMessageFilter&&)                 = delete;
    CNmMessageFilter& operator=(const CNmMessageFilter&) = delete;
    CNmMessageFilter& operator=(CNmMessageFilter&&)      = delete;

    /// check NM message based on the NM message filter algorithms
    /// @param f_message NM message data that is check target
    /// @return check result (true: not filter target, false: filter target)
    bool isFilterTarget(const CNmMessageData& f_message) const;

private:
    const CNmMessageConfig& m_config;
};

/// @brief: Mediate between sending and receiving NM messages.
class CNmMessage
{
public:
    class CNmMessageReceivedHandler
    {
    public:
        virtual ~CNmMessageReceivedHandler() = default;
        // rule of five
        CNmMessageReceivedHandler()                                            = default;
        CNmMessageReceivedHandler(const CNmMessageReceivedHandler&)            = delete;
        CNmMessageReceivedHandler(CNmMessageReceivedHandler&&)                 = delete;
        CNmMessageReceivedHandler& operator=(const CNmMessageReceivedHandler&) = delete;
        CNmMessageReceivedHandler& operator=(CNmMessageReceivedHandler&&)      = delete;

        /// Notify that a NM message has been received
        virtual void onNotified(const CNmMessageData& f_message) = 0;
    };

    class CNmMessageSentHandler
    {
    public:
        virtual ~CNmMessageSentHandler() = default;
        // rule of five
        CNmMessageSentHandler()                                        = default;
        CNmMessageSentHandler(const CNmMessageSentHandler&)            = delete;
        CNmMessageSentHandler(CNmMessageSentHandler&&)                 = delete;
        CNmMessageSentHandler& operator=(const CNmMessageSentHandler&) = delete;
        CNmMessageSentHandler& operator=(CNmMessageSentHandler&&)      = delete;

        /// Notify that a NM message has been sent
        virtual void onNotified(const CNmMessageData& f_message) = 0;
    };

    /// @brief: Stores handler for sending/receiving NM message
    template<typename HandlerType>
    class TNmMessageHandlerContainer
    {
    public:
        TNmMessageHandlerContainer()
        {
        }
        ~TNmMessageHandlerContainer()
        {
        }
        // rule of five
        TNmMessageHandlerContainer(const TNmMessageHandlerContainer&)            = delete;
        TNmMessageHandlerContainer(TNmMessageHandlerContainer&&)                 = delete;
        TNmMessageHandlerContainer& operator=(const TNmMessageHandlerContainer&) = delete;
        TNmMessageHandlerContainer& operator=(TNmMessageHandlerContainer&&)      = delete;

        /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
        void addHandler(std::shared_ptr<HandlerType> f_handler)
        {
            /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
            auto iter = std::find_if(m_handlerList.begin(),
                                     m_handlerList.end(),
                                     [&f_handler](std::weak_ptr<HandlerType> _handler) {
                                         return _handler.lock() == f_handler;
                                     });
            if (iter == m_handlerList.end())
            {
                m_handlerList.push_back(f_handler);
            }
        }

        /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
        void removeHandler(std::shared_ptr<HandlerType> f_handler)
        {
            /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
            auto iter = std::find_if(m_handlerList.begin(),
                                     m_handlerList.end(),
                                     [&f_handler](std::weak_ptr<HandlerType> _handler) {
                                         return _handler.lock() == f_handler;
                                     });
            if (iter != m_handlerList.end())
            {
                static_cast<void>(m_handlerList.erase(iter));
            }
        }

        void notify(const CNmMessageData& f_message)
        {
            sweep();
            /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
            static_cast<void>(std::for_each(m_handlerList.begin(),
                                            m_handlerList.end(),
                                            [&f_message](std::weak_ptr<HandlerType> _handler) {
                                                _handler.lock()->onNotified(f_message);
                                            }));
        }

    private:
        void sweep()
        {
            /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
            static_cast<void>(m_handlerList.erase(std::remove_if(m_handlerList.begin(),
                                                                 m_handlerList.end(),
                                                                 [](std::weak_ptr<HandlerType> _handler) {
                                                                     return _handler.expired();
                                                                 }),
                                                  m_handlerList.end()));
        }

    private:
        ara::core::Vector<std::weak_ptr<HandlerType>> m_handlerList{};
    };

public:
    /// Call the send request handler.
    void requestSendNmMessage() const;
    /// Sets the corresponding bit specified with pncIdentifier in the PN request information
    /// @param f_pncIdentifier target bit position
    /// @param f_value set value : if specified true then target bit is set to 1, others is set to 0.
    void setPnBit(uint32_t f_pncIdentifier, bool f_value);
    /// Gets the value of the real message length.
    /// @return real message length
    uint32_t getLength() const;
    /// Gets the value of the start address of buffer.
    /// @return start address of buffer
    uint8_t* getBuffer();
    /// Invokes the registered callback function after a message is sent successfully.
    void onMessageSent();
    /// Add NM message sent handler
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void addNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler> f_handler);
    /// Remove NM message sent handler
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void removeNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler> f_handler);
    /// Invokes the registered callback function after a message is received.
    /// @param f_message received message payload
    /// @param f_messageLength received message length
    void onMessageReceived(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_message, uint32_t f_messageLength);
    /// Add NM message received handler
    /// @param f_handler handler
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void addNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler> f_handler);
    /// Remove NM message received handler
    /// @param f_handler handler
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void removeNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler> f_handler);
    /// Register NM message send request handler
    /// This function must be called on the same thread that calls unregisterNmMessageSendRequestHandler.
    /// @param f_handler handler
    void registerNmMessageSendRequestHandler(const std::function<void(void)>& f_handler);
    /// Uregister NM message send request handler
    /// This function must be called on the same thread that calls registerNmMessageSendRequestHandler.
    void unregisterNmMessageSendRequestHandler();
    explicit CNmMessage(const CNmChannelConfig& f_channelConfig);
    ~CNmMessage();
    // rule of five
    CNmMessage()                             = delete;
    CNmMessage(const CNmMessage&)            = delete;
    CNmMessage(CNmMessage&&)                 = delete;
    CNmMessage& operator=(const CNmMessage&) = delete;
    CNmMessage& operator=(CNmMessage&&)      = delete;

private:
    CNmMessageConfig m_config;
    ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> m_buffer;
    CNmMessageParser m_nmMessageParser;
    CNmMessageFilter m_nmMessageFilter;
    TNmMessageHandlerContainer<CNmMessageSentHandler> m_sentHandlerContainer;
    TNmMessageHandlerContainer<CNmMessageReceivedHandler> m_receivedHandlerContainer;
    std::function<void(void)> m_sendRequestHandler{};
};

} // namespace nm

#endif
