#ifndef LOG_SERVER_LCM_H
#define LOG_SERVER_LCM_H

#include <future>
namespace wave3
{
namespace log
{

class LogServerLCM /*PRQA S 2614, 2617 EOF*/
{
public:
    LogServerLCM();

    ~LogServerLCM() = default;

    //ara::log::Logger m_logger;

    static LogServerLCM& getInstance();

    bool start();

    bool udpServer();

    bool stop();

private:
    bool mKeepRunning;
    std::thread m_thread;
    std::promise<int32_t> m_promise;
};

}  // namespace log
}  // namespace wave3
#endif
