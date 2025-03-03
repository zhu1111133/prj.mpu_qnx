#ifndef SRC_NODE_PARSER_SRC_PRD_NODE_PARSER_FLATBUFFERS_PARSER_PARSER_HPP_
#define SRC_NODE_PARSER_SRC_PRD_NODE_PARSER_FLATBUFFERS_PARSER_PARSER_HPP_

#include <string>

#include "ParserFactory.hpp"

namespace prd
{
namespace node_parser
{

class FlatBuffersParser : public INodeParser
{
public:
    FlatBuffersParser() = default;

    ~FlatBuffersParser() noexcept override = default;

    /// @brief Configure the parse context
    /// @param[in] config_path used to get the configure files, must be DIR name not FILENAME
    /// @return NOK if config_path is illegal
    ErrorType init(const std::string &config_path) override;

    /// @brief parse and store data to nodes
    /// @param[out] prd_nodes
    /// @return NOK if error occured
    ErrorType Parse(prd::PrdNodes &prd_nodes) override;
    
private:
    std::string config_dir_;
};

} /* namespace node_parser */
} /* namespace prd */

#endif /* SRC_NODE_PARSER_SRC_PRD_NODE_PARSER_FLATBUFFERS_PARSER_PARSER_HPP_ */
