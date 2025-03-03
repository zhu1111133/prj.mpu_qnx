#ifndef NM_UTIL_TASK_H
#define NM_UTIL_TASK_H

#include <thread>
#include <chrono>

namespace nm{

class UtilTask
{
private:
    enum TaskStatus{
        paused = 0,
        running,
        stopped,
    };
public:
    UtilTask(std::function<void()> func, uint32_t intervalMiliseconds = 100)
    {
        _intervalMiliseconds = intervalMiliseconds;
        _func = std::move(func);
    }
    virtual ~UtilTask(){
        stop();
    }
    void start()
    {
        if(!_thread)
        {
            _status = running;
            _thread = std::make_shared<std::thread>([this]()
            {
                while(_status != stopped)
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(_intervalMiliseconds));
                    if(_status == running)
                    {
                        _func();
                    }
                }
            });
        }
        else
        {
            resume();
        }
    }
    void pause()
    {
        if(_status == running)
        {
            _status = paused;
        }
    }
    void resume()
    {
        if(_status == paused)
        {
            _status = running;
        }
    }
    void stop()
    {
        _status = stopped;
        if(_thread)
        {
            if(_thread->joinable())
            {
                _thread->join();
            }
        }
    }
private:
    TaskStatus _status{stopped};
    std::function<void()> _func{nullptr};
    std::shared_ptr<std::thread> _thread{};
    uint32_t _intervalMiliseconds{100};
};
} // namespace nm
#endif // NM_UTIL_TASK_H