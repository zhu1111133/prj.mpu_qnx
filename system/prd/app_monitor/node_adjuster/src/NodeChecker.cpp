#include <memory>
#include <algorithm>

#include "NodeChecker.hpp"
#include "log/Log.hpp"

namespace prd
{
namespace node_adjuster
{
bool NodeChecker::SanityCheck(const PrdNodes &nodes)
{
    const bool result = dependency_verify(nodes);
    if (result == false) {
        return false;
    }
    
    return true;
}

// static
bool NodeChecker::dependency_verify(const PrdNodes &nodes)
{
    // The algorithm here does a depth first traversal of the dependency graph.
    // The visit stack models the instances we saw as dependencies and still
    // need to traverse.
    std::vector<const PrdNode*> visits;

    for (auto& node : nodes) {
        std::unique_ptr<bool[]> visited{new bool[nodes.size()]};

        visits.push_back(&node);

        // supposed that index is valid here
        visited[node.index] = true;

        // traverse until there is nothing else we can visit.
        while (!visits.empty()) {
            if (false == dependency_traversal(nodes, visits, visited, node.index)) {
                PRD_Log(Severity::ERROR, "dependency_traversal() failed");
                return false;
            }
        }
    }

    // didn't find any circles
    return true;
}

bool NodeChecker::dependency_traversal(
    const PrdNodes &nodes,
    std::vector<const PrdNode*> &visits,
    std::unique_ptr<bool[]> &visited, /*PRQA S 4283 ++ #RB_DEVIATION_PJ-W3_qacpp_4283*/
    const uint32_t checking_id)
{
    auto &node = *visits.back();
    visits.pop_back();
    
    for (auto& dependency : node.dependencies) {
        // circle found
        if ((dependency.index_ == checking_id)) {
            PRD_Log(Severity::ERROR, "circle found, pls check [%s]", dependency.component_.c_str());
            return false;
        }

        const uint32_t index = dependency.index_;
        if (index >= nodes.size()) {
            return false;
        }

        if (not visited[index]) {
            visited[index] = true;
            visits.push_back(&nodes[index]);
        }
    }

    return true;
}

} // namespace node_adjuster
} // namespace prd
