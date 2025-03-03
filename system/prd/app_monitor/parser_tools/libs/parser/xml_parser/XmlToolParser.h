#ifndef _LIBS_PARSER_XML_PARSER_XML_TOOL_PARSER_H_
#define _LIBS_PARSER_XML_PARSER_XML_TOOL_PARSER_H_

#include <string>
#include <map>

#include "xml_common.hpp"
#include "PrdEntityXmlParser.hpp"
#include "node.h"

class XmlToolParser final : public prd::xml::PrdEntityXmlParser
{
public:
    /// @brief 
    /// @param xmlfiles_collect_reg  like "^SLM.*\\.xml$"
    XmlToolParser(
        PrdNodeHandler &handler,
        const std::string &system_config_dir,
        const std::string &components_dir,
        const std::string& xmlfiles_collect_reg,
        prd::Xml2Proxy &xml2_proxy);

    XmlToolParser(
        PrdNodeHandler &handler,
        const std::string &system_config_dir,
        const std::string &components_dir,
        prd::Xml2Proxy &xml2_proxy);

    /// @brief used to parse xml files in the specified directory
    void ParseThroughRegex(LaunchMode mode);
    void ParseThroughEntityXml(const std::string &filename, LaunchMode mode);

    /// @brief used to get key / value map to generate prd.xml / prd_recovery.xml
    /// @param filename     
    /// @param entities like {"lcm" : "PRD_LCM.xml"}
    void getEntitiesInfo(const std::string& filename, Entities& entities);

    LaunchMode mode() { return mode_; }

    virtual void error_handle() override;    
    
private:

    void prepatch_useless_xmlfile();

    /// @brief is useless, then ignore the xml file
    /// @param filename 
    /// @return 
    bool is_useless_xmlfile(const std::string& filename) const;
private:
    std::string system_config_dir_;
    std::string xmlfiles_collect_reg_;
    std::vector<std::string> useless_nodenames_;
    LaunchMode mode_{LaunchMode::NORMAL};
};

#endif /* _LIBS_PARSER_XML_PARSER_XML_TOOL_PARSER_H_ */
