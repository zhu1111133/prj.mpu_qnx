#include "utils/Thread.hpp"

namespace prd
{
namespace utils
{
Thread::Thread()
    : thread_(0)
    , is_running_(false)
{
}

Thread::~Thread()
{
    if (is_running_) {
        auto ignored = pthread_cancel(thread_);
        static_cast<void>(ignored);

        void *thread_return{nullptr};
        ignored = pthread_join(thread_, &thread_return);
        static_cast<void>(ignored);
        static_cast<void>(thread_return);
    }
}

extern "C"
{
    static void* c_start_routine(void* arg)
    {
        // arg never nullptr
        IThread* const start_routine = static_cast<IThread*>(arg);
        start_routine->routine();

        return nullptr;
    }
}

bool Thread::create(IThread& start_routine, const char* name)
{
    if (is_running_) {
        return false;
    }

    if (nullptr == name) {
        return false;
    }

    pthread_attr_t attr;
    if (pthread_attr_init(&attr) != 0)
    {
        return false;
    }

    if (pthread_create(&thread_, &attr, &c_start_routine, &start_routine) != 0) { /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        const auto ignored = pthread_attr_destroy(&attr);
        static_cast<void>(ignored);
        return false;
    }


    auto ignored = pthread_setname_np(thread_, name);
    static_cast<void>(ignored);
    is_running_ = true;
    
    ignored = pthread_attr_destroy(&attr);
    static_cast<void>(ignored);
    return true;
}

bool Thread::join()
{
    if (!is_running_) {
        return false;
    }

    void *thread_return{nullptr};
    if (pthread_join(thread_, &thread_return) != 0) {
        return false;
    }

    static_cast<void>(thread_return);

    is_running_ = false;
    return true;
}

bool Thread::cancel() const
{
    if (!is_running_) {
        return false;
    }

    if (pthread_cancel(thread_) != 0) {
        return false;
    }

    return true;
}
}
}
