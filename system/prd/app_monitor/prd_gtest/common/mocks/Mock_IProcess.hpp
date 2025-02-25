#ifndef TEST_COMPONENT_PRD_MOCKS_MOCK_IPROCESS_HPP_
#define TEST_COMPONENT_PRD_MOCKS_MOCK_IPROCESS_HPP_

#include "gmock/gmock.h"

#include "apl/IProcess.hpp"

namespace prd {
namespace testing {

class Mock_IProcess: public apl::IProcess {
public:
    MOCK_METHOD1(running,     void (AppInstId app_id));
    MOCK_METHOD1(terminating, void (AppInstId app_id));
    MOCK_METHOD2(terminated,  void (AppInstId app_id, AppTermState status));
};

}}

#endif
