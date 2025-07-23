#ifndef DAEMON_MOCKS_MOCKCSTDLIB_HPP
#define DAEMON_MOCKS_MOCKCSTDLIB_HPP

#include <gmock/gmock.h>

class MockCstdlib
{
public:
    MOCK_METHOD(void, Free, (void* ptr), ());
};

#endif
