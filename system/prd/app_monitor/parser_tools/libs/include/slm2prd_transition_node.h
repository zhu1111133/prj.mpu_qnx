#ifndef _PRD_NODE_H_
#define _PRD_NODE_H_

#include <string>
#include <vector>

#include "tools_common.h"
#include "node.h"
#include "prd_node.hpp"

class INode : public Node
{
public:
    INode(LaunchMode mode)
        : Node(mode) {}


    prd::Dependencies dependencies;
    bool oneshot = false;
    bool waitfor_delay_is_ignored = false;
    prd::ResetLevel reset_level = prd::ResetLevel::NO_RST;
    prd::LaunchedBy launched_by = prd::LaunchedBy::EM;      
    prd::ShutdownType shutdown_type = prd::ShutdownType::SELF;      
    std::string monitored_keyword;
    prd::MonitorTimeout monitor_timeout{prd::MonitorTimeout::MONITOR_PROCESS_DONE};
    prd::MonitorTimeoutAction monitor_timeout_action{prd::MonitorTimeoutAction::NO_ACTION};

    int32_t attempts{0};
    uint32_t runmask{0};
    int32_t priority{-1};
    int32_t sched_policy{-1};
    int32_t enter{prd::DEFAULT_PROCESS_ENTER_TIMEOUT_MS};
    int32_t exit{prd::DEFAULT_PROCESS_EXIT_TIMEOUT_MS};
    prd::Limits limits;

    void reset()
    {
        Node::reset();
        dependencies.clear();
        oneshot = false;
        waitfor_delay_is_ignored = false;
        reset_level = prd::ResetLevel::NO_RST;
        launched_by = prd::LaunchedBy::EM;
        shutdown_type = prd::ShutdownType::SELF;
        monitored_keyword.clear();
        monitor_timeout = prd::MonitorTimeout::MONITOR_PROCESS_DONE;
        monitor_timeout_action = prd::MonitorTimeoutAction::NO_ACTION;

        attempts = 0;
        runmask = 0;
        priority = -1;
        sched_policy = -1;
        enter = prd::DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
        exit = prd::DEFAULT_PROCESS_EXIT_TIMEOUT_MS;
        limits.memory = -1;
        limits.heap = -1;
        limits.stack = -1;
        limits.cpu = -1;
    }
};

typedef std::vector<INode> INodes;

static constexpr const char CHECK_PATH[] = "/bin/prd_check_path";
static constexpr const char DEFAULT_TYPE[] = "default_root_t";

#endif