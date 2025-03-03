#ifndef MOCKS_PM_MOCK_ISHUTDOWN_STATE_RECEIVER_HPP
#define MOCKS_PM_MOCK_ISHUTDOWN_STATE_RECEIVER_HPP

#include <gmock/gmock.h>
#include "pm/IShutdownStateReceiver.hpp"

namespace stm
{
namespace pm
{

class MockIShutdownStateReceiver
    : public IShutdownSignalReceiver
    , public IAppShutdownStateReceiver
    , public IBSWShutdownStateReceiver
    , public IMachineFgShutdownStateReceiver
{
public:
    MOCK_METHOD(void, ShutdownSignalReceived, (), (override));
    MOCK_METHOD(void, AppShutdownPhaseFinished, (), (override));
    MOCK_METHOD(void, BSWShutdownPhaseFinished, (), (override));
    MOCK_METHOD(void, MachineFgShutdownPhaseFinished, (), (override));
};
}
}

#endif // MOCKS_PM_MOCK_ISHUTDOWN_STATE_RECEIVER_HPP

