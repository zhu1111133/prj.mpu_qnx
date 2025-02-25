#ifndef TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_CUSTOMER_HPP
#define TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_CUSTOMER_HPP

#include <gmock/gmock.h>
#include "IEcuModeCustomer.hpp"

namespace stm
{
namespace ecu
{
class MockIEcuModeCustomer : public IEcuModeCustomer
{
public:
    MOCK_METHOD(void, ReceiveIndexedEcuMode, (uint8_t index, SysModeType sys_mode), (override));
    MOCK_METHOD(void, UpdateRunningSocMode, (SysModeType sys_mode), (override));
};
}
}
#endif // TESTS_GTEST_MOCKS_ESM_MOCK_IECU_MODE_CUSTOMER_HPP

