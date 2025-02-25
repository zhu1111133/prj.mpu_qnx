#ifndef FDS_IPROCESSFD_HPP_
#define FDS_IPROCESSFD_HPP_
#include "node_parser/node.hpp"

#include "utils/AppInstId.hpp"


namespace prd 
{
namespace fds 
{

class IProcessFd
{
public:
    virtual ~IProcessFd() noexcept = default;

    virtual bool lock_fds() = 0;
    virtual bool unlock_fds() = 0;
};

}
}

#endif
