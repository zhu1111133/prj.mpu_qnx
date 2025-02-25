#ifndef COMMON_MOCKS_MOCK_SHUTDOWN_PREPARE_LISTENER_HPP_
#define COMMON_MOCKS_MOCK_SHUTDOWN_PREPARE_LISTENER_HPP_

#include "gmock/gmock.h"

#include "signal_client/IShutdownPrepareListener.hpp"

namespace prd
{
namespace testing
{

class MockShutdownPrepareListener : public IShutdownPrepareListener {
public:
    MOCK_METHOD(void, Register, (IShutdownPrepareNotifier&), (override));
    MOCK_METHOD(void, UnRegister, (), (override));
};

}
}

#endif /* COMMON_MOCKS_MOCK_SHUTDOWN_PREPARE_LISTENER_HPP_ */