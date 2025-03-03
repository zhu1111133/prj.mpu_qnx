#ifndef _LIBS_PARSER_PRD_XML_PARSER_SLM2INNER_XML_PARSER_H_
#define _LIBS_PARSER_PRD_XML_PARSER_SLM2INNER_XML_PARSER_H_
#include <libxml/tree.h>
#include <vector>
#include <functional>

#include "slm2prd_transition_node.h"
#include "slm_node.h"
#include "XmlToolParser.h"

#include "monitored_services.h"

using namespace prd::xml;

class Slm2InnerXmlParser : public prd::xml::PrdNodeHandler
{
public:
    typedef SLMNode::Waitfor Waitfor;
    typedef SLMNode::WaitType WaitType;
    
    Slm2InnerXmlParser(const std::string &dir, prd::Xml2Proxy &xml2_proxy)
        : tool_parser_(*this, dir, dir, xml2_proxy)
        , node_(LaunchMode::NORMAL)
    { 
    }

    /// @brief parse xml info from slm_nodes, when need parse from xml file, 
    ///        inherit Class XmlParser to do that
    /// @param slm_nodes 
    void parse_from_slm_nodes(const SLMNodes& slm_nodes);

    /// @brief if reset_level or launch_by diffs between normal and recovery mode, manually 
    ///        create new xml file 
    /// @param normal 
    /// @param recovery
    /// @param normal_entities
    /// @param recovery_entities 
    void merge_with_monitored_services_configuration(
        const MonitoredServices& normal,
        const MonitoredServices& recovery,
        Entities& normal_entities,
        Entities& recovery_entities);

    INodes& get_nodes() { return nodes_; }

    void set_filter(std::function<bool(const INode &node)> filter) { filter_ = filter; }
    void filter_nodes();
    void filter_entities(LaunchMode mode, Entities& entities);
    void set_keywords();

    void ParseThroughEntityXml(const std::string &filename, LaunchMode mode);
    void getEntitiesInfo(const std::string &filename, Entities &entities);

private:

    virtual bool createNode(const std::string &filename, const std::string &component_name) override;
    virtual bool buildNode(void *xml_node_ptr) override;
    virtual bool finishNode() override;

    bool handle_string(xmlNodePtr children, std::string& out);

    bool handle_reset_level(xmlNodePtr children, prd::ResetLevel &reset_level);
    bool handle_launchedby(xmlNodePtr children, prd::LaunchedBy &launched_by);
    bool handle_monitor_timeout(xmlNodePtr children, MonitorTimeout& monitor_timeout);
    bool handle_monitor_timeout_action(xmlNodePtr children, prd::MonitorTimeoutAction& action);

    bool handle_dep(xmlNodePtr parent, prd::Dependencies &dependencies);
    bool handle_environment(xmlNodePtr parent, prd::Environment &environment);

    bool handle_bool(xmlNodePtr children, bool& out);

    bool handle_waitfor_with_no_op(INode& node, const Waitfor& waitfor);
    std::string get_args(const Waitfor& waitfor);

    void translate_waitfor_2_depend(INode& node, const Waitfor& waitfor);
    std::string create_component_name_for_waitfor(const std::string& filename, const std::string& content);
    void create_component_for_waitfor(INode& base_node, const std::string& component, const Waitfor& waitfor);

    void append_node(const INode& node);
    void create_node_based_on(const MonitoredService& service, LaunchMode mode, Entities& entities);
    void update_with_monitored_info(LaunchMode mode, const MonitoredServices& services, Entities& entities);

    bool is_conflicted(const INode& node1, const INode& node2);
    void set_keywords(LaunchMode mode);
    XmlToolParser tool_parser_;
    INodes nodes_;
    INode node_;
    std::function<bool(const INode& node)> filter_;
};

#endif /* _LIBS_PARSER_PRD_XML_PARSER_SLM2INNER_XML_PARSER_H_ */
