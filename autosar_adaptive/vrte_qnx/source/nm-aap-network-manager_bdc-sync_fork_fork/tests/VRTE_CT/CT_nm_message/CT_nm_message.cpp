#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <NmMessage.h>
#include <mutex>
#include <memory>
#include "MockFlags.h"
#include <chrono>
#include <thread>

using ::testing::_;
using ::testing::Return;

using namespace nm;

/// @defgroup CT_nm_message_Tests nm_message tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_nm_message
///     :id: TS_CT_nm_message
///     :status: accepted
///     :tests: SC_NM_MESSAGE
///     :tags: test_interface
///
///         **Test Design**
///             Tests that nm_message component is working correctly.
///
///         .. doxygengroup:: CT_nm_message_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace nm
{
std::mutex s_sentCallbackMutex{};
std::mutex s_receivedCallbackMutex{};
std::mutex s_sendBufferMutex{};
static bool bCalled_CNmMessageReceivedHandler_onNotified{false};    // CNmMessageReceivedHandler class onNotified called or not
static bool bCalled_CNmMessageSentHandler_onNotified{false};        // CNmMessageSentHandler class onNotified called or not
}

class CT_nm_message : public testing::Test
{
public:
    CT_nm_message()
    {
    }

    virtual void SetUp()
    {
        // clear Mocks
        clearMocks();
        clearConfig(config);
        bCalled_CNmMessageReceivedHandler_onNotified = false;
        bCalled_CNmMessageSentHandler_onNotified = false;
    }
    virtual void TearDown()
    {
    }

    class CNmMessageSentHandlerTest : public CNmMessage::CNmMessageSentHandler
    {
        void onNotified(const CNmMessageData& f_messageData) override{
            bCalled_CNmMessageSentHandler_onNotified = true;
            // Check if sent NMMessage data is correct
            EXPECT_TRUE(f_messageData.m_cbvInfo.m_pniBit);
            EXPECT_TRUE(f_messageData.m_hasNodeId);
            EXPECT_EQ(f_messageData.m_nodeId, 0xAA);
            EXPECT_EQ(f_messageData.m_requestedPncIdentifiers.size(), 2);
            EXPECT_EQ(f_messageData.m_requestedPncIdentifiers.at(0), 16);
            EXPECT_EQ(f_messageData.m_requestedPncIdentifiers.at(1), 63);
        }
    };
    class CNmMessageReceivedHandlerTest : public CNmMessage::CNmMessageReceivedHandler
    {
        void onNotified(const CNmMessageData& f_messageData) override{
            bCalled_CNmMessageReceivedHandler_onNotified = true;
            // Check if received NMMessage data is correct
            EXPECT_TRUE(f_messageData.m_cbvInfo.m_pniBit);
            EXPECT_TRUE(f_messageData.m_hasNodeId);
            EXPECT_EQ(f_messageData.m_nodeId, 0xAA);
            EXPECT_EQ(f_messageData.m_requestedPncIdentifiers.size(), 2);
            EXPECT_EQ(f_messageData.m_requestedPncIdentifiers.at(0), 16);
            EXPECT_EQ(f_messageData.m_requestedPncIdentifiers.at(1), 63);
        }
    };

    // target
    std::unique_ptr<CNmMessage> nm_messageCT{nullptr};
    CNmChannelConfig config;
    std::shared_ptr<CNmMessageSentHandlerTest> sentHandler;
    std::shared_ptr<CNmMessageReceivedHandlerTest> receiveHandler;
};

/// @addtogroup CT_nm_message_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The nm_message component initialized and terminated.**
///
/// **Test Steps**
///     1. Call methods to create and initialize the nm_message component
///     2. Call methods to terminate and delete the nm_message component
///
/// **Expected Result:**
///     | Step1: Returned without error(has no return value and does not affect other components)
///     | Step2: Returned without error(has no return value and does not affect other components)
///
/// @endverbatim
TEST_F(CT_nm_message, InitTerminate)
{
    /////////////////////////////////////////////////
    // Step1: Call methods to create and initialize the nm_message component
    /////////////////////////////////////////////////
    nm_messageCT = std::make_unique<CNmMessage>(config);
    EXPECT_TRUE(nm_messageCT);
    sentHandler = std::make_shared<CNmMessageSentHandlerTest>();
    receiveHandler = std::make_shared<CNmMessageReceivedHandlerTest>();
    EXPECT_NO_THROW(nm_messageCT->addNmMessageSentHandler(sentHandler));
    EXPECT_NO_THROW(nm_messageCT->addNmMessageReceivedHandler(receiveHandler));
    EXPECT_NO_THROW(nm_messageCT->registerNmMessageSendRequestHandler([]() -> void {

    }));

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    /////////////////////////////////////////////////
    // Step2: Call methods to terminate and delete the nm_message component
    /////////////////////////////////////////////////
    EXPECT_NO_THROW(nm_messageCT->removeNmMessageSentHandler(sentHandler));
    EXPECT_NO_THROW(nm_messageCT->removeNmMessageReceivedHandler(receiveHandler));
    EXPECT_NO_THROW(nm_messageCT->unregisterNmMessageSendRequestHandler());
    EXPECT_NO_THROW(nm_messageCT.reset());
    EXPECT_FALSE(nm_messageCT);
}

/// @addtogroup CT_nm_message_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The nm_message component receives NM Message.**
///
/// **Test Steps**
///     1. Call CNmMessage::addNmMessageReceivedHandler(CNmMessageReceivedHandler)
///     2. Call CNmMessage::onMessageReceived(correct NM Message)
///
/// **Expected Result:**
///     | Step2: Called callback function registered by CNmMessage::addNmMessageReceivedHandler()
///     |  Argument data(CNmMessageData) is correct
///
/// @endverbatim
TEST_F(CT_nm_message, ReceiveNmMsg)
{
    // Set Configuration
    config.m_nmNodeId = 0xAA;
    config.m_nmPncParticipation = true;
    config.m_pncVectorLength = 6;
    config.m_pncVectorOffset = 2;
    config.m_pncIdentifiers.push_back(16);
    config.m_pncIdentifiers.push_back(63);

    // Initialize
    nm_messageCT = std::make_unique<CNmMessage>(config);
    EXPECT_TRUE(nm_messageCT);
    sentHandler = std::make_shared<CNmMessageSentHandlerTest>();
    EXPECT_NO_THROW(nm_messageCT->addNmMessageSentHandler(sentHandler));
    EXPECT_NO_THROW(nm_messageCT->registerNmMessageSendRequestHandler([]() -> void {
    }));

    /////////////////////////////////////////////////
    // Step1: Call CNmMessage::addNmMessageReceivedHandler(CNmMessageReceivedHandler)
    /////////////////////////////////////////////////
    receiveHandler = std::make_shared<CNmMessageReceivedHandlerTest>();
    EXPECT_NO_THROW(nm_messageCT->addNmMessageReceivedHandler(receiveHandler));

    /////////////////////////////////////////////////
    // Step2: Call CNmMessage::onMessageReceived(correct NM Message)
    /////////////////////////////////////////////////
    // NM Msg : NodeId = 0xAA, PNI = true, pncIdentifier = 16(min) and 63(max)
    ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> correctNMMsg = {0xAA, 0x40, 0x01, 0x00, 0x00, 0x00, 0x00, 0x80};
    nm_messageCT->onMessageReceived(correctNMMsg, 8U);

    // Check if called callback function registered by CNmMessage::addNmMessageReceivedHandler()
    EXPECT_TRUE(bCalled_CNmMessageReceivedHandler_onNotified);

    // finalize
    EXPECT_NO_THROW(nm_messageCT->removeNmMessageSentHandler(sentHandler));
    EXPECT_NO_THROW(nm_messageCT->removeNmMessageReceivedHandler(receiveHandler));
    EXPECT_NO_THROW(nm_messageCT->unregisterNmMessageSendRequestHandler());
    EXPECT_NO_THROW(nm_messageCT.reset());
    EXPECT_FALSE(nm_messageCT);
}

/// @addtogroup CT_nm_message_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The nm_message component sends NM Message.**
///
/// **Test Steps**
///     1. Call CNmMessage::addNmMessageSentHandler(CNmMessageSentHandler)
///     2. Call CNmMessage::registerNmMessageSendRequestHandler(const std::function<void(void)>&)
///     3. Call CNmMessage::setPnBit(pncIdentifier = 16, 63)
///     4. Call CNmMessage::requestSendNmMessage()
///     5. Call CNmMessage::getBuffer() in callback function registered by CNmMessage::registerNmMessageSendRequestHandler()
///     6. Call CNmMessage::getLength() in callback function registered by CNmMessage::registerNmMessageSendRequestHandler()
///     7. Call CNmMessage::onMessageSent() in callback function registered by CNmMessage::registerNmMessageSendRequestHandler()
///
/// **Expected Result:**
///     | Step4: Called callback function registered by CNmMessage::registerNmMessageSendRequestHandler()
///     | Step5: Returned correct NM Message buffer
///     | Step6: Returned correct NM Message length
///     | Step7: Called callback function registered by CNmMessage::addNmMessageSentHandler()
///     |  Argument data(CNmMessageData) is correct
///
/// @endverbatim
TEST_F(CT_nm_message, SendNmMsg)
{
    bool bCalled_registered_registerNmMessageSendRequestHandler{false}; // The function registered by registerNmMessageSendRequestHandler called or not

    // Set Configuration
    config.m_nmNodeId = 0xAA;
    config.m_nmPncParticipation = true;
    config.m_pncVectorLength = 6;
    config.m_pncVectorOffset = 2;
    config.m_pncIdentifiers.push_back(16);  // pncIdentifier = 16(min)
    config.m_pncIdentifiers.push_back(63);  // pncIdentifier = 63(max)
    config.m_hasNmNodeId = true;

    // Initialize
    nm_messageCT = std::make_unique<CNmMessage>(config);
    EXPECT_TRUE(nm_messageCT);
    receiveHandler = std::make_shared<CNmMessageReceivedHandlerTest>();
    EXPECT_NO_THROW(nm_messageCT->addNmMessageReceivedHandler(receiveHandler));

    /////////////////////////////////////////////////
    // Step1: Call CNmMessage::addNmMessageSentHandler(CNmMessageSentHandler)
    /////////////////////////////////////////////////
    sentHandler = std::make_shared<CNmMessageSentHandlerTest>();
    EXPECT_NO_THROW(nm_messageCT->addNmMessageSentHandler(sentHandler));

    /////////////////////////////////////////////////
    // Step2: Call CNmMessage::registerNmMessageSendRequestHandler(const std::function<void(void)>&)
    /////////////////////////////////////////////////
    EXPECT_NO_THROW(nm_messageCT->registerNmMessageSendRequestHandler([&]() -> void {
        bCalled_registered_registerNmMessageSendRequestHandler = true;
        /////////////////////////////////////////////////
        // Step5: Call CNmMessage::getBuffer()
        /////////////////////////////////////////////////
        uint8_t* buf = nm_messageCT->getBuffer();
        EXPECT_EQ(buf[0], 0xAA);    // NodeId = 0xAA
        EXPECT_EQ(buf[1], 0x40);    // PNI = true
        EXPECT_EQ(buf[2], 0x01);    // pncIdentifier = 16(min)
        EXPECT_EQ(buf[3], 0x00);
        EXPECT_EQ(buf[4], 0x00);
        EXPECT_EQ(buf[5], 0x00);
        EXPECT_EQ(buf[6], 0x00);
        EXPECT_EQ(buf[7], 0x80);    // pncIdentifier = 63(max)
        /////////////////////////////////////////////////
        // Step6: Call CNmMessage::getLength()
        /////////////////////////////////////////////////
        EXPECT_EQ(nm_messageCT->getLength(), config.m_pncVectorLength + config.m_pncVectorOffset);
        /////////////////////////////////////////////////
        // Step7: Call CNmMessage::onMessageSent()
        /////////////////////////////////////////////////
        nm_messageCT->onMessageSent();
    }));

    /////////////////////////////////////////////////
    // Step3: Call CNmMessage::setPnBit(pncIdentifier = 16, 63)
    /////////////////////////////////////////////////
    for(auto pncId: config.m_pncIdentifiers)
    {
        nm_messageCT->setPnBit(pncId, true);
    }

    /////////////////////////////////////////////////
    // Step4: Call CNmMessage::requestSendNmMessage()
    /////////////////////////////////////////////////
    nm_messageCT->requestSendNmMessage();

    // Check if called callback function registered by CNmMessage::registerNmMessageSendRequestHandler()
    EXPECT_TRUE(bCalled_registered_registerNmMessageSendRequestHandler);
    // Check if called callback function registered by CNmMessage::addNmMessageSentHandler()
    EXPECT_TRUE(bCalled_CNmMessageSentHandler_onNotified);

    // finalize
    EXPECT_NO_THROW(nm_messageCT->removeNmMessageSentHandler(sentHandler));
    EXPECT_NO_THROW(nm_messageCT->removeNmMessageReceivedHandler(receiveHandler));
    EXPECT_NO_THROW(nm_messageCT->unregisterNmMessageSendRequestHandler());
    EXPECT_NO_THROW(nm_messageCT.reset());
    EXPECT_FALSE(nm_messageCT);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    return ret;
}
