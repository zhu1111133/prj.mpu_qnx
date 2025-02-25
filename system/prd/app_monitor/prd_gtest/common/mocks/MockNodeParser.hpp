#ifndef _MOCK_NODE_PARSER_HPP
#define _MOCK_NODE_PARSER_HPP

#include "gmock/gmock.h"
#include "ParserFactory.hpp"

namespace prd
{
namespace testing
{

class MockNodeParser : public INodeParser
{
public:
    MOCK_METHOD(ErrorType, init, (const std::string& config_path), (override));
    MOCK_METHOD(ErrorType, Parse, (PrdNodes& prd_nodes), (override));
};

}
}

#endif
