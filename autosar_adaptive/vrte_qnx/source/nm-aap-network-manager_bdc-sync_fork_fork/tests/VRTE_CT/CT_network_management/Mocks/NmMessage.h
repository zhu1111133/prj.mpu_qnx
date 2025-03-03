#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED
#include <NmChannelConfig.h>
#include <LogManager.h>
#include <gmock/gmock.h>
#include <ara/core/vector.h>
#include "UtilTask.h"

namespace nm
{
extern uint32_t Called_CNmMessage_addNmMessageReceivedHandler;       // Number of times called
extern uint32_t Called_CNmMessage_removeNmMessageReceivedHandler;    // Number of times called
extern uint32_t Called_CNmMessage_addNmMessageSentHandler;           // Number of times called
extern uint32_t Called_CNmMessage_removeNmMessageSentHandler;        // Number of times called
extern uint32_t Call_CNmMessage_onMessageReceived;                   // Number of call request
struct CNmMessageData
{
    struct CBVInfo
    {
        bool m_pniBit;
    } m_cbvInfo;
    ara::core::Vector<uint32_t> m_requestedPncIdentifiers;
};

class CNmMessage
{
public:
    class CNmMessageReceivedHandler
    {
    public:
        virtual ~CNmMessageReceivedHandler() = default;
        // Notify that a NM message has been received
        virtual void onNotified(const CNmMessageData&) = 0;
    };

    class CNmMessageSentHandler
    {
    public:
        virtual ~CNmMessageSentHandler() = default;
        // Notify that a NM message has been sent
        virtual void onNotified(const CNmMessageData&) = 0;
    };

    explicit CNmMessage(const CNmChannelConfig&)
    {
    }
    ~CNmMessage(){
        if(ReceiveMsgTask)
        {
            ReceiveMsgTask->stop();
        }
    }
    void addNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler> f_handler){
        ++Called_CNmMessage_addNmMessageReceivedHandler;
        _receiveHandler = f_handler;
        createReceiveMsgTask();
    }
    void removeNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler>){
        ++Called_CNmMessage_removeNmMessageReceivedHandler;
    }
    void addNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler>){
        ++Called_CNmMessage_addNmMessageSentHandler;
    }
    void removeNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler>){
        ++Called_CNmMessage_removeNmMessageSentHandler;
    }
private:
    std::weak_ptr<CNmMessageReceivedHandler> _receiveHandler{};
    std::shared_ptr<nm::UtilTask> ReceiveMsgTask{};
    void createReceiveMsgTask(){
        if(!ReceiveMsgTask)
        {
            ReceiveMsgTask = std::make_shared<nm::UtilTask>([this](){
                if(!_receiveHandler.expired())
                {
                    if(Call_CNmMessage_onMessageReceived > 0)
                    {
                        --Call_CNmMessage_onMessageReceived;
                        const CNmMessageData rcvData{false, {0}};
                        _receiveHandler.lock()->onNotified(rcvData);
                    }
                }
            });
            ReceiveMsgTask->start();
        }
    }

};
} // namespace nm

#endif
