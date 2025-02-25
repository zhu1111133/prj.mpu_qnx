#ifndef _INCLUDE_PRD_PRD_ENTITY_XML_PARSER_HELPER_HPP_
#define _INCLUDE_PRD_PRD_ENTITY_XML_PARSER_HELPER_HPP_

#include <string>

#include "prd_node.hpp"

#include "PrdNodeHandler.hpp"
#include "PrdEntityXmlParser.hpp"
#include "Xml2Proxy.hpp"

namespace prd
{
namespace xml
{

class PrdEntityXmlParserHelper : public PrdNodeHandler
{
public:
    PrdEntityXmlParserHelper(const std::string &dir, PrdNodes &nodes, Xml2Proxy &proxy)
        : PrdNodeHandler()
        , parser_(*this, dir, dir, proxy)
        , nodes_(nodes)
        , proxy_(proxy)
    { 
    }

    /// @brief parse prd.xml to get information of app set
    /// @param filename 
    /// @return 
    bool ParseDocEntity(const std::string &filename);
protected:
    virtual bool createNode(const std::string &filename, const std::string &component_name) override;
    virtual bool buildNode(void *xml_node_ptr) override;
    virtual bool finishNode() override;

private:
    PrdEntityXmlParser parser_;
    PrdNodes &nodes_;
    Xml2Proxy &proxy_;    
    PrdNode tmp_node_;
};

} // namespace xml
} // namespace prd

#endif /* _INCLUDE_PRD_PRD_ENTITY_XML_PARSER_HELPER_HPP_ */