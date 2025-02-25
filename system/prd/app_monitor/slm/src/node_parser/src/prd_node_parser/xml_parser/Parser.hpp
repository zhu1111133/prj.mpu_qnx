#ifndef SRC_NODE_PARSER_SRC_PRD_NODE_PARSER_XML_PARSER_PARSER_HPP_INCLUDED
#define SRC_NODE_PARSER_SRC_PRD_NODE_PARSER_XML_PARSER_PARSER_HPP_INCLUDED
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <string>
#include <memory>

#include "prd_node.hpp"
#include "ParserFactory.hpp"
#include "prd/PrdEntityXmlParserHelper.hpp"

namespace prd
{
class Xml2Proxy;
namespace node_parser
{

class XmlParser : public INodeParser
{
public:
    XmlParser(Xml2Proxy *proxy);

    virtual ~XmlParser() noexcept = default;

    /// @brief Configure the parse context
    /// @param[in] config_path used to get the configure files, must be FILE name not DIR
    /// @return NOK if config_path is illegal
    ErrorType init(const std::string &config_path) override;

    /// @brief parse and store data to nodes
    /// @param[out] prd_nodes
    /// @return NOK if error occured
    ErrorType Parse(prd::PrdNodes &prd_nodes) override;

private:
    std::string config_dir_;
    std::string prd_xml_file_;
    std::unique_ptr<Xml2Proxy> proxy_;
};

} /* namespace node_parser */

} /* namespace prd */
#endif /* SRC_NODE_PARSER_SRC_PRD_NODE_PARSER_XML_PARSER_PARSER_HPP_INCLUDED */
