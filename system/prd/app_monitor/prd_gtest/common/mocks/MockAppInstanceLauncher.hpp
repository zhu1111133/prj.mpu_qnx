#ifndef _MOCK_APP_INSTANCE_LAUNCHER_HPP
#define _MOCK_APP_INSTANCE_LAUNCHER_HPP

#include "gmock/gmock.h"

#include "apl/IAppInstanceLauncher.hpp"
#include "apl/Operation.hpp"
#include "apl/IExecutor.hpp"

#include "utils/ITimeoutServer.hpp"

namespace prd
{
namespace testing
{

class MockAppInstanceLauncher : public IAppInstanceLauncher
{
public:
    MOCK_METHOD(void, truly_terminate_with_error, (AppInstId app_id), (override));
    MOCK_METHOD(apl::Operation*, get_operation, (AppInstId app_id), (override));
    MOCK_METHOD(apl::ApplicationInstance*, get_instance, (AppInstId app_id), (override));
    MOCK_METHOD(utils::ITimeoutServer&, get_tm_server, (), (const, override));
    MOCK_METHOD(apl::IExecutor&, get_executor, (), (const, override));
    MOCK_METHOD(void, start_app, (AppInstId app_id), (override));
    MOCK_METHOD(void, stop_app, (AppInstId app_id), (override));
};

}
}

#endif /* _MOCK_APP_INSTANCE_LAUNCHER_HPP */
