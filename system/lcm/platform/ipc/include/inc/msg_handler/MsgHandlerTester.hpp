#ifndef MSG_HANDLER_TESTER_H_
#define MSG_HANDLER_TESTER_H_

#include <vector>
#include <memory>
#include <thread>


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <chrono>


#include "inc/msg_handler/MsgHandlerBase.hpp"
#include "inc/IMessage.hpp"
#include "inc/msg_router/MessageRouter.h"


namespace stm
{
namespace ipc
{

const uint8_t HANDLER_ID_TESTER{static_cast<uint8_t>(EMsgHandler::TESTER)};
//const uint8_t HANDLER_ID_TESTER{static_cast<uint8_t>(EMsgHandler::EINC)};

class TesterHandler : public Handler
{
public:
    void run();
    bool printTesterMsgSend(const std::vector<uint8_t> &msg_pack);
    void dispatchTestMsgThread();
    void handleTestMsg();
public:

    TesterHandler(MessageRouter &router);
    ~TesterHandler() override;
    TesterHandler(TesterHandler const &) = delete;
    TesterHandler &operator=(TesterHandler const &) & = delete;
    TesterHandler(TesterHandler &&) = delete;
    TesterHandler &operator=(TesterHandler &&) & = delete;
protected:
    // This operation sends the specified message.
    void SendMessage(IOutMessage &msg) override;
private:
    // The protocol object that will be sued for serializing/parsing messages.
    Protocol* _protocol{nullptr};
    std::unique_ptr<std::thread> m_testerThread = nullptr;
    bool m_endflag{false};

    std::string filePath = "/tmp/lcm_test.txt";
    std::ifstream file;
    std::string prevContent;
    std::vector<int> m_lines{};


};

}  // namespace inc
}  // namespace stm

#endif
