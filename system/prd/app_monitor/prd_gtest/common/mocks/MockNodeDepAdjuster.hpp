#ifndef _MOCK_NODE_DEP_ADJUSTER_HPP
#define _MOCK_NODE_DEP_ADJUSTER_HPP

#include "gmock/gmock.h"

#include "INodeDepAdjuster.hpp"

namespace prd
{
namespace testing
{

class MockNodeDepAdjuster : public INodeDepAdjuster
{
public:
    MOCK_METHOD(void, Adjust, (PrdNodes& nodes), (override));
};

}
}

#endif /* _MOCK_NODE_DEP_ADJUSTER_HPP */
