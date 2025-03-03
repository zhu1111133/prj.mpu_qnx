#ifndef _LIBS_PRINTER_BASE_PRINTER_PRD_PRINTER_H_
#define _LIBS_PRINTER_BASE_PRINTER_PRD_PRINTER_H_

#include <fcntl.h>

#include <unistd.h>

#include <iostream>
#include <sstream>

#include <string>
#include <map>

#include "prd_xml_string.hpp"
#include "prd_node.hpp"

#include "tools_common.h"

#include "printer.h"

template<typename NodeType>
class PrdPrinter : public PrintFormater<NodeType>
{
public:
    PrdPrinter() = default;

    virtual ~PrdPrinter() {}

protected:
    virtual void print_dep_header(std::string &output) const = 0;
    virtual void print_dep(const std::string& key, const prd::Dependency &dep, std::string& output) const = 0;
    virtual void print_dep_footer(std::string &output) const = 0;

    virtual void print_attempts(int32_t value, std::string& output) const = 0;

    virtual void print_customized(const NodeType &node, std::string &output) const override
    {
#if (MONITOR_ONLY_ENABLED == 0)
        this->print_bool(prd::ONESHOT, node.oneshot, output);
#endif

        // ignored when empty
        if (not node.dependencies.empty()) {
            print_dep_header(output);
            for (auto& depend : node.dependencies) {
                print_dep(prd::DEPEND, depend, output);
            }
            print_dep_footer(output);            
        }
        print_attempts(node.attempts, output);

        print_resetlevel(prd::RESET_LEVEL, node.reset_level, output);
        print_launchedby(prd::LAUNCHEDBY, node.launched_by, output);
        this->print_string(prd::MONITORED_KEYWORD, node.monitored_keyword, output);
        print_shutdown_type(prd::SHUTDOWN_TYPE, node.shutdown_type, output);

        print_monitor_timeout(prd::MONITOR_TIMEOUT, node.monitor_timeout, output);
        print_monitor_timeout_action(prd::MONITOR_TIMEOUT_ACTION, node.monitor_timeout_action, output);
        
        this->print_uint32_t(prd::RUNMASK, node.runmask, output);
        this->print_int32_t(prd::PRIORITY, node.priority, output);
        print_policy(prd::POLICY_SCHED, node.sched_policy, output);
        this->print_int32_t(prd::ENTER, node.enter, output);
        this->print_int32_t(prd::EXIT, node.exit, output);
        this->print_int64_t(prd::MEMORY, node.limits.memory, output);
        this->print_int64_t(prd::HEAP, node.limits.heap, output);
        this->print_int64_t(prd::STACK, node.limits.stack, output);
        this->print_int64_t(prd::CPU, node.limits.cpu, output);
    }

#define SWITCH_BEGIN(level) switch (level) {
#define SWITCH_END() }
#define RESET_LEVEL_CASE(type) case prd::ResetLevel::type : return #type
#define LAUNCHED_BY_CASE(type) case prd::LaunchedBy::type : return #type
#define SHUTDOWN_TYPE_CASE(type) case prd::ShutdownType::type : return #type
#define MONITOR_TIMEOUT_CASE(type) case prd::MonitorTimeout::type : return #type
#define MONITOR_TIMEOUT_ACTION_CASE(type) case prd::MonitorTimeoutAction::type : return #type
#define POLICY_SCHED_CASE(type) case type : return #type

#define DEFAULT() default: return ""

    std::string get_level_str(prd::ResetLevel level) const
    {
        SWITCH_BEGIN(level)
            RESET_LEVEL_CASE(SOC);
            RESET_LEVEL_CASE(SERVICE_ONLY);
            DEFAULT();
        SWITCH_END()

        return "";
    }

    std::string get_shutdown_type_str(prd::ShutdownType type) const
    {
        SWITCH_BEGIN(type)
            SHUTDOWN_TYPE_CASE(SELF);
            SHUTDOWN_TYPE_CASE(KILL);
            DEFAULT();
        SWITCH_END()

        return "";
    }

    std::string get_launchedby_str(prd::LaunchedBy from) const
    {
        SWITCH_BEGIN(from)
            LAUNCHED_BY_CASE(EM);
            LAUNCHED_BY_CASE(Others);
            DEFAULT();
        SWITCH_END()

        return "";
    }

    std::string get_monitor_timeout_str(prd::MonitorTimeout monitor_timeout) const
    {
        SWITCH_BEGIN(monitor_timeout)
            MONITOR_TIMEOUT_CASE(MONITOR_PROCESS_DONE);
            MONITOR_TIMEOUT_CASE(COLLECT_ONCE);
            DEFAULT();
        SWITCH_END()

        return "";
    }

    std::string get_monitor_timeout_action_str(prd::MonitorTimeoutAction action) const
    {
        SWITCH_BEGIN(action)
            MONITOR_TIMEOUT_ACTION_CASE(NO_ACTION);
            MONITOR_TIMEOUT_ACTION_CASE(FOLLOW_RESET_LEVEL);
            DEFAULT();
        SWITCH_END()

        return "";
    }    

    std::string get_policy_str(int32_t policy) const
    {
        SWITCH_BEGIN(policy)
            POLICY_SCHED_CASE(SCHED_FIFO);
            POLICY_SCHED_CASE(SCHED_RR);
            POLICY_SCHED_CASE(SCHED_OTHER);
            DEFAULT();
        SWITCH_END()

        return "";
    }  

    void print_policy(const std::string &key, int32_t policy, std::string &output) const
    {
        std::string policy_str = get_policy_str(policy);
        this->print_string(key, policy_str, output);       
    }

    void print_resetlevel(const std::string& key, prd::ResetLevel level, std::string& output) const
    {
        std::string level_str = get_level_str(level);
        this->print_string(key, level_str, output);
    }    

    void print_launchedby(const std::string& key, prd::LaunchedBy from, std::string& output) const
    {
        // don't specify EM as it's default value
        if (from == prd::LaunchedBy::EM)
            return;
        std::string from_str = get_launchedby_str(from);
        this->print_string(key, from_str, output);
    }

    void print_shutdown_type(const std::string& key, prd::ShutdownType shutdown_type, std::string& output) const
    {
        if (shutdown_type == prd::ShutdownType::SELF)
            return;
        std::string shutdown_type_str = get_shutdown_type_str(shutdown_type);
        this->print_string(key, shutdown_type_str, output);        
    }

    void print_monitor_timeout(const std::string& key, prd::MonitorTimeout monitor_timeout, std::string& output) const
    {
        if (monitor_timeout == prd::MonitorTimeout::MONITOR_PROCESS_DONE)
            return;
        std::string monitor_timeout_str = get_monitor_timeout_str(monitor_timeout);
        this->print_string(key, monitor_timeout_str, output);
    }

    void print_monitor_timeout_action(const std::string& key, prd::MonitorTimeoutAction action, std::string& output) const
    {
        if (action == prd::MonitorTimeoutAction::NO_ACTION)
            return;
        std::string action_str = get_monitor_timeout_action_str(action);
        this->print_string(key, action_str, output);
    }

private:
};

#endif /* _LIBS_PRINTER_BASE_PRINTER_PRD_PRINTER_H_ */
