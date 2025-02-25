#ifndef UTILS_THREAD_HPP_INCLUDED
#define UTILS_THREAD_HPP_INCLUDED

#include <pthread.h>

namespace prd
{
namespace utils
{

class IThread
{
public:
    virtual void routine() = 0;
    virtual ~IThread() noexcept = default;
};

class Thread
{
public:
    Thread();
    virtual ~Thread();

    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;

    bool create(IThread& start_routine, const char* name);
    bool join();
    bool cancel() const;

private:
    pthread_t thread_;
    bool is_running_;
};
}
}

#endif // UTILS_THREAD_HPP_INCLUDED
