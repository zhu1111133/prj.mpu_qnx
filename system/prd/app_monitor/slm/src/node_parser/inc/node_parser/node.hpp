#ifndef CFGLDR_XML_PARSER_NODE_HPP_INCLUDED
#define CFGLDR_XML_PARSER_NODE_HPP_INCLUDED

#include <sys/types.h>

#include <string>
#include <vector>

#include "prd_node.hpp"

#include "utils/AppInstId.hpp"

namespace prd
{
namespace node_parser
{

struct DependencyWithAppId
{
    DependencyWithAppId(AppInstId app_id, Dependency::Type type, Dependency::State state)
        : app_id_(app_id)
        , type_(type)
        , state_(state) {}

    ~DependencyWithAppId() = default;
    DependencyWithAppId(const DependencyWithAppId&) = default;
    DependencyWithAppId(DependencyWithAppId&&) = default;
    
    DependencyWithAppId& operator=(const DependencyWithAppId&) = delete;
    
    AppInstId app_id_{AppInstId::INVALID};
    Dependency::Type type_{Dependency::Type::NOT_INIT};
    Dependency::State state_{Dependency::State::STATELESS};
};

struct ResolverWithAppId
{
    ResolverWithAppId(AppInstId app_id, Dependency::Type type)
        : app_id_(app_id)
        , type_(type) {}

    ~ResolverWithAppId() = default;
    ResolverWithAppId(const ResolverWithAppId&) = default;
    ResolverWithAppId(ResolverWithAppId&&) = default;
    
    ResolverWithAppId& operator=(const ResolverWithAppId&) = delete;
    
    AppInstId app_id_{AppInstId::INVALID};
    Dependency::Type type_{Dependency::Type::NOT_INIT};
};
using DependencyWithAppIds = std::vector<DependencyWithAppId>;
using ResolverWithAppIds = std::vector<ResolverWithAppId>;

using Arguments = std::vector<std::string>;

struct Node
{

    AppInstId app_id{AppInstId::INVALID};
    std::string component;
    std::string command;
    uint32_t coremask = 0;
    uid_t uid = 0;
    gid_t gid = 0;
    std::string secpol_type;
    bool oneshot = false;
    int32_t prio = -1;
    int32_t sched_policy;
    int32_t enter = prd::DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
    int32_t exit = prd::DEFAULT_PROCESS_EXIT_TIMEOUT_MS;
    Environments env_vars;
    Arguments arguments;
    DependencyWithAppIds dependencies;
    ResolverWithAppIds resolvers;
    ResolverWithAppIds session_resolvers;
    int32_t attempts = 0;
    prd::Limits limits;
    prd::ResetLevel reset_level = prd::ResetLevel::NO_RST;
    prd::LaunchedBy launched_by = prd::LaunchedBy::EM;
    prd::ShutdownType shutdown_type = prd::ShutdownType::SELF;
    std::string monitored_keyword;
    prd::MonitorTimeout monitor_timeout = prd::MonitorTimeout::MONITOR_PROCESS_DONE;
    prd::MonitorTimeoutAction monitor_timeout_action = prd::MonitorTimeoutAction::NO_ACTION;

    Node() = default;
    ~Node() = default;

    Node(const Node&) = default;

    Node(Node&&) = default;
    Node& operator=(const Node&) = default;
    
    void reset()
    {
        app_id = AppInstId::INVALID;
        component.clear();
        command.clear();
        coremask = 0;
        uid = 0;
        gid = 0;
        secpol_type.clear();
        oneshot = false;
        prio = -1;
        sched_policy = -1;
        enter = prd::DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
        exit = prd::DEFAULT_PROCESS_EXIT_TIMEOUT_MS;
        env_vars.clear();
        arguments.clear();
        dependencies.clear();
        resolvers.clear();
        attempts = 0;
        limits.memory = -1;
        limits.heap = -1;
        limits.stack = -1;
        limits.cpu = -1;
        reset_level = prd::ResetLevel::NO_RST;
        launched_by = prd::LaunchedBy::EM;
        shutdown_type = prd::ShutdownType::SELF;
        monitored_keyword.clear();
        monitor_timeout = prd::MonitorTimeout::MONITOR_PROCESS_DONE;
        monitor_timeout_action = prd::MonitorTimeoutAction::NO_ACTION;
    }
};

typedef std::vector<Node> Nodes;

void handle_user_group(const std::string &user_group, uid_t &uid, gid_t &gid);
void split_string(const std::string &info, char delimiter, std::vector<std::string> &container);
void split_environment(const std::string &environment, std::string &key, std::string &value);

} /* namespace node_parser */
} /* namespace prd */
#endif

