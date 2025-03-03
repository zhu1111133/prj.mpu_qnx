#include <stdexcept>
#include <cerrno>
#include "utils/Mutex.hpp"

namespace prd
{
namespace utils
{

Mutex::Mutex()
: mutex_()
{
    const auto ignored = init();
    static_cast<void>(ignored);
}

int32_t Mutex::init()
{
    pthread_mutexattr_t mutex_attribute;

    if (0 != pthread_mutexattr_init(&mutex_attribute)) {
        return -1;
    }

    auto ignored = pthread_mutexattr_settype(&mutex_attribute, PTHREAD_MUTEX_NORMAL);
    static_cast<void>(ignored);

    ignored = pthread_mutex_init(&mutex_, &mutex_attribute);
    static_cast<void>(ignored);

    ignored = pthread_mutexattr_destroy(&mutex_attribute);
    static_cast<void>(ignored);
    return 0;
}

Mutex::~Mutex()
{
    const auto ignored = pthread_mutex_destroy(&mutex_);
    static_cast<void>(ignored); 
}

bool Mutex::lock()
{
    if (0 == pthread_mutex_lock(&mutex_)) {
        return true;
    }

    return false;
}

prd::utils::Mutex::State prd::utils::Mutex::try_lock()
{
    const int32_t result = pthread_mutex_trylock(&mutex_);

    if (0 == result) {
        return State::OK;
    }
    
    if (EBUSY == result) {
        //locking failed, but due to mutex being already taken.
        return State::BUSY;
    } else {
        // locking failed
        return State::ERROR;
    }
}

bool Mutex::unlock()
{
    if (0 == pthread_mutex_unlock(&mutex_)) {
        return true;
    }

    return false;    
}

} /* namespace utils */
} /* namespace prd */

