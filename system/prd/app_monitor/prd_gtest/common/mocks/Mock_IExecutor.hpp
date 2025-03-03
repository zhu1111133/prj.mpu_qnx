#ifndef _MOCK_IEXECUTOR_HPP_INCLUDED
#define _MOCK_IEXECUTOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/AppInstId.hpp"
#include "apl/IExecutor.hpp"

namespace prd
{
namespace testing
{

class Mock_IExecutor : public apl::IExecutor
{
public:
    MOCK_METHOD2(spawn, bool(AppInstId app_id, bool is_report));
    MOCK_METHOD1(terminate, bool(AppInstId app_id));
    MOCK_METHOD1(terminate_forced, bool(AppInstId app_id));
    MOCK_METHOD2(register_pid_for_self_app, bool(AppInstId app_id, pid_t pid));
};

}
}

#endif
