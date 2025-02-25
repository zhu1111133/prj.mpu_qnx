#ifndef _PRD_ENTITY_XML_PARSER_H_
#define _PRD_ENTITY_XML_PARSER_H_

#include <string>
#include "XmlParser.hpp"
#include "PrdNodeHandler.hpp"

namespace prd
{
namespace xml
{

class PrdEntityXmlParser : public XmlParser
{
public:
    /// @brief specify the directory where xml set locate
    /// @param system_config_dir like /etc/system/config/prd/
    /// @param components_dir like /etc/system/config/prd/, can be different with system_config_dir
    PrdEntityXmlParser(PrdNodeHandler &handler, const std::string &system_config_dir, const std::string &components_dir, Xml2Proxy &proxy)
        : XmlParser(system_config_dir, components_dir, proxy)
        , handler_(handler)
    {
    }

    ~PrdEntityXmlParser() = default;

    /// @brief used to parse doc entity file
    /// @param filename prd.xml
    bool ParseDocEntity(const std::string &filename);

protected:    
    /// @brief handle the xml root node
    /// @param filename the filename of the xml file, like PRD_xx.xml
    /// @param root xml tree root 
    virtual void handleRootnode(const std::string &filename, void *xml_node_ptr) override;

private:
    PrdNodeHandler &handler_;
};

} // namespace xml
} // namespace prd

#endif
