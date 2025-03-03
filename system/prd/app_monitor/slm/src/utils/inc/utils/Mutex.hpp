#ifndef MUTEX_HPP_INCLUDED
#define MUTEX_HPP_INCLUDED

#include <pthread.h>
#include <stdint.h>

namespace prd
{
namespace utils
{
class Mutex
{
public:
    enum class State : int8_t
    {
        OK,
        ERROR,
        BUSY
    };

    Mutex();
    ~Mutex();
    Mutex(const Mutex&) = delete;
    Mutex& operator=(const Mutex&) = delete;

    int32_t init();
    
    bool lock();
    State try_lock();
    bool unlock();

protected:
    pthread_mutex_t mutex_;
};

} /* namespace utils */
} /* namespace prd */

#endif
