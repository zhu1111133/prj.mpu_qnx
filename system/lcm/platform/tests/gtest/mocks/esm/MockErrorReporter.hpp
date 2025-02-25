#ifndef TESTS_GTEST_MOCKS_ESM_MOCK_ERROR_REPORTER_HPP
#define TESTS_GTEST_MOCKS_ESM_MOCK_ERROR_REPORTER_HPP

#include <gmock/gmock.h>
#include "esm/ErrorReporter.hpp"

namespace stm
{
namespace ecu
{
class MockErrorReporter : public ErrorReporter
{
public:
    MOCK_METHOD(void, Init, (), (override));
    MOCK_METHOD(void, reportEcuModeSyncSuccess, (), (override));
    MOCK_METHOD(void, reportEcuModeMatched, (), (override));
    MOCK_METHOD(void, reportEcuModeNotMatched, (), (override));
    MOCK_METHOD(void, reportEcuModeSyncFailed, (), (override));
};
}
}
#endif // TESTS_GTEST_MOCKS_ESM_MOCK_ERROR_REPORTER_HPP

