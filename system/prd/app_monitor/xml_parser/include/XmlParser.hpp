#ifndef _XML_PARSER_H_
#define _XML_PARSER_H_

#include <string>
#include "xml_common.hpp"
#include "Xml2Proxy.hpp"

namespace prd
{
namespace xml
{

class XmlParser
{
public:
    /// @brief specify the directory where xml set locate
    /// @param system_config_dir like /etc/system/config/prd/
    /// @param components_dir like /etc/system/config/prd/, can be different with system_config_dir
    XmlParser(const std::string &system_config_dir, const std::string &components_dir, Xml2Proxy &proxy)
        : system_config_dir_(system_config_dir)
        , components_dir_(components_dir)
        , proxy_(proxy)
    {
    }

    ~XmlParser() = default;
    
    /// @brief used to get key / value map in doc entities
    /// @param filename like prd.xml / prd_recovery.xml
    /// @param entities like {"lcm" : "PRD_LCM.xml"}
    bool GetEntitiesInfo(const std::string &filename, Entities &entities);

    /// @brief used to get the on-work PREFIX_xx.xml file set
    /// @param entities like PRD_xx.xml set
    void ParseThroughEntities(const Entities &entities);

protected:
    virtual void error_handle() {}
    
    /// @brief handle the xml root node
    /// @param filename the filename of the xml file, like PRD_xx.xml
    /// @param root xml tree root 
    virtual void handleRootnode(const std::string &filename, void *root) = 0;
    
    void handleEntityXmlFile(const std::string &filename);

    const char *get_prop(const void *node, const char *name);

private:
    std::string system_config_dir_;
    std::string components_dir_;
    
    Xml2Proxy &proxy_;
};

} // namespace xml
} // namespace prd

#endif
