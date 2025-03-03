#include "pm_base/ExecInfo.hpp"
#include "node_parser/PrdCfgUtils.hpp"

namespace prd
{
namespace pm
{

ExecInfo::~ExecInfo() noexcept
{
    app_pids_.clear();
}

bool ExecInfo::init(const node_parser::Nodes &root_nodes)
{
    for (auto& node : root_nodes) {
        app_pids_.emplace_back(node.app_id);
    }
    return true;
}

AppInstId ExecInfo::get_appid(const pid_t pid)
{
    pid_t p = -1;
    for (auto& app_pid : app_pids_) {
        p = app_pid.get_pid();
        if (p == pid) {
            return app_pid.get_appid();
        }
    }

    return AppInstId::INVALID;
}

pid_t ExecInfo::get_pid(AppInstId app_id)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= app_pids_.size()) {
        return -1;
    }

    return app_pids_[index].get_pid();
}

bool ExecInfo::set_pid(AppInstId app_id, const pid_t pid)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= app_pids_.size()) {
        return false;
    }

    app_pids_[index].set_pid(pid);

    return true;
}

bool ExecInfo::reset_pid(AppInstId app_id)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= app_pids_.size()) {
        return false;
    }

    app_pids_[index].reset_pid();

    return true;
}

} // namespace pm
} // namespace prd
