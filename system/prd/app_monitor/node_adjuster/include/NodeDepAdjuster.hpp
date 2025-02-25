#ifndef NODE_ADJUSTER_INCLUDE_NODE_DEP_ADJSTER_HPP_
#define NODE_ADJUSTER_INCLUDE_NODE_DEP_ADJSTER_HPP_

#include "INodeDepAdjuster.hpp"

namespace prd
{
namespace node_adjuster
{
class NodeDepAdjuster : public INodeDepAdjuster
{
public:
    NodeDepAdjuster() = default;
    ~NodeDepAdjuster() = default;
 
    NodeDepAdjuster(const NodeDepAdjuster& other) = delete;
    NodeDepAdjuster& operator=(const NodeDepAdjuster& other) = delete;
    
    void Adjust(PrdNodes &nodes) override;
private:
    /// @brief use index to build the dependency relationships among apps
    static void translate_dependent_component_name_2_index(PrdNodes &nodes);

    static void remove_illegal_dependency_relationship(PrdNodes &nodes);

    static void remove_duplicate_dependency(PrdNodes &nodes);

private:
};

} // namespace node_adjuster
} // namespace prd

#endif /* NODE_ADJUSTER_INCLUDE_NODE_DEP_ADJSTER_HPP_ */

