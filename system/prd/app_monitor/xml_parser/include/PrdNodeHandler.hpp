#ifndef _PRD_NODE_HANDLER_H_
#define _PRD_NODE_HANDLER_H_

#include <string>

namespace prd
{
namespace xml
{

class PrdNodeHandler
{
public:
    virtual bool createNode(const std::string &filename, const std::string &component_name) = 0;
    virtual bool buildNode(void *xml_node_ptr) = 0;
    virtual bool finishNode() = 0;
};

} // namespace xml
} // namespace prd

#endif
