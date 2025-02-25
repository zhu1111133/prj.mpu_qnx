#ifndef NODE_ADJUSTER_INCLUDE_NODE_CHECKER_HPP_
#define NODE_ADJUSTER_INCLUDE_NODE_CHECKER_HPP_

#include "INodeChecker.hpp"

namespace prd
{
namespace node_adjuster
{

/// @brief used to check nodes are OK in host and device context
class NodeChecker : public INodeChecker
{
public:
    NodeChecker() = default;
    ~NodeChecker() = default;

    NodeChecker(const NodeChecker& other) = delete;
    NodeChecker& operator=(const NodeChecker& other) = delete;

    bool SanityCheck(const PrdNodes &nodes) override;
private:
    static bool dependency_verify(const PrdNodes &nodes);
    static bool dependency_traversal(
        const PrdNodes &nodes,
        std::vector<const PrdNode*> &visits, 
        std::unique_ptr<bool[]> &visited,
        const uint32_t checking_id);

};

} // namespace node_adjuster
} // namespace prd

#endif /* NODE_ADJUSTER_INCLUDE_NODE_CHECKER_HPP_ */

