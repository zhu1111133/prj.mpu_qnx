#ifndef __MOCK_PIPE_H__
#define __MOCK_PIPE_H__

#include "include_MockDelegatee.h"
#include <gmock/gmock.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

class MockPipe : public MockDelegatee<MockPipe>
{
public:
    static inline const char* GetMockName()
    {
        return "MockPipe";
    }
    static MockPipe& GetDelegatee()
    {
        return MockDelegatee<MockPipe>::GetDelegatee();
    }
    MOCK_METHOD(FILE*, popen, (const char*, const char*));
    MOCK_METHOD(int, pclose, (FILE*));
    MOCK_METHOD(char*, fgets, ((char*), int, FILE*));
    MOCK_METHOD(int, kill, (pid_t,int));
    MOCK_METHOD(int, system, (const char *));
};
#endif // __MOCK_PIPE_H__