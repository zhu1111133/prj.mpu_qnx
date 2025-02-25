#ifndef UTILS_IAPPINSTSTATUS_HPP_INCLUDED
#define UTILS_IAPPINSTSTATUS_HPP_INCLUDED

#include <stdint.h>

namespace prd
{
enum class AppInstStatus : int8_t
{
    CANCELLED = -2, // dependency can't be satisfied, launch operation cancelled, no chance to startup any more
    ERROR = -1,     // spawn failure or crash-before-report happened in launch operation / report timeout
    RUNNING = 0,    // indicate that an app is able to provide any service and to resolve any dependency
    TERMINATED = 1  // indicate that an app which is IDLE / STARTING is terminated directly or in error state need to restart
};
}

#endif
