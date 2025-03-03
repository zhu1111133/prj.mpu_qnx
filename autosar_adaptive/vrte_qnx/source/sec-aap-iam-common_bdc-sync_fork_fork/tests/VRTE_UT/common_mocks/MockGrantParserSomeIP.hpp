#include <gmock/gmock.h>

#include "grantParserSomeIP.hpp"

class MockGrantParserSomeIP : public ara::iam::config::IGrantParser
{
public:
    static MockGrantParserSomeIP *MockGrantParserSomeIPPtr;
    MockGrantParserSomeIP()
    {
        MockGrantParserSomeIPPtr = this;
    }
    ~MockGrantParserSomeIP()
    {
        MockGrantParserSomeIPPtr = nullptr;
    }

    MOCK_METHOD1(parse, bool(const IAMFlatBuffer::IAMEcuCfg *));
};