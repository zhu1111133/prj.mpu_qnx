#pragma once
#include "mock_core_base.hpp"

namespace bosch { namespace bsw { namespace otaclient {

class StateMachine {
public:
    void start() {}
    int  currentState() const { return 0; }
};

}}} // namespaces