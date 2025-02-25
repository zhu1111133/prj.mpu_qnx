#include "xml_parser/Parser.hpp"
#include "Xml2Proxy.hpp"

namespace prd
{
namespace node_parser
{

XmlParser::XmlParser(Xml2Proxy *proxy)
    : proxy_{proxy}
{

}

INodeParser::ErrorType XmlParser::init(const std::string &config_path)
{
    struct stat path_stat;
    bool path_exist = (stat(config_path.c_str(), &path_stat) == 0);
    if (not path_exist) {
        return ErrorType::PATH_NOT_EXIST;
    }

    if ((path_stat.st_mode & S_IFMT) != S_IFREG) {
        return ErrorType::PATH_NOT_REGULAR_FILE;
    }

    auto index = config_path.find_last_of('/');
    if (index != std::string::npos) {
        config_dir_ = config_path.substr(0, index);
        // won't be empty as checked with stat()
        prd_xml_file_ = config_path.substr(index+1);
    } else {
        prd_xml_file_ = config_path;
    }

    return ErrorType::OK;
}

INodeParser::ErrorType XmlParser::Parse(prd::PrdNodes &prd_nodes)
{
    if (proxy_ == nullptr) {
        return ErrorType::PROXY_CREATION_FAILED;
    }
    xml::PrdEntityXmlParserHelper xml_parser(config_dir_, prd_nodes, *proxy_);
    return xml_parser.ParseDocEntity(prd_xml_file_) == true ? ErrorType::OK : ErrorType::PARSE_FAILED;
}

} /* namespace node_parser */

// static
INodeParser* NodeParserFactory::Create()
{
    return new node_parser::XmlParser(Xml2ProxyFactory::create());
}

} /* namespace prd */