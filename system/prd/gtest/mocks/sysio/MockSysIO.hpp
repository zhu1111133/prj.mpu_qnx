#ifndef GTEST_MOCKS_SYSIO_MOCK_SYSIO_HPP_
#define GTEST_MOCKS_SYSIO_MOCK_SYSIO_HPP_

#include <gmock/gmock.h>
#include "ISysIO.hpp"

namespace sysio
{
class MockSysIO : public ISysIO
{
public:
    MOCK_METHOD(bool, SetNextBootchain, (), (override));
    MOCK_METHOD(bool, GetCurrentBootchainID, (BootChainID &bootchain_id), (override));
};
}
#endif

