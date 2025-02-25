#ifndef _LIBS_PARSER_SLM_XML_PARSER_SLM_XML_PARSER_H_
#define _LIBS_PARSER_SLM_XML_PARSER_SLM_XML_PARSER_H_
#include <libxml/tree.h>
#include <string>
#include <vector>

#include "XmlToolParser.h"
#include "slm_node.h"

#include "prd_xml_string.hpp"

using namespace prd::xml;

class SLMXmlParser : public ISNodeGetter, public prd::xml::PrdNodeHandler 
{
public:
    typedef SLMNode::Waitfor Waitfor;
    typedef SLMNode::WaitType WaitType;

    /// @brief 
    /// @param xmlfiles_collect_reg  like "^SLM.*\\.xml$"
    SLMXmlParser(
        const std::string &system_config_dir,
        const std::string &components_dir,
        const std::string& xmlfiles_collect_reg, prd::Xml2Proxy &xml2_proxy);

    SLMXmlParser(
        const std::string &system_config_dir,
        const std::string &components_dir,
        prd::Xml2Proxy &xml2_proxy);

    SLMNodes& get_nodes() { return nodes_; }
    virtual const SLMNodes& get_nodes() const override { return nodes_; } 
    
    void ParseThroughEntityXml(const std::string &filename, LaunchMode mode);

private:
    virtual bool createNode(const std::string &filename, const std::string &component_name) override;
    virtual bool buildNode(void *xml_node_ptr) override;
    virtual bool finishNode() override;

    void handle_string(xmlNodePtr children, std::string& item);
    void handle_waitfors(xmlNodePtr parent, std::vector<Waitfor>& waitfors);
    void handle_deps(xmlNodePtr parent, std::vector<std::string>& dependencies);
    bool handle_environment(xmlNodePtr parent, prd::Environment &environment);


    void get_waitfor_polltime(xmlNodePtr children, std::string& poll, std::string& timeout);
    XmlToolParser tool_parser_;
    SLMNode node_;
    SLMNodes nodes_; 
};

#endif /* _LIBS_PARSER_SLM_XML_PARSER_SLM_XML_PARSER_H_ */
