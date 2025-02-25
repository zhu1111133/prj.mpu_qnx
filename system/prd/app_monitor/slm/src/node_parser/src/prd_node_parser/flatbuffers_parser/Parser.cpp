#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "flatbuffers_parser/Parser.hpp"
#include "FlatbuffersParserHelper.hpp"

namespace prd
{
namespace node_parser
{

INodeParser::ErrorType FlatBuffersParser::init(const std::string &config_path)
{
    struct stat path_stat;
    const bool path_exist = (stat(config_path.c_str(), &path_stat) == 0);
    if (not path_exist) {
        return ErrorType::PATH_NOT_EXIST;
    }

    if ((path_stat.st_mode & S_IFMT) != S_IFDIR) {
        return ErrorType::PATH_NOT_DIRECTORY;
    }

    config_dir_ = config_path;

    return ErrorType::OK;
}

INodeParser::ErrorType FlatBuffersParser::Parse(prd::PrdNodes &prd_nodes)
{
    fbs::FlatbuffersParserHelper<fbs::FlatbuffersParser> flat_parser(config_dir_, prd_nodes);
    return flat_parser.parse() == true ? ErrorType::OK : ErrorType::PARSE_FAILED;
}

} /* namespace node_parser */

// static
INodeParser* NodeParserFactory::Create()
{
    return new node_parser::FlatBuffersParser();
}

} /* namespace prd */

