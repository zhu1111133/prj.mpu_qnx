#ifndef SRC_CONFIG_LOADER_SRC_PRD_NODE_PARSER_INCLUDE_PARSER_FACTORY_HPP_INCLUDED
#define SRC_CONFIG_LOADER_SRC_PRD_NODE_PARSER_INCLUDE_PARSER_FACTORY_HPP_INCLUDED

#include <stdint.h>
#include <string>

#include "prd_node.hpp"

namespace prd
{

class INodeParser
{
public:
    enum class ErrorType : int8_t
    {
        OK = 0,
        PROXY_CREATION_FAILED,
        PATH_NOT_EXIST,
        PATH_NOT_REGULAR_FILE,
        PATH_NOT_DIRECTORY,
        PARSE_FAILED
    };

    virtual ~INodeParser() noexcept = default;

    /// @brief Configure the parse context
    /// @param[in] config_path used to get the configure files
    /// @return NOK if config_path is illegal
    virtual ErrorType init(const std::string &config_path) = 0;

    /// @brief parse and store data to nodes
    /// @param[out] prd_nodes 
    /// @return NOK if error occured
    virtual ErrorType Parse(prd::PrdNodes &prd_nodes) = 0;
};

class NodeParserFactory
{
public:
    NodeParserFactory() = default;
    ~NodeParserFactory() = default;
    static INodeParser* Create();    
};

} /* namespace prd */
#endif /* SRC_CONFIG_LOADER_SRC_PRD_NODE_PARSER_INCLUDE_PARSER_FACTORY_HPP_INCLUDED */

