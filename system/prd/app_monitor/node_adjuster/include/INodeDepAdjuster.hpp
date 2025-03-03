#ifndef NODE_ADJUSTER_INCLUDE_INODE_DEP_ADJSTER_HPP_
#define NODE_ADJUSTER_INCLUDE_INODE_DEP_ADJSTER_HPP_

#include "prd_node.hpp"

namespace prd
{
class INodeDepAdjuster
{
public:
    ~INodeDepAdjuster() = default;
    virtual void Adjust(PrdNodes &nodes) = 0;
};

} // namespace prd

#endif /* NODE_ADJUSTER_INCLUDE_INODE_DEP_ADJSTER_HPP_ */

