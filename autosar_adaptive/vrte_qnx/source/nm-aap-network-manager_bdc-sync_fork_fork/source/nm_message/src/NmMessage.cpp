//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmExclusiveControlObject.h>
#include <NmMessage.h>
#include <algorithm>
#include <climits> // used for CHAR_BIT
#include <mutex>

namespace nm
{

// implimentation of CNmMessageConfig
CNmMessageConfig::CNmMessageConfig(const CNmChannelConfig& f_channelConfig)
    : m_nmNidPosition(f_channelConfig.m_nmNidPosition),
      m_nmCbvPosition(f_channelConfig.m_nmCbvPosition),
      m_allNmMessagesKeepAwake(f_channelConfig.m_allNmMessagesKeepAwake),
      m_nmPncParticipation(f_channelConfig.m_nmPncParticipation),
      m_pncVectorLength(f_channelConfig.m_pncVectorLength),
      m_pncVectorOffset(f_channelConfig.m_pncVectorOffset),
      m_pncIdentifiers(f_channelConfig.m_pncIdentifiers)
{
    // valid check for message configuration
    bool valid = std::any_of(std::begin(k_udpNmPduValidPosSettings),
                             std::end(k_udpNmPduValidPosSettings),
                             [&f_channelConfig](const std::pair<int32_t, int32_t>& setting) {
                                 return ((setting.first == f_channelConfig.m_nmNidPosition)
                                         && (setting.second == f_channelConfig.m_nmCbvPosition));
                             });
    if (!valid)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "Configuration error for the nmNidPosition and nmCbvPosition.";
        m_nmNidPosition = DEFAULT_NID_POSITION;
        m_nmCbvPosition = DEFAULT_CBV_POSITION;
    }

    if (m_pncVectorOffset + m_pncVectorLength > UDPNM_PDU_LENGTH_MAX)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "The configuration of PNInfo range is more then allowed MAX PDU Length.";
        m_nmPncParticipation = false;
        m_pncVectorLength    = 0U;
        m_pncVectorOffset    = 0U;
    }
}

// implimentation of CNmMessageParser
CNmMessageParser::CNmMessageParser(const CNmMessageConfig& f_config) : m_config(f_config)
{
}

CNmMessageParser::~CNmMessageParser()
{
}

bool CNmMessageParser::parse(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_messageSrc,
                             uint32_t f_messageLength,
                             CNmMessageData& f_messageDst) const
{
    // parse Source Node Identifier
    f_messageDst.m_nodeId    = 0U;
    f_messageDst.m_hasNodeId = (m_config.m_nmNidPosition != UDPNM_PDU_OFF);
    if (f_messageDst.m_hasNodeId && (f_messageLength > static_cast<uint32_t>(m_config.m_nmNidPosition)))
    {
        f_messageDst.m_nodeId = f_messageSrc[static_cast<size_t>(m_config.m_nmNidPosition)];
    }
    else
    {
        // consider NodeId invalid if NodeId parsing fails
        f_messageDst.m_hasNodeId = false;
    }

    // parse PNI bit
    bool result = parsePniBit(f_messageSrc, f_messageLength, f_messageDst.m_cbvInfo.m_pniBit);
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "pniBit[" << f_messageDst.m_cbvInfo.m_pniBit << "].";

    if (result)
    {
        if (m_config.m_nmPncParticipation && f_messageDst.m_cbvInfo.m_pniBit)
        {
            // parse pncIdentifier
            result = parseRequestedPncidentifiers(f_messageSrc, f_messageLength, f_messageDst.m_requestedPncIdentifiers);
        }
    }

    return result;
}

bool CNmMessageParser::parsePniBit(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_messageSrc,
                                   uint32_t f_messageLength,
                                   bool& f_pniBit) const
{
    bool result            = false;
    uint32_t messageLength = std::min<uint32_t>(static_cast<uint32_t>(f_messageSrc.size()), f_messageLength);
    if (static_cast<uint16_t>(m_config.m_nmCbvPosition) < messageLength)
    {
        f_pniBit = (f_messageSrc[static_cast<size_t>(m_config.m_nmCbvPosition)] & PNI_BIT_MASK) != 0U ? true : false;
        result   = true;
    }
    else
    {
        nm::s_logManager.getLogger()->LogWarn()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "fail to parse PNI bit(mismatch between configuration and NM message length)";
        result = false;
    }
    return result;
}

bool CNmMessageParser::parseRequestedPncidentifiers(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_messageSrc,
                                                    uint32_t f_messageLength,
                                                    ara::core::Vector<uint32_t>& f_requestedPncIdentifiers) const
{
    bool result                   = false;
    uint32_t messageLength        = std::min<uint32_t>(static_cast<uint32_t>(f_messageSrc.size()), f_messageLength);
    uint16_t bufferElementBitSize = static_cast<uint16_t>(sizeof(f_messageSrc[0U])) * static_cast<uint16_t>(CHAR_BIT);

    auto pncVectorEndOffset = m_config.m_pncVectorOffset + m_config.m_pncVectorLength - 1U;
    if ((pncVectorEndOffset > 0U) && (pncVectorEndOffset < messageLength))
    {
        for (auto bufferIndex = m_config.m_pncVectorOffset; bufferIndex <= pncVectorEndOffset; ++bufferIndex)
        {
            for (uint32_t offset = 0U; offset < bufferElementBitSize; ++offset)
            {
                uint32_t pncIdentifier       = (bufferElementBitSize * bufferIndex) + offset;
                uint32_t bitMaskBuffer       = (static_cast<uint32_t>(1) << offset);
                uint8_t pncIdentifierBitMask = static_cast<uint8_t>(bitMaskBuffer);

                bool isRequested = (f_messageSrc[static_cast<size_t>(bufferIndex)] & pncIdentifierBitMask) != 0U;
                if (isRequested)
                {
                    f_requestedPncIdentifiers.emplace_back(pncIdentifier);
                }
            }
        }
        result = true;
    }
    else
    {
        nm::s_logManager.getLogger()->LogWarn()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "fail to parse PnInfo bit(mismatch between configuration and NM message length)";
        result = false;
    }

    return result;
}

// implimentation of CNmMessageFilter
CNmMessageFilter::CNmMessageFilter(const CNmMessageConfig& f_config) : m_config(f_config)
{
}

CNmMessageFilter::~CNmMessageFilter()
{
}

bool CNmMessageFilter::isFilterTarget(const CNmMessageData& f_message) const
{
    bool ret = false;
    if (!m_config.m_nmPncParticipation)
    {
        ret = false;
    }
    else
    {
        if (m_config.m_allNmMessagesKeepAwake)
        {
            ret = false;
        }
        else
        {
            if (!f_message.m_cbvInfo.m_pniBit)
            {
                ret = true;
            }
            else
            {
                bool isRelevantMessage = std::any_of(m_config.m_pncIdentifiers.begin(),
                                                     m_config.m_pncIdentifiers.end(),
                                                     [&f_message](uint32_t configuredPncIdentifier) {
                                                         bool isRequested
                                                             = (std::find(f_message.m_requestedPncIdentifiers.begin(),
                                                                          f_message.m_requestedPncIdentifiers.end(),
                                                                          configuredPncIdentifier)
                                                                != f_message.m_requestedPncIdentifiers.end());
                                                         return isRequested;
                                                     });
                ret                    = !isRelevantMessage;
            }
        }
    }
    return ret;
}

// implimentation of CNmMessage
void CNmMessage::onMessageSent()
{
    CNmMessageData messageData;
    if (!m_nmMessageParser.parse(m_buffer, getLength(), messageData))
    {
        nm::s_logManager.getLogger()->LogError()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "sent a NM message with an invalid format.";
        return;
    }

    {
        std::lock_guard<std::mutex> lk(s_sentCallbackMutex);
        m_sentHandlerContainer.notify(messageData);
    }
}

void CNmMessage::onMessageReceived(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_message,
                                   uint32_t f_messageLength)
{
    CNmMessageData messageData;
    if (!m_nmMessageParser.parse(f_message, f_messageLength, messageData))
    {
        nm::s_logManager.getLogger()->LogError()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "received a NM message with an invalid format.";
        return;
    }

    if (m_nmMessageFilter.isFilterTarget(messageData))
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "filtered the received NM messages.";
    }
    else
    {
        std::lock_guard<std::mutex> lk(s_receivedCallbackMutex);
        m_receivedHandlerContainer.notify(messageData);
    }
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void CNmMessage::addNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler> f_handler)
{
    std::lock_guard<std::mutex> lk(s_sentCallbackMutex);
    m_sentHandlerContainer.addHandler(f_handler);
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void CNmMessage::removeNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler> f_handler)
{
    std::lock_guard<std::mutex> lk(s_sentCallbackMutex);
    m_sentHandlerContainer.removeHandler(f_handler);
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void CNmMessage::addNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler> f_handler)
{
    std::lock_guard<std::mutex> lk(s_receivedCallbackMutex);
    m_receivedHandlerContainer.addHandler(f_handler);
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void CNmMessage::removeNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler> f_handler)
{
    std::lock_guard<std::mutex> lk(s_receivedCallbackMutex);
    m_receivedHandlerContainer.removeHandler(f_handler);
}

void CNmMessage::registerNmMessageSendRequestHandler(const std::function<void(void)>& f_handler)
{
    m_sendRequestHandler = f_handler;
}

void CNmMessage::unregisterNmMessageSendRequestHandler()
{
    m_sendRequestHandler = nullptr;
}

void CNmMessage::requestSendNmMessage() const
{
    if (m_sendRequestHandler)
    {
        m_sendRequestHandler();
    }
}

void CNmMessage::setPnBit(uint32_t f_pncIdentifier, bool f_value)
{
    uint16_t bufferElementBitSize = static_cast<uint16_t>(sizeof(m_buffer[0U])) * static_cast<uint16_t>(CHAR_BIT);
    uint32_t byteOffsetInNmPDU    = (f_pncIdentifier / bufferElementBitSize);
    if (byteOffsetInNmPDU >= m_buffer.size())
    {
        nm::s_logManager.getLogger()->LogError()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "invalid pncIdentifier was specified. pncIdentifier=" << f_pncIdentifier;
        return;
    }
    uint32_t bitOffsetInTargetByteData = (f_pncIdentifier % bufferElementBitSize);
    uint32_t bitMaskBuffer             = (static_cast<uint32_t>(1) << bitOffsetInTargetByteData);
    uint8_t targetPnBitMask            = static_cast<uint8_t>(bitMaskBuffer);

    if (f_value)
    {
        std::lock_guard<std::mutex> lk(s_sendBufferMutex);
        m_buffer[static_cast<size_t>(byteOffsetInNmPDU)] |= static_cast<uint8_t>(targetPnBitMask);
    }
    else
    {
        std::lock_guard<std::mutex> lk(s_sendBufferMutex);
        m_buffer[static_cast<size_t>(byteOffsetInNmPDU)] &= static_cast<uint8_t>(~targetPnBitMask);
    }
}

uint32_t CNmMessage::getLength() const
{
    uint32_t length = 0U;

    // UserData is not considered because it is not supported yet.
    if (m_config.m_nmPncParticipation)
    {
        length = m_config.m_pncVectorOffset + m_config.m_pncVectorLength;
    }
    else
    {
        // If PN is disabled and both Cbv and Nid are set to 0 or 1, the length is 2.
        // If PN is disabled and either Cbv or Nid is off, the length are as follows.
        // If the other is off, the length is 0.
        // If the other is 0, the length is 1.
        // If the other is 1, the length is 2.
        // If other than above, the length is 0.
        if ((m_config.m_nmCbvPosition != UDPNM_PDU_OFF) || (m_config.m_nmNidPosition != UDPNM_PDU_OFF))
        {
            if ((m_config.m_nmCbvPosition == 1) || (m_config.m_nmNidPosition == 1))
            {
                length = CBV_DATA_SIZE + NID_DATA_SIZE;
            }
            else if (m_config.m_nmCbvPosition == 0)
            {
                length = CBV_DATA_SIZE;
            }
            else if (m_config.m_nmNidPosition == 0)
            {
                length = NID_DATA_SIZE;
            }
            else
            {
                length = 0U;
            }
        }
        else
        {
            length = 0U;
        }
    }

    if (length > UDPNM_PDU_LENGTH_MAX)
    {
        length = UDPNM_PDU_LENGTH_MAX;
    }

    return length;
}

uint8_t* CNmMessage::getBuffer()
{
    return m_buffer.data();
}

CNmMessageConfig::~CNmMessageConfig()
{
}

CNmMessage::CNmMessage(const CNmChannelConfig& f_channelConfig)
    : m_config(f_channelConfig),
      m_buffer{},
      m_nmMessageParser(m_config),
      m_nmMessageFilter(m_config),
      m_sentHandlerContainer(),
      m_receivedHandlerContainer()
{
    // initialize NM message PDU buffer

    // set NID
    if (m_config.m_nmNidPosition != UDPNM_PDU_OFF)
    {
        m_buffer[static_cast<size_t>(m_config.m_nmNidPosition)] = static_cast<uint8_t>(f_channelConfig.m_nmNodeId);
    }

    // set CBV
    if (m_config.m_nmCbvPosition != UDPNM_PDU_OFF)
    {
        // set PNI bit.
        if (m_config.m_nmPncParticipation)
        {
            m_buffer[static_cast<size_t>(m_config.m_nmCbvPosition)] |= static_cast<uint8_t>(PNI_BIT_MASK);
        }
        else
        {
            m_buffer[static_cast<size_t>(m_config.m_nmCbvPosition)] &= static_cast<uint8_t>(~PNI_BIT_MASK);
        }

        // other bits are all 0 (not supported)
        m_buffer[static_cast<size_t>(m_config.m_nmCbvPosition)] &= static_cast<uint8_t>(~RMR_BIT_MASK);
        m_buffer[static_cast<size_t>(m_config.m_nmCbvPosition)] &= static_cast<uint8_t>(~PNSR_BIT_MASK);
        m_buffer[static_cast<size_t>(m_config.m_nmCbvPosition)] &= static_cast<uint8_t>(~NMCSR_BIT_MASK);
        m_buffer[static_cast<size_t>(m_config.m_nmCbvPosition)] &= static_cast<uint8_t>(~AW_BIT_MASK);
        m_buffer[static_cast<size_t>(m_config.m_nmCbvPosition)] &= static_cast<uint8_t>(~PNL_BIT_MASK);
    }
}

CNmMessage::~CNmMessage()
{
}

} // namespace nm
