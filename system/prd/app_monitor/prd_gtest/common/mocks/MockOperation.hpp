#ifndef _MOCK_OPERATION_HPP
#define _MOCK_OPERATION_HPP

#include "gmock/gmock.h"

#include "apl/IOperation.hpp"

namespace prd
{
namespace utils
{
class ITimeoutServer;
class ITimeoutNotificator;
}
namespace testing
{

class MockOperation : public apl::IOperation
{
public:
    MOCK_CONST_METHOD0(get, IOperation::Type());
    MOCK_METHOD1(initialize, bool(utils::ITimeoutServer& timeout_server));
    MOCK_METHOD(void, initiate, (const IOperation::Type operation_type), (override));
    MOCK_METHOD3(start_timeout, bool(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, apl::ApplicationInstance* app_inst));
    MOCK_METHOD(void, complete, (AppInstId app_id, AppInstStatus status), (override));
    MOCK_METHOD(bool, cancel_timeout_if_needed, (), (override));
    MOCK_METHOD0(timeout_expired, void());
    MOCK_METHOD1(set_report_flag, void(bool is_report));
};

}
}

#endif /* _MOCK_OPERATION_HPP */
