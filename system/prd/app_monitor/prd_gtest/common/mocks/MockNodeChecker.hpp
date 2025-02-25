#ifndef _MOCK_NODE_CHECKER_HPP
#define _MOCK_NODE_CHECKER_HPP

#include "gmock/gmock.h"

#include "INodeChecker.hpp"

namespace prd
{
namespace testing
{

class MockNodeChecker : public INodeChecker
{
public:
    MOCK_METHOD(bool, SanityCheck, (const PrdNodes& nodes), (override));
};

}
}

#endif /* _MOCK_NODE_CHECKER_HPP */
