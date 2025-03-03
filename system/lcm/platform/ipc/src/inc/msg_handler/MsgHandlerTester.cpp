#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "inc/msg_handler/MsgHandlerTester.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

TesterHandler::TesterHandler(MessageRouter &router)
  : Handler(HANDLER_ID_TESTER)
{
    LOG_DEBUG;

    _protocol = new RawDataProtocol(router);
}

TesterHandler::~TesterHandler()
{
    LOG_DEBUG;
    delete _protocol;
    _protocol = nullptr;    
}

void TesterHandler::run()
{
    LOG_DEBUG;
#if 0
    m_testerThread.reset(new std::thread(&TesterHandler::dispatchTestMsgThread, this));
#endif
}


static std::vector<int> parseLines(const std::string& content) {
    std::vector<int> result;
    std::istringstream iss(content);
    std::string line;

    while (std::getline(iss, line)) {
        if (line.find("msg") != std::string::npos) {
            std::size_t pos = 0;
            while (pos < line.length()) {
                while (pos < line.length() && !std::isdigit(line[pos])) {
                    pos++;
                }

                if (pos == line.length()) {
                    break;
                }

                std::string numStr;
                while (pos < line.length() && std::isdigit(line[pos])) {
                    numStr += line[pos];
                    pos++;
                }

                result.push_back(std::stoi(numStr));
            }
        }
    }

    return result;
}

void TesterHandler::handleTestMsg()
{
    LOG_DEBUG;
    std::vector<uint8_t> msg_payload = {0};

    uint8_t msg_id = static_cast<uint8_t>(m_lines[0]);
    if (m_lines.size() >= 1)
    {
        msg_payload.assign(m_lines.begin()+1, m_lines.end());

        if ((_protocol != 0) && (_protocol->Parse(msg_id, msg_payload) == true)) {
            LOG_DEBUG << "TEST data process successfully";
        } else {
            LOG_WARN << "TEST data processed failed";
        }
    }
    else
    {
        LOG_WARN << "TEST data payload less than 1 byte";
    }
}

void TesterHandler::dispatchTestMsgThread()
{
    while (!m_endflag) {

        file.open(filePath);
    
        if (file.is_open()) {
            std::stringstream buffer;
            buffer << file.rdbuf();
            std::string currentContent = buffer.str();

            if (currentContent.empty()) {
                LOG_DEBUG << "File is empty. Sleeping for 3 second...";
                std::this_thread::sleep_for(std::chrono::milliseconds(3000));
                file.close();
                continue;
            }

            if (currentContent != prevContent) {
                prevContent = currentContent;
                m_lines = parseLines(currentContent);
                for (size_t i = 0; i < m_lines.size(); i++) {
                  LOG_DEBUG << std::to_string(m_lines[i]);
                }

                handleTestMsg();

                m_lines.clear();
                std::ofstream outFile(filePath, std::ios::trunc);
                if (outFile.is_open()) {
                    outFile.close();
                }
            } else {
                LOG_DEBUG << "No changes detected. Sleeping for 2 second...";
                std::this_thread::sleep_for(std::chrono::milliseconds(2000));
                file.close();
            }
        }
        else {
            LOG_DEBUG << "File not found. Waiting for 5 second...";
            std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        }

    }
}

void TesterHandler::SendMessage(IOutMessage &msg)
{
    LOG_DEBUG;

    std::vector<uint8_t> buf{};

    if ((_protocol != 0) && (_protocol->Serialize(msg, buf) == true))
    {
        printTesterMsgSend(buf);
    }
    else
    {
        LOG_WARN << "send Tester message failed";
    }
}

bool TesterHandler::printTesterMsgSend(const std::vector<uint8_t> &msg_pack)
{
    LOG_DEBUG << "------------------------------";
    bool ret{true};

    uint8_t msg_id = msg_pack[0];
    std::vector<uint8_t> msg_data;

    msg_data.clear();
    if (msg_pack.size() > 1)
    {
        msg_data.assign(msg_pack.begin()+1, msg_pack.end());
    }

    LOG_DEBUG << "|msgID       : " << std::to_string(msg_id) << " ";
    LOG_DEBUG << "|payloadSize : " << std::to_string(msg_data.size());
    for (size_t i = 0; i < msg_data.size(); i++) {
        LOG_DEBUG << "|payloadIndex: " << std::to_string(i) << " payloadValue: " <<  std::to_string(msg_data[i]);
    }
    LOG_DEBUG << "------------------------------";
    return ret;
}


}  // namespace inc
}  // namespace stm


