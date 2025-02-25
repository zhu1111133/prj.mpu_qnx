#ifndef _IMOCKIPIDTRACER_HPP_INCLUDED
#define _IMOCKIPIDTRACER_HPP_INCLUDED

#include "gmock/gmock.h"
#include "apl/IPidTracer.hpp"

namespace prd
{
namespace testing
{
class Mock_IPidTracer : public apl::IPidTracer
{
public:
    MOCK_METHOD1(set_running, void(AppInstId app_id));
    MOCK_METHOD1(set_terminated, void(AppInstId app_id));
};
}
}

#endif