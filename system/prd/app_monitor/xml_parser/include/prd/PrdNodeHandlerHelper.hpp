#ifndef _INCLUDE_PRD_PRD_NODE_HANDLER_HELPER_HPP_
#define _INCLUDE_PRD_PRD_NODE_HANDLER_HELPER_HPP_

#include <stdint.h>
#include <string>

#include "prd_node.hpp"

namespace prd
{
namespace xml
{

class PrdNodeHandlerHelper
{
public:
    PrdNodeHandlerHelper() = default;
    ~PrdNodeHandlerHelper() = default;
    static bool handle_string(const char *content, std::string &out);

    static bool handle_reset_level(const char *content, ResetLevel &reset_level);
    static bool handle_launchedby(const char *content, LaunchedBy &launched_by);
    static bool handle_shutdown_type(const char *content, ShutdownType &shutdown_type);

    static bool handle_monitor_timeout(const char *content, MonitorTimeout &monitor_timeout);
    static bool handle_monitor_timeout_action(const char *content, MonitorTimeoutAction &action);

    static bool handle_dependencies(
        const char *type_attr,
        const char *state_attr,
        const char *content,
        Dependencies &dependencies);
    static bool handle_environment(
        const char *envvar_attr,
        const char *content,
        Environment &environment);
    
    static bool handle_sched_policy(const char *content, int32_t &sched_policy);

    static bool handle_bool(const char *content, bool &out);
    static bool handle_uint32_t(const char *content, uint32_t &out);
    static bool handle_int32_t(const char *content, int32_t &out);
    static bool handle_int64_t(const char *content, int64_t &out);
};

} // namespace xml
} // namespace prd

#endif /* _INCLUDE_PRD_PRD_NODE_HANDLER_HELPER_HPP_ */
