// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <gmock/gmock.h>
#include "grantParserPIPC.hpp"

class MockGrantParserPIPC
{
public:
    static MockGrantParserPIPC *MockGrantParserPIPCPtr;
    MockGrantParserPIPC()
    {
        MockGrantParserPIPCPtr = this;
    }
    ~MockGrantParserPIPC()
    {
        MockGrantParserPIPCPtr = nullptr;
    }

    MOCK_METHOD1(parse, bool(const IAMFlatBuffer::IAMEcuCfg *));
};