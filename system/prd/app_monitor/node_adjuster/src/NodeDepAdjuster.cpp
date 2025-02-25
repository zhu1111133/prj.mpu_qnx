#include <memory>
#include <algorithm>

#include "NodeDepAdjuster.hpp"
#include "log/Log.hpp"

namespace prd
{
namespace node_adjuster
{
void NodeDepAdjuster::Adjust(PrdNodes &nodes)
{
    uint32_t index = 0;
    for (auto& node : nodes) {
        node.index = index; 
        ++index;
    }

    translate_dependent_component_name_2_index(nodes);

    remove_illegal_dependency_relationship(nodes);
    remove_duplicate_dependency(nodes);
}

void NodeDepAdjuster::translate_dependent_component_name_2_index(PrdNodes &nodes)
{
    for (auto& node : nodes) {
        for (auto iter = node.dependencies.begin(); iter != node.dependencies.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
            // remove it from list if not valid
            if (iter->type_ == Dependency::Type::NOT_INIT) {
                iter = node.dependencies.erase(iter);
                --iter;
                continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
            }

            auto& dep_component = iter->component_;
    
            const auto search_component_name_iter = std::find_if(nodes.begin(), nodes.end(), [&dep_component] (const PrdNode &node) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
                {
                    return node.component == dep_component;
                });
            
            if (search_component_name_iter != nodes.end()) {
                iter->index_ = search_component_name_iter->index;
            } else {
                PRD_Log(Severity::ERROR, "dependency %s not exist, pls check", iter->component_.c_str());
                iter = node.dependencies.erase(iter);
                --iter;                
            }
        }
    }
}

void NodeDepAdjuster::remove_illegal_dependency_relationship(PrdNodes &nodes)
{
    for (auto& node : nodes) {
        for (auto iter = node.dependencies.begin(); iter != node.dependencies.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
            const auto search_index_iter = std::find_if(nodes.begin(), nodes.end(),
                [iter] (const PrdNode& node) -> bool { return iter->index_ == node.index;}); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/

            if (search_index_iter != nodes.end()) {
                // only check termination dependency
                if (iter->type_ != Dependency::Type::TERMINATED) {
                    continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
                }

                if (search_index_iter->launched_by == LaunchedBy::Others) {
                    // remove termination dependency with launched by others, unable to distinguish
                    // 1. never launch
                    // 2. launch and successfully terminated
                    // 3. launch but terminated abnormally

                    PRD_Log(Severity::ERROR, 
                        "depend on termination of [%s] which is launched by Others which is untraceable for us, pls check",
                        iter->component_.c_str());

                    iter = node.dependencies.erase(iter);
                    --iter;
                } else if (not search_index_iter->oneshot) {
                     // remove termination dependency with un-oneshot

                    PRD_Log(Severity::ERROR, "depend on termination of [%s] which is not oneshot, pls check", iter->component_.c_str());
                    
                    iter = node.dependencies.erase(iter);
                    --iter;
                } else {
                    // do nothing
                }
            } else {
                // INFO: log before erase() call
                PRD_Log(Severity::ERROR, "dependent component[%s] can't find by index, pls check", iter->component_.c_str());

                // if dependent component not exist, erase it from list
                iter = node.dependencies.erase(iter);
                --iter;
            }
        }
    }
}

void NodeDepAdjuster::remove_duplicate_dependency(PrdNodes &nodes)
{
    for (auto& node : nodes) { 
        DependenciesPtr search_list;
        // search_list.push_back(&node.dependencies.front());
        for (auto iter = node.dependencies.begin(); iter != node.dependencies.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/

            const auto search_dup_iter = std::find_if(search_list.begin(), search_list.end(),
                [iter] (const prd::Dependency *search_item) -> bool { return iter->index_ == search_item->index_;}); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
            
            if (search_dup_iter != search_list.end()) {
                PRD_Log(Severity::ERROR, "dependent component[%s] duplicated, pls check", iter->component_.c_str());
                // duplicate but different type, set type to terminated in search_list
                if (iter->type_ == (*search_dup_iter)->type_) {
                    (*search_dup_iter)->type_ = Dependency::Type::TERMINATED;
                    
                    PRD_Log(Severity::ERROR, "dependent component[%s] duplicated with different type, pls check",
                        iter->component_.c_str());
                }

                iter = node.dependencies.erase(iter);
                --iter;
            } else {
                search_list.push_back(&(*iter));
            }
        }
    }
}

} // namespace node_adjuster
} // namespace prd
