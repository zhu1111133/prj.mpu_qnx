#ifndef COMMON_MOCKS_MOCK_FLATBUFFERS_PARSER_HPP_
#define COMMON_MOCKS_MOCK_FLATBUFFERS_PARSER_HPP_

#include <string>
#include <memory>
#include <vector>
#include "gmock/gmock.h"

namespace prd
{
namespace testing
{
class MockFlatbuffersParser
{
public:
    MockFlatbuffersParser(const std::string &dir) {}
    MOCK_METHOD(std::unique_ptr<char[]>, load, (const std::string&));
    MOCK_METHOD(void, get_config_files, (std::vector<std::string>&));
};

}
}

#endif /* COMMON_MOCKS_MOCK_FLATBUFFERS_PARSER_HPP_ */
