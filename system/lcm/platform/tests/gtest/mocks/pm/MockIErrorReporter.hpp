#ifndef TESTS_GTEST_MOCKS_PM_MOCK_IERROR_REPORTER_HPP
#define TESTS_GTEST_MOCKS_PM_MOCK_IERROR_REPORTER_HPP

#include <gmock/gmock.h>
#include "pm/IErrorReporter.hpp"

namespace stm
{
namespace pm
{

class MockIErrorReporter : public IErrorReporter
{
public:
    MOCK_METHOD(void, Report, (ReportId report_id, evt::SupervisionType type), (override));
};

class TestIErrorReporter : public IErrorReporter
{
public:
    TestIErrorReporter()
    {

    }

    virtual ~TestIErrorReporter()
    {

    }

    void Report(ReportId report_id, evt::SupervisionType type)
    {

    }

};

}
}

#endif // TESTS_GTEST_MOCKS_PM_MOCK_IERROR_REPORTER_HPP

