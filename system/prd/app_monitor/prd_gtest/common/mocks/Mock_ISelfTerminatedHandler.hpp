#ifndef _IMOCKISELFTERMINATEDHANDLER_HPP_INCLUDED
#define _IMOCKISELFTERMINATEDHANDLER_HPP_INCLUDED

#include "gmock/gmock.h"
#include "sm/ISelfTerminatedHandler.hpp"

namespace prd
{
namespace testing
{
class Mock_ISelfTerminatedHandler : public ISelfTerminatedHandler {
public:
    MOCK_METHOD1(handle_self_termination,void(AppInstId app_id));
};
}
}

#endif