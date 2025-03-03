
#include "bosch/vrte/saf/ted/rb_ted_command.hpp"

#include <cassert>
#include <chrono>
#include <iostream>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

CommandQueue::~CommandQueue()
{
    join();
}

void CommandQueue::push(std::unique_ptr<ICommand> cmd)
{
    assert(!isExecuting());
    m_queue.push(std::move(cmd));
}

void CommandQueue::startExecution()
{
    assert(!isExecuting());
    join();

    m_thread = std::make_unique<std::thread>(
        [this]()
        {
            m_isExecuting = true;
            std::cout << "Executing " << m_queue.size() << " commands in queue" << std::endl;
            while (m_queue.size() > 0)
            {
                auto cmd = std::move(m_queue.front());
                m_queue.pop();
                std::cout << "Executing " << cmd->getName() << " command" << std::endl;
                cmd->execute();
            }
            m_isExecuting = false;
        });
}

bool CommandQueue::isExecuting() const
{
    return m_isExecuting;
}

void CommandQueue::join()
{
    if (m_thread && m_thread->joinable())
    {
        m_thread->join();
    }
}

DelayCmd::DelayCmd(std::uint16_t delayInMs) : m_delayMs(delayInMs)
{
}

void DelayCmd::execute()
{
    static constexpr int msPerSec= 1000;
    static constexpr int nsPerMs = 1000000;
    static constexpr int nsPerSec = 1000000000;

    struct timespec res;
    res.tv_sec = m_delayMs/msPerSec;
    res.tv_nsec = (m_delayMs*nsPerMs) % nsPerSec;
    clock_nanosleep(CLOCK_MONOTONIC, 0, &res, NULL);
}

const char* DelayCmd::getName() const
{
    return "Delay";
}

}  // namespace ted
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
