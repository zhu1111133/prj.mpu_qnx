#ifndef THREADHELPER_HPP
#define THREADHELPER_HPP

#include <thread>
#include "typesdefine.hpp"

namespace generic
{
namespace utl
{
class ThreadHelper final
{
public:
    static void setThreadName(const String& name);
    static String getThreadName();
    static pthread_t getCurrentThreadId();
};

}  // namespace utl
}  // namespace generic

#endif  //THREADHELPER_HPP
