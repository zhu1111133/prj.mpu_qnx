#include "threadhelper.hpp"
#include <cassert>
#include <sstream>
#include <thread>

namespace generic
{
namespace utl
{
void ThreadHelper::setThreadName(const String& name)
{
    // on linux platform, thread name max length is 16
    assert(name.length() < 16);
    const auto ignored = pthread_setname_np(pthread_self(), name.c_str());
    static_cast<void>(ignored);
}

String ThreadHelper::getThreadName()
{
    Char buff[32] = {'\0'};
    const auto tid = pthread_self();
    const auto ignored = pthread_getname_np(tid, &buff[0], 31);
    static_cast<void>(ignored);
    String ret{&buff[0]};
    if (!ret.empty()) {
        return ret;
    }
    return std::to_string(static_cast<uint64_t>(tid));
}
pthread_t ThreadHelper::getCurrentThreadId()
{
    return pthread_self();
}

}  // namespace utl
}  // namespace generic
