#ifndef _MOCK_APP_INSTANCE_LAUNCHER_NOTIFICATOR_HPP
#define _MOCK_APP_INSTANCE_LAUNCHER_NOTIFICATOR_HPP

#include "gmock/gmock.h"

#include "apl/IAppInstanceLauncherNotificator.hpp"

namespace prd
{
namespace testing
{

class MockAppInstanceLauncherNotificator : public IAppInstanceLauncherNotificator
{
public:
    MOCK_METHOD2(app_status_changed, void(AppInstId app_id, AppInstStatus app_status));
};

}
}

#endif /* _MOCK_APP_INSTANCE_LAUNCHER_NOTIFICATOR_HPP */
