#include <sys/types.h>
#include <cstdlib>
#include <cctype>
#include <getopt.h>

#include <algorithm>
#include <string>
#include <sstream>
#include <iostream>

#include "node_parser/PrdCfgUtils.hpp"
#include "log/Log.hpp"

#include "ParserFactory.hpp"
#include "INodeDepAdjuster.hpp"
#include "INodeChecker.hpp"

extern char **environ;

namespace prd
{
namespace node_parser
{

static constexpr const char* helpMessage
    = "\n\nPRD - Launch and Monitor Manager \n"
      "Usage: \n"
      "   -h                Print this help message. \n"
      "   --"
      LAUNCH_PARAMETER_CONFIG_PATH
      "     Indicate where to read the config path <file|directory>. \n"
      "   --"
      LAUNCH_PARAMETER_CRASHED
      "         Indicate not first launched from system boot. \n";

PrdCfgUtils::PrdCfgUtils()
    : log::IGetProcessName()
    , getopt_helper_(GetOptHelperFactory::create())
{
    std::string key;
    std::string value;
    for (char **env = environ; *env != nullptr; ++env) {
        split_environment(*env, key, value);
        default_env_map_[key] = value;
    }
}

void PrdCfgUtils::set_default_value()
{
    for (auto& node : root_nodes_) {
        if (node.attempts == 0) {
            node.attempts = 3;
        }
    }
}

bool PrdCfgUtils::load_configuration( /*PRQA S 2755 ++ #RB_DEVIATION_PJ-W3_qacpp_2755*/
    INodeParser &parser,
    INodeDepAdjuster &adjuster,
    INodeChecker &checker,
    const std::string &config_path)
{
    PRD_Log(Severity::INFO, "load_configuration config_path:%s", config_path.c_str());

    prd::PrdNodes prd_nodes;

    INodeParser::ErrorType et = parser.init(config_path);
    if (et != INodeParser::ErrorType::OK) {
        PRD_Log(Severity::ERROR, "load_configuration Init failed ret:%d", et);
        return false;
    }

    et = parser.Parse(prd_nodes);
    if (et != INodeParser::ErrorType::OK) {
        PRD_Log(Severity::ERROR, "load_configuration Parse failed ret:%d", et);
        return false;
    }
    
    adjuster.Adjust(prd_nodes);

    // adjust before check
    const bool ret = checker.SanityCheck(prd_nodes);
    if (ret == false) {
        PRD_Log(Severity::ERROR, "load_configuration SanityCheck failed");
        return false;            
    }

#if 0 // print env variables
    for (auto& pair : default_env_map_) {
        PRD_Log(Severity::INFO, "[%s]=[%s]", pair.first.c_str(), pair.second.c_str());
    }
#endif
    // INFO: at this time, any node in prd_nodes is legal and valid
    //       not ignore action in this for statement.
    //       it also tells that prd_node.index == prd_nodes[prd_node.index].index
    for (auto& prd_node : prd_nodes) {
        Node node;
        node.component = prd_node.component;
        node.app_id = app_inst_id::FromId(prd_node.index);
        node.command = prd_node.command;
        node.coremask = prd_node.runmask;
        handle_user_group(prd_node.user_group, node.uid, node.gid);
        node.secpol_type = prd_node.secpol_type;
        node.oneshot = prd_node.oneshot;
        node.prio = prd_node.priority;
        node.sched_policy = prd_node.sched_policy;
        node.enter = prd_node.enter;
        node.exit = prd_node.exit;


        prd::EnvironmentMap env_map;
        // inherit environments from exmd
        if (prd_node.environment.clear == prd::Environment::Clear::NONE) {
            env_map = get_default_env_map();
        }

        prd::Environments env_vec;
        split_string(prd_node.environment.envvar, ' ', env_vec);
        // override default or create new key-value pair
        for (auto& env : env_vec) {
            std::string key;
            std::string value;
            split_environment(env, key, value);
            env_map[key] = std::move(value);
        }

        for (auto& env_pair : env_map) {
            std::string env_str{env_pair.first + "=" + env_pair.second};
            node.env_vars.push_back(std::move(env_str));
        }

        std::vector<std::string> argument_vec;
        split_string(prd_node.arguments, ' ', argument_vec);
        node.arguments = std::move(argument_vec);

        for (auto& prd_node_dep : prd_node.dependencies) {
            node.dependencies.emplace_back(app_inst_id::FromId(prd_node_dep.index_), prd_node_dep.type_, prd_node_dep.state_);
        }
  
        node.attempts = prd_node.attempts;

        node.limits = prd_node.limits;

        node.reset_level = prd_node.reset_level;
        node.launched_by = prd_node.launched_by;
        node.shutdown_type = prd_node.shutdown_type;

        node.monitored_keyword = prd_node.monitored_keyword;
        node.monitor_timeout = prd_node.monitor_timeout;
        node.monitor_timeout_action = prd_node.monitor_timeout_action;

        root_nodes_.push_back(std::move(node));
    }

    // build up resolvers
    for (auto& node : root_nodes_) {
        for (auto& dependency : node.dependencies) {
            const uint32_t index = static_cast<uint32_t>(dependency.app_id_);

            // check that out of bounds access
            if (index >= root_nodes_.size()) {
                // should never happen as sanity_check() called above
                PRD_Log(Severity::ERROR, "index out of range");
                continue;
            }

            root_nodes_[index].resolvers.emplace_back(node.app_id, dependency.type_);

            if (dependency.state_ == Dependency::State::SESSION) {
                root_nodes_[index].session_resolvers.emplace_back(node.app_id, dependency.type_);
            }
        }
    }
    
    set_default_value();

    return sanity_check();
}

bool PrdCfgUtils::sanity_check()
{
    // the number of [arguments] [env variables] checking
    for (auto& node : root_nodes_) {   
        if (node.arguments.size() > prd::MAX_ARGUMENTS) {
            PRD_AppLog(Severity::ERROR, node.app_id, "the number of arguments out of limits:%u", prd::MAX_ARGUMENTS);
            return false;
        }

        if (node.env_vars.size() > prd::MAX_ENV_VARIABLES) {
            PRD_AppLog(Severity::ERROR, node.app_id, "the number of env variables out of limits:%u", prd::MAX_ENV_VARIABLES);
            return false;
        }
    }

    return true;
}

void PrdCfgUtils::add_crash_flag(AppInstId app_id)
{
    const char ENV_CRASHED[] = "PRD_CRASHED=1";

    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= root_nodes_.size()) {
        return;
    }
    
    root_nodes_[index].env_vars.push_back(&ENV_CRASHED[0]);
}

bool PrdCfgUtils::get_process_name(AppInstId app_id, const char** process_name) const
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= root_nodes_.size()) {
        *process_name = nullptr;
        return false;
    }

    *process_name = root_nodes_[index].component.c_str();
    return true;
}

bool PrdCfgUtils::get_exec_attrs(AppInstId app_id, utils::ExecInstanceAttr &attrs)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= root_nodes_.size()) {
        return false;
    }

    auto ignored = attrs.set_cpumask(root_nodes_[index].coremask);
    static_cast<void>(ignored);

    ignored = attrs.set_sched_default();
    static_cast<void>(ignored);

    utils::SchedulingParameters sched;
    attrs.get_scheduling_parameters(sched);
    int32_t sched_policy = sched.get_scheduling_policy();
    int32_t priority = sched.get_scheduling_priority()->sched_priority;
    if (root_nodes_[index].prio >= 0) {
        priority = root_nodes_[index].prio;
    }
    if (root_nodes_[index].sched_policy >= 0) {
        sched_policy = root_nodes_[index].sched_policy;
    }
    ignored = attrs.set_sched(sched_policy, priority);
    static_cast<void>(ignored);

    attrs.set_credentials(root_nodes_[index].uid, root_nodes_[index].gid);
    if (not root_nodes_[index].secpol_type.empty()) {
        attrs.set_qnx_secpol_type(root_nodes_[index].secpol_type);
    }

    auto& limits = root_nodes_[index].limits;
    if (limits.heap >= 0) {
        const utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::HEAP, static_cast<utils::ProcessLimit::LimitValue>(limits.heap));
        attrs.set_process_limit(pLimit);
    }
    
    if (limits.memory >= 0) {
        const utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::ADDRESSSPACE, static_cast<utils::ProcessLimit::LimitValue>(limits.memory));
        attrs.set_process_limit(pLimit);
    }

    if (limits.stack >= 0) {
        const utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::STACK, static_cast<utils::ProcessLimit::LimitValue>(limits.stack));
        attrs.set_process_limit(pLimit);
    }
    
    if (limits.cpu >= 0) {
        const utils::ProcessLimit pLimit(utils::ProcessLimit::LimitType::CPU, static_cast<utils::ProcessLimit::LimitValue>(limits.cpu));
        attrs.set_process_limit(pLimit);
    }

    return true;
}

bool PrdCfgUtils::get_number_of_restart_attempts(AppInstId app_id, int32_t& attempts) {    
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= root_nodes_.size()) {
        return false;
    }    
    attempts = root_nodes_[index].attempts;

    return true;
}

void PrdCfgUtils::get_list_of_to_be_start_appids(AppInstIds &app_ids)
{
    app_ids.clear();
    for (auto& node : root_nodes_) {
        if (node.launched_by == prd::LaunchedBy::EM) {
            app_ids.push_back(node.app_id);
        }
    }
}

bool PrdCfgUtils::is_first_time() const
{
    return is_first_time_;
}

enum class LaunchParaters : int32_t
{
    CRASHED = 0,
    CONFIG_PATH = 1,
};

static struct option long_options[] = 
{ 
    {LAUNCH_PARAMETER_CRASHED,          no_argument,        nullptr, 0},
    {LAUNCH_PARAMETER_CONFIG_PATH,      required_argument,  nullptr, 0},
    {nullptr, 0, nullptr, 0} 
};

bool PrdCfgUtils::parse_arguments(const int32_t argc, char* const argv[])
{
    if (getopt_helper_ == nullptr) {
        PRD_Log(Severity::ERROR, "getopt helper nullptr");
        return false;
    }

    const std::string opt_string{"ht:"};

    bool ret = true;
    bool stop_loop = false;

    int32_t option_index = 0;
    // Read in the input arguments for emxd
    while (!stop_loop) {
        int32_t const selection = getopt_helper_->getopt_long(argc, argv, opt_string.c_str(), &long_options[0], &option_index);
        switch (selection)
        {
        // -h: Help message
        case 'h':
        {
            ret = false;
        }
        break;
        case 't':
        {
            // ignored
        }
        break;        
        // in long_options
        case 0:
        {
            const LaunchParaters para = static_cast<LaunchParaters>(option_index); /*PRQA S 4899 ++ #RB_DEVIATION_PJ-W3_qacpp_4899*/
            if (para == LaunchParaters::CRASHED) {
#ifndef WORK_MODE_MONITOR_ONLY_ENABLED
                is_first_time_ = false;
#endif                    
            } else if (para == LaunchParaters::CONFIG_PATH) {
                config_path_ = optarg;
            } else {
                // non-reachable
            }
        }
        break;
        // check if -1 is ok or not.
        case -1:
        {
        }
        break;
        default:
        {
            // Set a flag to display the help-message
            ret = false;
        }
        break;
        }

        if ((selection == -1) || (true != ret)) {
            stop_loop = true;
        }
    }

    if (ret != true) {
        std::cerr << helpMessage;
    }
    return ret;
}

}
}
