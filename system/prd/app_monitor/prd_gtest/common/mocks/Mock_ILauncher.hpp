#ifndef MOCK_ILAUNCHER_HPP_
#define MOCK_ILAUNCHER_HPP_


#include "lr/ILauncher.hpp"
#include "gmock/gmock.h"

namespace prd {

namespace testing {

class Mock_ILauncher : public ILauncher
{
public:
    MOCK_METHOD(void, cancel_pending_apps, (const AppInstIds &extra_appids), (override));
    MOCK_METHOD(void, remove_from_launcher, (AppInstId app_id), (override));
    MOCK_METHOD(void, restart_apps, (AppInstId app_id), (override));
};


}  // namespace testing

}  // namespace prd


#endif // MOCK_ILAUNCHER_HPP_
