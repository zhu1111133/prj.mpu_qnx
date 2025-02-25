#include <cstring>
#include <sched.h>

#include "prd/PrdNodeHandlerHelper.hpp"

#include "log/Log.hpp"

#include "prd_xml_string.hpp"

namespace prd
{
namespace xml
{

bool PrdNodeHandlerHelper::handle_string(const char *content, std::string &out)
{
    if (!content) {
        PRD_Log(Severity::WARN, "string content empty, ignored");
        return false;
    }

    out = content;
    return true;
}

bool PrdNodeHandlerHelper::handle_int64_t(const char *content, int64_t &out)
{
    if (!content) {
        PRD_Log(Severity::WARN, "number content empty, ignored");
        return false;
    } 

    int64_t value = 0;
    sscanf(content, "%ld", &value);

    out = value;

    return true;
}

bool PrdNodeHandlerHelper::handle_uint32_t(const char *content, uint32_t &out)
{
    if (!content) {
        PRD_Log(Severity::WARN, "number content empty, ignored");
        return false;
    } 

    uint32_t value = 0;

    sscanf(content, "%u", &value);

    out = value;

    return true;
}

bool PrdNodeHandlerHelper::handle_int32_t(const char *content, int32_t &out)
{
    if (!content) {
        PRD_Log(Severity::WARN, "number content empty, ignored");
        return false;
    }

    int32_t value = 0;

    sscanf(content, "%d", &value);

    out = value;
    
    return true;
}

bool PrdNodeHandlerHelper::handle_bool(const char *content, bool &out)
{
    if (!content) {
        PRD_Log(Severity::WARN, "bool content empty, ignored");
        return false;
    }

    if (strcmp(content, prd::TRUE_STR) == 0) {
        out = true;
    } else {
        out = false;
    }
    return true;
}

bool PrdNodeHandlerHelper::handle_reset_level(const char *content, ResetLevel &reset_level)
{
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::RESET_LEVEL);
        return false;
    }

    if (strcmp(content, prd::RESET_LEVEL_SOC) == 0) {
        reset_level = ResetLevel::SOC;
    } else if (strcmp(content, prd::RESET_LEVEL_SERVICE_ONLY) == 0) {
        reset_level = ResetLevel::SERVICE_ONLY;
    } else if (strcmp(content, prd::RESET_LEVEL_NO_RST) == 0) {
        reset_level = ResetLevel::NO_RST;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::RESET_LEVEL, content);
        return false;
    }

    return true;
}

bool PrdNodeHandlerHelper::handle_sched_policy(const char *content, int32_t &sched_policy)
{
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::POLICY_SCHED);
        return false;
    }

    if (strcmp(content, prd::POLICY_SCHED_FIFO) == 0) {
        sched_policy = SCHED_FIFO;
    } else if (strcmp(content, prd::POLICY_SCHED_RR) == 0) {
        sched_policy = SCHED_RR;
    } else if (strcmp(content, prd::POLICY_SCHED_OTHER) == 0) {
        sched_policy = SCHED_OTHER;        
    } else {
        sched_policy = -1;
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::POLICY_SCHED, content);
        return false;
    }

    return true;
}

bool PrdNodeHandlerHelper::handle_launchedby(const char *content, LaunchedBy &launched_by)
{
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::LAUNCHEDBY);
        return false;
    }

    if (strcmp(content, prd::LAUNCHEDBY_EM) == 0) {
        launched_by = LaunchedBy::EM;
    } else if (strcmp(content, prd::LAUNCHEDBY_Others) == 0) {
        launched_by = LaunchedBy::Others;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::LAUNCHEDBY, content);
        return false;
    }

    return true;
}

bool PrdNodeHandlerHelper::handle_shutdown_type(const char *content, ShutdownType &shutdown_type)
{
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::SHUTDOWN_TYPE);
        return false;
    }

    if (strcmp(content, prd::SHUTDOWN_TYPE_SELF) == 0) {
        shutdown_type = ShutdownType::SELF;
    } else if (strcmp(content, prd::SHUTDOWN_TYPE_KILL) == 0) {
        shutdown_type = ShutdownType::KILL;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::SHUTDOWN_TYPE_SELF, content);
        return false;
    }

    return true;
}

bool PrdNodeHandlerHelper::handle_monitor_timeout(const char *content, MonitorTimeout &monitor_timeout)
{
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::MONITOR_TIMEOUT);
        return false;
    }

    if (strcmp(content, prd::MONITOR_TIMEOUT_MONITOR_PROCESS_DONE) == 0) {
        monitor_timeout = MonitorTimeout::MONITOR_PROCESS_DONE;
    } else if (strcmp(content, prd::MONITOR_TIMEOUT_COLLECT_ONCE) == 0) {
        monitor_timeout = MonitorTimeout::COLLECT_ONCE;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::MONITOR_TIMEOUT, content);
        return false;
    }

    return true;
}

bool PrdNodeHandlerHelper::handle_monitor_timeout_action(const char *content, MonitorTimeoutAction &action)
{
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::MONITOR_TIMEOUT_ACTION);
        return false;
    }

    if (strcmp(content, prd::MONITOR_TIMEOUT_ACTION_NO_ACTION) == 0) {
        action = MonitorTimeoutAction::NO_ACTION;
    } else if (strcmp(content, prd::MONITOR_TIMEOUT_ACTION_FOLLOW_RESET_LEVEL) == 0) {
        action = MonitorTimeoutAction::FOLLOW_RESET_LEVEL;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::MONITOR_TIMEOUT_ACTION, content);
        return false;
    }

    return true;
}

bool PrdNodeHandlerHelper::handle_dependencies(
    const char *type_attr,
    const char *state_attr,
    const char *content,
    Dependencies &dependencies)
{
    if (!type_attr) {
        PRD_Log(Severity::WARN, "<depend> has no type attr, ignored");
        return false;
    }

    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::DEP_ATTR_TYPE);
        return false;
    }

    Dependency::Type dep_type = Dependency::Type::RUNNING;

    if (strcmp(type_attr, prd::DEP_TYPE_RUNNING) == 0) {
        dep_type = Dependency::Type::RUNNING;
    } else if (strcmp(type_attr, prd::DEP_TYPE_TERMINATED) == 0) {
        dep_type = Dependency::Type::TERMINATED;
    } else {
        PRD_Log(Severity::WARN, "<depend> type attr is not defined as [%s], ignored", type_attr);
        return false;
    }

    Dependency::State dep_state = Dependency::State::STATELESS; 
    if (state_attr) {
        if (strcmp(state_attr, prd::DEP_STATE_SESSION) == 0) {
            dep_state = Dependency::State::SESSION;
        } else if (strcmp(state_attr, prd::DEP_STATE_STATELESS) == 0) {
            dep_state = Dependency::State::STATELESS;
        } else {
            PRD_Log(Severity::WARN, "<depend> state attr is not defined as [%s], ignored", state_attr);
            return false;
        }
    }
    std::string component{content};

    Dependency dep{component, dep_type, dep_state};
    dependencies.push_back(dep);

    return true;
}

bool PrdNodeHandlerHelper::handle_environment(
    const char *envvar_attr,
    const char *content,
    Environment &environment)
{
    // it's OK to have no type attr as the default value is clear="all"
    if (!envvar_attr) {
        // PRD_Log(Severity::DEBUG, "<envvar> has no type attr");
        environment.clear = Environment::Clear::ALL;
    } else {
        if (strcmp(envvar_attr, prd::ENVVAR_ATTR_CLEAR_ALL) == 0) {
            environment.clear = Environment::Clear::ALL;
        } else if (strcmp(envvar_attr, prd::ENVVAR_ATTR_CLEAR_NONE) == 0) {
            environment.clear = Environment::Clear::NONE;
        } else {
            PRD_Log(Severity::WARN, "<envvar> type attr is not defined as [%s], ignored", envvar_attr);
            return false;
        }
    }

    // it's OK if no explicit env variables exist as we could use clear="none" to inherit the ones from exmd
    if (!content) {
        return true;
    }
    environment.envvar = content;

    return true;
}

} // namespace xml
} // namespace prd
