#ifndef UCMM_EXECUTABLE_TIMEHELPER_STUB_HPP
#define UCMM_EXECUTABLE_TIMEHELPER_STUB_HPP

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class TimeHelper
{
public:
    static TimeHelper& Instance()
    {
        static TimeHelper inst;
        return inst;
    }

    void stopTimeThread()
    {
        stopped = true;
    }

    bool stopped{false};
};
}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
