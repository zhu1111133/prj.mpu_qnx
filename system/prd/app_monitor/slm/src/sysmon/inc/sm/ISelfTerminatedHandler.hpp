#ifndef SYSMON_ISELFTERMINATEDHANDLER_HPP_INCLUDED
#define SYSMON_ISELFTERMINATEDHANDLER_HPP_INCLUDED

#include "utils/AppInstId.hpp"

namespace prd
{
/// @brief notify to prd that monitored sibling process crashed
class ISelfTerminatedHandler
{
public:
    virtual ~ISelfTerminatedHandler() noexcept = default;
    virtual void handle_self_termination(AppInstId app_id) = 0;
};

}  // namespace prd

#endif // SYSMON_ISELFTERMINATEDHANDLER_HPP_INCLUDED
