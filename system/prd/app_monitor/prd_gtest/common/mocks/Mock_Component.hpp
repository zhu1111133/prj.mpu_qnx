#ifndef _IMOCKCOMPONENT_HPP_INCLUDED
#define _IMOCKCOMPONENT_HPP_INCLUDED

#include "gmock/gmock.h"
#include "sm/Component.hpp"

namespace prd
{
namespace testing
{
class Mock_Component : public sm::Component{
public:
    MOCK_METHOD1(do_handle_crashed,void(sm::PidTracer &tracer));
    MOCK_METHOD0(mark_unmonitored,void());
    MOCK_METHOD1(handle_implicated_process_crashed,bool(sm::PidTracer &tracer));
    MOCK_METHOD0(is_self,bool());
};
}
}

#endif