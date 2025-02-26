#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <NmChannelConfig.h>
#define private public
#include <NmMessage.h>
#undef private
#include <array>
#include <mutex>
#include <chrono>
#include <thread>
#include <climits> // used for CHAR_BIT

using ::testing::_;
using namespace nm;

namespace nm
{
std::mutex s_sentCallbackMutex;
std::mutex s_sendBufferMutex;
std::mutex s_receivedCallbackMutex;
} // namespace nm

#define UDPNM_PDU_OFF 0x7FFFFFFF     // UdpNm Off value to be used by cbvPosition and nidPosition
#define CFG_DEFAULT_NID_POSITION 1            ///< Defines the default value of "nmNidPosition" config parameter.
#define CFG_DEFAULT_CBV_POSITION 0            ///< Defines the default value of "nmCbvPosition" config parameter.

class CNmMessageInvalidSettingTest : public testing::Test, public testing::WithParamInterface<CNmChannelConfig>
{
public:
    CNmMessageInvalidSettingTest() : cfg{0, 0U, 0, 0, 0xff, false, true, 50U, 20U, {}}, cfg2{18, 0U, 1, 1, 0xff, false, true, 50U, 20U, {}}
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig cfg;
    CNmChannelConfig cfg2; // this NmUserDataLength configuration is longer then allowed.
};

class NmMessageValidSettingTest : public testing::Test, public testing::WithParamInterface<CNmChannelConfig>
{
public:
    NmMessageValidSettingTest()
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
};

class NmMessageTest : public testing::Test
{
public:
    class CNmMessageReceivedHandler : public CNmMessage::CNmMessageReceivedHandler
    {
    public:
        CNmMessageReceivedHandler(NmMessageTest& f_testEnv) : m_testEnv(f_testEnv) {}
        ~CNmMessageReceivedHandler(){}
        void onNotified(const CNmMessageData& f_message) override
        {
            printMessageLog(f_message);
            m_testEnv.onNmMessageReceived(f_message);
        }
    public:
        NmMessageTest& m_testEnv;
    };

    class CNmMessageSentHandler : public CNmMessage::CNmMessageSentHandler
    {
    public:
        CNmMessageSentHandler(NmMessageTest& f_testEnv) : m_testEnv(f_testEnv) {}
        ~CNmMessageSentHandler(){}
        void onNotified(const CNmMessageData& f_message) override
        {
            printMessageLog(f_message);
            m_testEnv.onNmMessageSent(f_message);
        }
    public:
        NmMessageTest& m_testEnv;
    };

public:
    NmMessageTest()
        : m_channelConfig{ 0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, true, true, 6U, 2U, {} },
          m_sentHandler(std::make_shared<CNmMessageSentHandler>(*this)),
          m_receivedHandler(std::make_shared<CNmMessageReceivedHandler>(*this)),
          m_sentMessage{ { false } , {}, true, 0xff },
          m_receivedMessage{ { false }, {}, true, 0x01 },
          m_testHandlerCalled(false)
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    void onNmMessageReceived(const CNmMessageData& f_message)
    {
        m_receivedMessage = f_message;
        printMessageLog(m_receivedMessage);
    }
    void onNmMessageSent(const CNmMessageData& f_message)
    {
        m_sentMessage = f_message;
        printMessageLog(m_sentMessage);
    }
    void test_handler()
    {
        m_testHandlerCalled = true;
        std::cout << "invoke callback(test_handler)" << std::endl;
    }
 
public:
    CNmChannelConfig m_channelConfig;
    std::shared_ptr<CNmMessageSentHandler> m_sentHandler;
    std::shared_ptr<CNmMessageReceivedHandler> m_receivedHandler;
    CNmMessageData m_sentMessage;
    CNmMessageData m_receivedMessage;
    bool m_testHandlerCalled;
private:
    static void printMessageLog(const CNmMessageData& f_message)
    {
        std::cout << "PNI:" << f_message.m_cbvInfo.m_pniBit << std::endl;
        for(auto pncId : f_message.m_requestedPncIdentifiers)
        {
            std::cout << "pncIdentifier:" << pncId << std::endl;
        }
    }
};

class NmMessageParserTest : public testing::Test
{
public:
    NmMessageParserTest()
        : m_channelConfigPnEnabled{0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, false, true, 6U, 2U, {}},
          m_nmMessageConfigPnEnabled(m_channelConfigPnEnabled),
          m_parserPnEnabled(m_nmMessageConfigPnEnabled),
          m_channelConfigPnDisabled{0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, false, false, 6U, 2U, {}},
          m_nmMessageConfigPnDisabled(m_channelConfigPnDisabled),
          m_parserPnDisabled(m_nmMessageConfigPnDisabled)
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig m_channelConfigPnEnabled;
    CNmMessageConfig m_nmMessageConfigPnEnabled;
    CNmMessageParser m_parserPnEnabled;
    CNmChannelConfig m_channelConfigPnDisabled;
    CNmMessageConfig m_nmMessageConfigPnDisabled;
    CNmMessageParser m_parserPnDisabled;
};

class NmMessageFilterTest : public testing::Test, public testing::WithParamInterface<CNmChannelConfig>
{
public:
    NmMessageFilterTest()
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    bool hasCommonElement(const ara::core::Vector<uint32_t>& pncIdList1, const ara::core::Vector<uint32_t>& pncIdList2)
    {
        bool ret = false;
        for(const auto& pncId1: pncIdList1)
        {
            bool hasPncId1InMessage2 = std::any_of(pncIdList2.begin(), pncIdList2.end(),
                    [&pncId1] (uint32_t pncId2) { return pncId1 == pncId2; } );
            if(hasPncId1InMessage2)
            {
                std::cout << "detect common element : " << pncId1 << std::endl;
                ret = true;
                break;
            }
        }
        return ret;
    }
};

// Definition for NmMessageSendRequestHandler matching.
template<typename T, typename... U>
size_t getAddress(std::function<T(U...)> f) {
    typedef T(fnType)(U...);
    fnType ** fnPointer = f.template target<fnType*>();
    return (size_t) *fnPointer;
}

TEST_P(NmMessageValidSettingTest, validSetting_controlBitVectorAndNodeIdInRightPosition)
{
    auto hasCBV    = GetParam().m_nmCbvPosition != UDPNM_PDU_OFF;
    auto hasNodeId = GetParam().m_nmNidPosition != UDPNM_PDU_OFF;

    CNmMessage nm1(GetParam());

    // check getLength() function
    if(GetParam().m_nmPncParticipation)
    {
        EXPECT_EQ(nm1.getLength(), GetParam().m_pncVectorOffset + GetParam().m_pncVectorLength);
    }
    else
    {
        uint32_t length = 0U;
        auto cbvPos    = GetParam().m_nmCbvPosition;
        auto nodeIdPos = GetParam().m_nmNidPosition;

        if (hasCBV || hasNodeId)
        {
            if ((cbvPos == 1) || (nodeIdPos == 1))
            {
                length = 2U;
            }
            else if (cbvPos == 0)
            {
                length = 1U;
            }
            else if (nodeIdPos == 0)
            {
                length = 1U;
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
        EXPECT_EQ(nm1.getLength(), length);
    }

    if (hasCBV)
    {
        uint8_t cbvValue = 0U;
        if(GetParam().m_nmPncParticipation)
        {
            cbvValue = 0x40;
        }
        else
        {
            cbvValue = 0x00;
        }
        EXPECT_EQ(nm1.getBuffer()[GetParam().m_nmCbvPosition], cbvValue);
    }

    if (hasNodeId)
    {
        EXPECT_EQ(nm1.getBuffer()[GetParam().m_nmNidPosition], GetParam().m_nmNodeId);
    }
}

TEST_F(CNmMessageInvalidSettingTest, invalidSetting_controlBitVectorAndNodeIdInDefaultPosition)
{
    CNmMessage nm1(cfg);
    EXPECT_EQ(nm1.getBuffer()[CFG_DEFAULT_CBV_POSITION], 0x00);
    EXPECT_EQ(nm1.getBuffer()[CFG_DEFAULT_NID_POSITION], cfg.m_nmNodeId);
}

TEST_F(NmMessageTest, requestSendNmMessage_normal)
{
    CNmMessage nm1(m_channelConfig);
    nm1.registerNmMessageSendRequestHandler([this]() -> void { this->test_handler(); });
    nm1.requestSendNmMessage();
    EXPECT_TRUE(m_testHandlerCalled);
}

TEST_F(NmMessageTest, requestSendNmMessage_noHandler)
{
    CNmMessage nm1(m_channelConfig);
    nm1.requestSendNmMessage();
    EXPECT_FALSE(m_testHandlerCalled);
}

TEST_F(NmMessageTest, unregisterNmMessageSendRequestHandler_normal)
{
    CNmMessage nm1(m_channelConfig);
    nm1.registerNmMessageSendRequestHandler([this]() -> void { this->test_handler(); });
    nm1.unregisterNmMessageSendRequestHandler();
    EXPECT_EQ(nm1.m_sendRequestHandler, nullptr);
}

TEST_F(NmMessageTest, validPncIdentifier_setPnBit)
{
    CNmMessage nm1(m_channelConfig);

    // set Min
    {
        uint32_t pncId = m_channelConfig.m_pncVectorOffset * CHAR_BIT;
        uint16_t bufferOffset = static_cast<uint16_t>(pncId / CHAR_BIT);
        nm1.setPnBit(pncId, true);
        EXPECT_EQ(nm1.getBuffer()[bufferOffset], 0x01);
        nm1.setPnBit(pncId, false);
        EXPECT_EQ(nm1.getBuffer()[bufferOffset], 0x00);
    }

    // set Mid 
    {
        uint32_t pncId = m_channelConfig.m_pncVectorOffset * CHAR_BIT + 1;
        uint16_t bufferOffset = static_cast<uint16_t>(pncId / CHAR_BIT);
        nm1.setPnBit(pncId, true);
        EXPECT_EQ(nm1.getBuffer()[bufferOffset], 0x02);
        nm1.setPnBit(pncId, false);
        EXPECT_EQ(nm1.getBuffer()[bufferOffset], 0x00);
    }

    // set Max
    {
        uint32_t pncId = (m_channelConfig.m_pncVectorOffset + m_channelConfig.m_pncVectorLength) * CHAR_BIT - 1;
        uint16_t bufferOffset = static_cast<uint16_t>(pncId / CHAR_BIT);
        nm1.setPnBit(pncId, true);
        EXPECT_EQ(nm1.getBuffer()[bufferOffset], 0x80);
        nm1.setPnBit(pncId, false);
        EXPECT_EQ(nm1.getBuffer()[bufferOffset], 0x00);
    }
}

TEST_F(NmMessageTest, invalidPncIdentifier_setPnBit)
{
    CNmMessage nm1(m_channelConfig);

    // copy buffer before set pnbit
    uint8_t msgBufferBeforeSetPnBit[8] = {};
    memcpy(msgBufferBeforeSetPnBit, nm1.getBuffer(), nm1.getLength());

    // out of range
    uint32_t invalidPncId = (m_channelConfig.m_pncVectorOffset + m_channelConfig.m_pncVectorLength) * CHAR_BIT;
    nm1.setPnBit(invalidPncId, true);
    EXPECT_EQ(memcmp(msgBufferBeforeSetPnBit, nm1.getBuffer(), nm1.getLength()), 0);

    nm1.setPnBit(invalidPncId, false);
    EXPECT_EQ(memcmp(msgBufferBeforeSetPnBit, nm1.getBuffer(), nm1.getLength()), 0);
}

TEST_F(NmMessageTest, onMessageSent_pniBitIsTrue)
{
    CNmChannelConfig channelConfig = { 0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, true, true, 6U, 2U, {} };
    CNmMessage nm1(channelConfig);

    // register sent callback
    nm1.addNmMessageSentHandler(m_sentHandler);

    // update send buffer
    nm1.setPnBit(16U, true);
    nm1.setPnBit(18U, true);
    nm1.onMessageSent();
    EXPECT_TRUE(m_sentMessage.m_cbvInfo.m_pniBit);
    EXPECT_TRUE(m_sentMessage.m_requestedPncIdentifiers.size() == 2);
    EXPECT_TRUE(std::find(m_sentMessage.m_requestedPncIdentifiers.begin(), m_sentMessage.m_requestedPncIdentifiers.end(), 16U)
                        != m_sentMessage.m_requestedPncIdentifiers.end());
    EXPECT_TRUE(std::find(m_sentMessage.m_requestedPncIdentifiers.begin(), m_sentMessage.m_requestedPncIdentifiers.end(), 18U)
                        != m_sentMessage.m_requestedPncIdentifiers.end());

    // update send buffer
    nm1.setPnBit(16U, true);
    nm1.setPnBit(18U, false);
    nm1.onMessageSent();
    EXPECT_TRUE(m_sentMessage.m_requestedPncIdentifiers.size() == 1);
    EXPECT_TRUE(m_sentMessage.m_cbvInfo.m_pniBit);
    EXPECT_TRUE(std::find(m_sentMessage.m_requestedPncIdentifiers.begin(), m_sentMessage.m_requestedPncIdentifiers.end(), 16U)
                        != m_sentMessage.m_requestedPncIdentifiers.end());
    EXPECT_FALSE(std::find(m_sentMessage.m_requestedPncIdentifiers.begin(), m_sentMessage.m_requestedPncIdentifiers.end(), 18U)
                        != m_sentMessage.m_requestedPncIdentifiers.end());

    // unregister sent callback
    nm1.removeNmMessageSentHandler(m_sentHandler);
    CNmMessageData sentMessageBeoreUpdated = m_sentMessage;

    // do not update sendMessage after unregister sent callback
    nm1.setPnBit(16U, false);
    nm1.setPnBit(18U, false);
    nm1.onMessageSent();
    EXPECT_TRUE(m_sentMessage.m_requestedPncIdentifiers.size() == 1);
    EXPECT_TRUE(m_sentMessage.m_cbvInfo.m_pniBit == sentMessageBeoreUpdated.m_cbvInfo.m_pniBit);
    EXPECT_TRUE(m_sentMessage.m_requestedPncIdentifiers == sentMessageBeoreUpdated.m_requestedPncIdentifiers);
}

TEST_F(NmMessageTest, onMessageSent_pniBitIsFalse)
{
    CNmChannelConfig channelConfig = { 0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, true, false, 6U, 2U, {} };
    CNmMessage nm1(channelConfig);

    // register sent callback
    nm1.addNmMessageSentHandler(m_sentHandler);

    // update send buffer
    nm1.setPnBit(16U, true);
    nm1.setPnBit(18U, true);
    nm1.onMessageSent();
    EXPECT_FALSE(m_sentMessage.m_cbvInfo.m_pniBit);
    EXPECT_TRUE(m_sentMessage.m_requestedPncIdentifiers.empty());
}

TEST_F(NmMessageTest, onMessageReceived)
{
    CNmChannelConfig channelConfig = {
            0,
            0U,
            CFG_DEFAULT_NID_POSITION,
            CFG_DEFAULT_CBV_POSITION,
            0xff,
            false,
            true,
            6U,
            2U,
            { 16U, 20U, 32U } // own pncIdenifier : 16, 20, 32
    };
    CNmMessage nm1(channelConfig);

    // register received callback
    nm1.addNmMessageReceivedHandler(m_receivedHandler);

    // pncIdentifier 16, 28, 32 is required.(own pncIdentifier is contained in message)
    {
        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = {0x40, 0, 0x01, 0x10, 0x01};
        nm1.onMessageReceived(dummyReceivedMessage, 8U);

        EXPECT_TRUE(m_receivedMessage.m_cbvInfo.m_pniBit);
        EXPECT_TRUE(m_receivedMessage.m_requestedPncIdentifiers.size() == 3);
        EXPECT_TRUE(std::find(m_receivedMessage.m_requestedPncIdentifiers.begin(), m_receivedMessage.m_requestedPncIdentifiers.end(), 16U)
                            != m_receivedMessage.m_requestedPncIdentifiers.end());
        EXPECT_TRUE(std::find(m_receivedMessage.m_requestedPncIdentifiers.begin(), m_receivedMessage.m_requestedPncIdentifiers.end(), 28U)
                            != m_receivedMessage.m_requestedPncIdentifiers.end());
        EXPECT_TRUE(std::find(m_receivedMessage.m_requestedPncIdentifiers.begin(), m_receivedMessage.m_requestedPncIdentifiers.end(), 32U)
                            != m_receivedMessage.m_requestedPncIdentifiers.end());
    }

    // pncIdentifier 24 is required. (own pncIdentifier is not contained in message)
    {
        CNmMessageData receivedMessageBeoreUpdated = m_receivedMessage;
        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = {0x40, 0, 0x00, 0x01, 0x00};
        nm1.onMessageReceived(dummyReceivedMessage, 8U);

        // message is not updated because message should be filtered.
        EXPECT_TRUE(m_receivedMessage.m_cbvInfo.m_pniBit == receivedMessageBeoreUpdated.m_cbvInfo.m_pniBit);
        EXPECT_TRUE(m_receivedMessage.m_requestedPncIdentifiers == receivedMessageBeoreUpdated.m_requestedPncIdentifiers);
    }

    // unregister received callback
    nm1.removeNmMessageReceivedHandler(m_receivedHandler);

    // pncIdentifier 16, 25, 32 is required.(own pncIdentifier is contained in message)
    {
        CNmMessageData receivedMessageBeoreUpdated = m_receivedMessage;
        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = {0x40, 0, 0x01, 0x04, 0x01};
        nm1.onMessageReceived(dummyReceivedMessage, 8U);

        // do not update receivedMessage after unregister received callback
        EXPECT_TRUE(m_receivedMessage.m_cbvInfo.m_pniBit == receivedMessageBeoreUpdated.m_cbvInfo.m_pniBit);
        EXPECT_TRUE(m_receivedMessage.m_requestedPncIdentifiers == receivedMessageBeoreUpdated.m_requestedPncIdentifiers);
    }
}

TEST_F(NmMessageParserTest, parse_shallParseNmMessageCorrectlyPnEnabled)
{
    // PNI true, pncIdentifier 16(min), 28(mid), 63(max) is required
    {
        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = { 0x40, 0, 0x01, 0x10, 0x00, 0x00, 0x00, 0x80 };
        CNmMessageData parseResult;
        EXPECT_TRUE(m_parserPnEnabled.parse(dummyReceivedMessage, 8U, parseResult));
        EXPECT_TRUE(parseResult.m_cbvInfo.m_pniBit);
        EXPECT_TRUE(parseResult.m_requestedPncIdentifiers.size() == 3);
        EXPECT_TRUE(std::find(parseResult.m_requestedPncIdentifiers.begin(), parseResult.m_requestedPncIdentifiers.end(), 16U)
                            != parseResult.m_requestedPncIdentifiers.end());
        EXPECT_TRUE(std::find(parseResult.m_requestedPncIdentifiers.begin(), parseResult.m_requestedPncIdentifiers.end(), 28U)
                            != parseResult.m_requestedPncIdentifiers.end());
        EXPECT_TRUE(std::find(parseResult.m_requestedPncIdentifiers.begin(), parseResult.m_requestedPncIdentifiers.end(), 63U)
                            != parseResult.m_requestedPncIdentifiers.end());
    }

    // PNI false
    {
        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = {0x00, 0, 0x01, 0x10, 0x01};
        CNmMessageData parseResult;
        EXPECT_TRUE(m_parserPnEnabled.parse(dummyReceivedMessage, 8U, parseResult));
        EXPECT_FALSE(parseResult.m_cbvInfo.m_pniBit);
        EXPECT_TRUE(parseResult.m_requestedPncIdentifiers.empty());
    }
}

TEST_F(NmMessageParserTest, parse_shallParseNmMessageCorrectlyPnDisabled)
{
    // PNI true, pncIdentifier 16(min), 28(mid), 63(max) is required
    {
        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = { 0x40, 0, 0x01, 0x10, 0x00, 0x00, 0x00, 0x80 };
        CNmMessageData parseResult;
        EXPECT_TRUE(m_parserPnDisabled.parse(dummyReceivedMessage, 8U, parseResult));
        EXPECT_TRUE(parseResult.m_cbvInfo.m_pniBit);
        EXPECT_TRUE(parseResult.m_requestedPncIdentifiers.empty());
    }

    // PNI false
    {
        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = {0x00, 0, 0x01, 0x10, 0x01};
        CNmMessageData parseResult;
        EXPECT_TRUE(m_parserPnDisabled.parse(dummyReceivedMessage, 8U, parseResult));
        EXPECT_FALSE(parseResult.m_cbvInfo.m_pniBit);
        EXPECT_TRUE(parseResult.m_requestedPncIdentifiers.empty());
    }
}

TEST_F(NmMessageParserTest, parse_shallParseNmNodeIdCorrectly)
{
    // nmNidPosition : 0
    {
        int32_t nidPos = 0;
        int32_t cbvPos = 1;
        CNmMessageConfig messageCfg({0, 0U, nidPos, cbvPos, 0xff, false, true, 6U, 2U, {}});
        CNmMessageParser parser(messageCfg);

        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = { 1, 0x40, 0x01, 0x10, 0x00, 0x00, 0x00, 0x80 };
        CNmMessageData parseResult;
        EXPECT_TRUE(parser.parse(dummyReceivedMessage, 8U, parseResult));
        EXPECT_TRUE(parseResult.m_hasNodeId);
        EXPECT_EQ(parseResult.m_nodeId, 1);
    }

    // nmNidPosition : 1
    {
        int32_t nidPos = 1;
        int32_t cbvPos = 0;
        CNmMessageConfig messageCfg({0, 0U, nidPos, cbvPos, 0xff, false, true, 6U, 2U, {}});
        CNmMessageParser parser(messageCfg);

        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = { 0x40, 2, 0x01, 0x10, 0x00, 0x00, 0x00, 0x80 };
        CNmMessageData parseResult;
        EXPECT_TRUE(parser.parse(dummyReceivedMessage, 8U, parseResult));
        EXPECT_TRUE(parseResult.m_hasNodeId);
        EXPECT_EQ(parseResult.m_nodeId, 2);
    }

    // nmNidPosition : UDPNM_PDU_OFF (NodeIid OFF)
    {
        int32_t nidPos = UDPNM_PDU_OFF;
        int32_t cbvPos = 0;
        CNmMessageConfig messageCfg({0, 0U, nidPos, cbvPos, 0xff, false, true, 6U, 1U, {}});
        CNmMessageParser parser(messageCfg);

        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = { 0x40, 0x01, 0x10, 0x00, 0x00, 0x00, 0x80 };
        CNmMessageData parseResult;
        EXPECT_TRUE(parser.parse(dummyReceivedMessage, 7U, parseResult));
        EXPECT_FALSE(parseResult.m_hasNodeId);
        EXPECT_EQ(parseResult.m_nodeId, 0);
    }

    // invalid NM message (NM message length is too short)
    {
        int32_t nidPos = 1;
        int32_t cbvPos = 0;
        CNmMessageConfig messageCfg({0, 0U, nidPos, cbvPos, 0xff, false, true, 6U, 2U, {}});
        CNmMessageParser parser(messageCfg);

        ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> dummyReceivedMessage = { 0x40 };
        CNmMessageData parseResult;
        EXPECT_FALSE(parser.parse(dummyReceivedMessage, 1U, parseResult));
        EXPECT_FALSE(parseResult.m_hasNodeId);
        EXPECT_EQ(parseResult.m_nodeId, 0);
    }
}

TEST_P(NmMessageFilterTest, isFilterTarget_shalDoFilterCollectry)
{
//    ::testing::FLAGS_gmock_verbose = "info";
    // m_nmPncParticipation: true (PNI in CBV: true), m_allNmMessagesKeepAwake: false, own pncIdentiier: 16, 28, 63
    CNmChannelConfig cfg = GetParam();
    CNmMessageConfig nmMessageConfig(cfg);
    CNmMessageFilter filter(nmMessageConfig);

    ara::core::Vector<CNmMessageData> receivedMessageList =
    {
        // requested pncIdentifier : 16
        { { true }, { 16 }, true, 1 },
        // requested pncIdentifier : 63
        { { true }, { 63 }, true, 1 },
        // requested pncIdentifier : 16, 63
        { { true }, { 16, 63 }, true, 1 },
        // requested pncIdentifier : 16, 63 and other
        { { true }, { 16, 28, 63 }, true, 1 },
        // PNI : false, own pncIdentifer is not contained.
        { { false }, {}, true, 1 },
        // PNI : false, own pncIdentifer is contained.(Unusual case: pncIdentifier is contained, despite PNI is false.)
        { { false }, { 16 }, true, 1 },
        // PNI : true, own pncIdentifer is not containd
        { { false }, { 50 }, true, 1 },
    };

    for(auto message : receivedMessageList)
    {
        if (!cfg.m_nmPncParticipation)
        {
            EXPECT_FALSE(filter.isFilterTarget(message));
        }
        else
        {
            if (cfg.m_allNmMessagesKeepAwake)
            {
                EXPECT_FALSE(filter.isFilterTarget(message));
            }
            else
            {
                if(message.m_cbvInfo.m_pniBit && hasCommonElement(message.m_requestedPncIdentifiers, cfg.m_pncIdentifiers))
                {
                    EXPECT_FALSE(filter.isFilterTarget(message));
                }
                else
                {
                    EXPECT_TRUE(filter.isFilterTarget(message));
                }
            }
        }
    }
}


/*
struct CNmChannelConfig
{
    int32_t m_nmUserDataLength;
    uint32_t m_nmUserDataOffset;
    int32_t m_nmNidPosition;
    int32_t m_nmCbvPosition;
    int32_t m_nmNodeId;
    bool m_allNmMessagesKeepAwake;
    bool m_nmPncParticipation;
    uint32_t m_pncVectorLength;
    uint32_t m_pncVectorOffset;
    ara::core::Vector<uint32_t> m_pncIdentifiers;
}
*/
INSTANTIATE_TEST_CASE_P(Inputs,
                         NmMessageValidSettingTest,
                         ::testing::Values(CNmChannelConfig{0, 0U, 0, 1, 0xff, true, true, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, 1, 0, 0xff, true, true, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, UDPNM_PDU_OFF, 0, 0xff, true, true, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, 0, UDPNM_PDU_OFF, 0xff, true, true, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, UDPNM_PDU_OFF, UDPNM_PDU_OFF, 0xff, true, true, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, 1, UDPNM_PDU_OFF, 0xff, true, true, 6U, 2U, {}},
                                           CNmChannelConfig{16, 18U, UDPNM_PDU_OFF, 1, 0xff, true, true, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, 0, 1, 0xff, true, false, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, 1, 0, 0xff, true, false, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, UDPNM_PDU_OFF, 0, 0xff, true, false, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, 0, UDPNM_PDU_OFF, 0xff, true, false, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, UDPNM_PDU_OFF, UDPNM_PDU_OFF, 0xff, true, false, 6U, 2U, {}},
                                           CNmChannelConfig{0, 0U, 1, UDPNM_PDU_OFF, 0xff, true, false, 6U, 2U, {}},
                                           CNmChannelConfig{16, 18U, UDPNM_PDU_OFF, 1, 0xff, true, false, 6U, 2U, {}}));

INSTANTIATE_TEST_CASE_P(Inputs,
                         NmMessageFilterTest,
                         ::testing::Values(
                            // m_nmPncParticipation(= PNI in CBV): true, m_allNmMessagesKeepAwake: false, own pncIdentiier: 16, 28, 63
                             CNmChannelConfig{0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, false, true, 6U, 2U, { 16, 28, 63 }},
                            // m_nmPncParticipation(= PNI in CBV): true, m_allNmMessagesKeepAwake: true, own pncIdentiier: 16, 28, 63
                             CNmChannelConfig{0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, true, true, 6U, 2U, { 16, 28, 63 }},
                            // m_nmPncParticipation(= PNI in CBV): false, m_allNmMessagesKeepAwake: false, own pncIdentiier: 16, 28, 63
                             CNmChannelConfig{0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, false, false, 6U, 2U, { 16, 28, 63 }},
                            // m_nmPncParticipation(= PNI in CBV): false, m_allNmMessagesKeepAwake: true, own pncIdentiier: 16, 28, 63
                             CNmChannelConfig{0, 0U, CFG_DEFAULT_NID_POSITION, CFG_DEFAULT_CBV_POSITION, 0xff, true, false, 6U, 2U, { 16, 28, 63 }})
                        );
int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
