#ifndef _IMOCKIPRDNODERHANDLER_HPP_INCLUDED
#define _IMOCKIPRDNODERHANDLER_HPP_INCLUDED

#include "gmock/gmock.h"
#include "PrdNodeHandler.hpp"

namespace prd
{
namespace testing
{
class MockPrdNodeHandler : public xml::PrdNodeHandler
{
public:
    MOCK_METHOD2(createNode, bool(const std::string &filename, const std::string &component_name));
    MOCK_METHOD1(buildNode, bool(void *children));
    MOCK_METHOD0(finishNode, bool());
};
}
}

#endif