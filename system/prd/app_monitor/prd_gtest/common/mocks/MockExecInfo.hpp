#ifndef COMMON_MOCKS_MOCK_EXEC_INFO_HPP_
#define COMMON_MOCKS_MOCK_EXEC_INFO_HPP_

#include "gmock/gmock.h"

#include "pm_base/ExecInfo.hpp"

namespace prd
{
namespace testing
{
class MockExecInfo : public pm::ExecInfo
{
public:
    MOCK_METHOD(bool, init, (const node_parser::Nodes&), (override));
    MOCK_METHOD(AppInstId, get_appid, (const pid_t), (override));
    MOCK_METHOD(pid_t, get_pid, (AppInstId), (override));
    MOCK_METHOD(bool, set_pid, (AppInstId, const pid_t), (override));
    MOCK_METHOD(bool, reset_pid, (AppInstId), (override));
};

}
}

#endif /* COMMON_MOCKS_MOCK_EXEC_INFO_HPP_ */
