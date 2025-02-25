#ifndef UTILS_ITIMEOUTSERVER_HPP_INCLUDED
#define UTILS_ITIMEOUTSERVER_HPP_INCLUDED

#include "utils/ITimeout.hpp"

namespace prd
{
namespace utils
{

class ITimeoutServer
{
public:
    virtual ~ITimeoutServer() noexcept = default;
    virtual bool get_new(ITimeout** timeout) = 0;
    virtual bool start() = 0;
    virtual bool join() = 0;
    virtual bool cancel() = 0;

}; /* class ITimeoutServer */
} /* namespace utils */
} /* namespace prd */
#endif
