#ifndef _MOCKS_MOCK_APPLICATION_INSTANCE_HPP
#define _MOCKS_MOCK_APPLICATION_INSTANCE_HPP

#include "gmock/gmock.h"
#include "sm/ISelfTerminatedHandler.hpp"
#include "apl/IApplicationInstance.hpp"
#include "apl/IOperation.hpp"

namespace prd
{
namespace testing
{

class MockApplicationInstance : public apl::IApplicationInstance
{
public:
    MOCK_METHOD(bool, initiate_start, (apl::IOperation& operation), (override));
    MOCK_METHOD(bool, initiate_stop, (apl::IOperation& operation), (override));
};
}
}

#endif /* _MOCKS_MOCK_APPLICATION_INSTANCE_HPP */
