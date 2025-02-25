#ifndef NODE_ADJUSTER_INCLUDE_INODE_CHECKER_HPP_
#define NODE_ADJUSTER_INCLUDE_INODE_CHECKER_HPP_

#include "prd_node.hpp"

namespace prd
{
/// @brief used to check nodes are OK in host and device context
class INodeChecker
{
public:
    ~INodeChecker() = default;
    /// @brief check whether nodes relationships are OK
    /// @return 
    virtual bool SanityCheck(const PrdNodes &nodes) =0;
};

} // namespace prd

#endif /* NODE_ADJUSTER_INCLUDE_INODE_CHECKER_HPP_ */

