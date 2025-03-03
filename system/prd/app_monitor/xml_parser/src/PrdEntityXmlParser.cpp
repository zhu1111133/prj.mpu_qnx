#include <unistd.h>
#include <cstdlib>
#include <cstring>

#include <string>
#include <vector>

#include <libxml/tree.h>

#include "PrdEntityXmlParser.hpp"

#include "prd_xml_string.hpp"

#include "log/Log.hpp"

namespace prd
{
namespace xml
{
void PrdEntityXmlParser::handleRootnode(const std::string &filename, void *xml_node_ptr)
{
    xmlNodePtr root = reinterpret_cast<xmlNodePtr>(xml_node_ptr);
    if (root == nullptr)
        return;

    for (;root; root=root->next) {
        const char* name = reinterpret_cast<const char*>(root->name);
        if (root->type == XML_ELEMENT_NODE && strcmp(name, prd::COMPONENT) == 0) {
            auto com_name = get_prop(root, prd::COMPONENT_ATTR_NAME);
            if (com_name == nullptr) {
                PRD_Log(Severity::ERROR, "<component> has no name, ignored");
                error_handle();
                continue;
            }

            xmlNodePtr children = root->children;
            std::string component_name(com_name);
            bool succ = handler_.createNode(filename, component_name);
            if (not succ) {
                PRD_Log(Severity::ERROR, "createNode[%s] failed", component_name.c_str());
                error_handle();
                continue;
            }

            for (;children; children=children->next) {
                if (children && children->type == XML_ELEMENT_NODE) {
                    succ = handler_.buildNode(children);
                    if (not succ) {
                        if (std::string("report") != reinterpret_cast<const char*>(children->name)) {
                            PRD_Log(Severity::ERROR, "buildNode[%s] failed, <%s> ignored",
                                component_name.c_str(),
                                reinterpret_cast<const char*>(children->name));
                        }
                        error_handle();
                        continue;
                    }
                }
            }

            succ = handler_.finishNode();
            if (not succ) {
                PRD_Log(Severity::ERROR, "finishNode[%s] failed", component_name.c_str());
                error_handle();
                continue;
            }
        }
    }
}

bool PrdEntityXmlParser::ParseDocEntity(const std::string &filename)
{
    Entities entities;
    bool succ = GetEntitiesInfo(filename, entities);
    if (not succ) {
        return succ;
    }

    ParseThroughEntities(entities);
    return true;
}

} // namespace xml
} // namespace prd