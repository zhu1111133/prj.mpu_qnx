#pragma once
namespace bosch { namespace bsw { namespace otaclient {
class FunctionBase {
public:
    virtual ~FunctionBase() = default;
    virtual void start() {}
    virtual void stop()  {}
    virtual void Recv()  {}
};
}}}