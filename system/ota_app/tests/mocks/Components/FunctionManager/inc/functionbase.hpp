#pragma once
#include "mock_core_base.hpp"
namespace bosch { namespace bsw { namespace otaclient {
class FunctionBase {
public:
    virtual ~FunctionBase() = default;
    virtual void start() {}
    virtual void stop() {}
    virtual void Recv() {}
};
}}}