#include <unistd.h>
#include <cstdlib>

#include <string>
#include <vector>

#include <libxml/tree.h>

#include "XmlParser.hpp"
#include "log/Log.hpp"

namespace prd
{
namespace xml
{

bool XmlParser::GetEntitiesInfo(const std::string &filename, Entities &entities)
{
    std::string full_name(system_config_dir_ + "/" + filename);
    /* Load XML document */
    auto doc = proxy_.read_file(full_name.c_str(), nullptr, 0);
    if (doc == nullptr) {   
        PRD_Log(Severity::ERROR, "GetEntitiesInfo doc is null");
        error_handle();
        return false; 
    }

    xmlNodePtr root = reinterpret_cast<xmlNodePtr>(proxy_.get_root_element_from(doc));
    auto entity_node = root->children;
    for (auto cur_node = entity_node; cur_node; cur_node = cur_node->next) {
        if (cur_node->type == XML_ENTITY_REF_NODE) {
            auto entity = reinterpret_cast<xmlEntity*>(proxy_.get_doc_entity(doc, reinterpret_cast<const char*>(cur_node->name)));
            if (entity->SystemID) {
                entities.index.push_back(reinterpret_cast<const char*>(cur_node->name));
                entities.map[reinterpret_cast<const char*>(cur_node->name)] = reinterpret_cast<const char*>(entity->SystemID);
            } else {
                PRD_Log(Severity::ERROR, "SystemID of %s is null, check why", cur_node->name);
                error_handle();
                continue;
            }
        }
    }

    proxy_.free_doc(doc);
    return true;
}

void XmlParser::ParseThroughEntities(const Entities &entities)
{
    for(auto& entity_name : entities.index) {
        handleEntityXmlFile(entities.map.at(entity_name));
    }
}

void XmlParser::handleEntityXmlFile(const std::string &filename)
{
    // PRD_Log(Severity::INFO, "handleEntityXmlFile filename:%s\n", filename.c_str());
    
    std::string full_name(components_dir_ + "/" + filename);
    auto doc = proxy_.parse_entity(full_name.c_str());
    if (doc == nullptr) {
        PRD_Log(Severity::ERROR, "handleEntityXmlFile - [%s]doc nullptr\n", full_name.c_str());
        error_handle();
        return;
    }

    auto root = proxy_.get_root_element_from(doc);
    if (root == nullptr) {
        PRD_Log(Severity::ERROR, "handleEntityXmlFile root nullptr\n");
        error_handle();
        return;        
    }

    handleRootnode(filename, root);

    proxy_.free_doc(doc);
}

const char *XmlParser::get_prop(const void *node, const char *name)
{
    return proxy_.get_prop(node, name);
}

} // namespace xml
} // namespace prd