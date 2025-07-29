#ifndef TESTS_UT_DAEMON_EXE_MOCKLISTENER_HPP
#define TESTS_UT_DAEMON_EXE_MOCKLISTENER_HPP

#include "gmock/gmock.h"

#include "Listener.hpp"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{

class MockListener : public Listener
{
public:
    MOCK_METHOD(void, Start, (const InitHandler&, const ConnectionHandler& handler), (override));
    MOCK_METHOD(void, Stop, (), (override));
};

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
