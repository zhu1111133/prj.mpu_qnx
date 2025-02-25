#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "CEsm.h"

class CEsmMock: public CEsm
{
public:
    MOCK_METHOD0(init, bool());
    MOCK_METHOD0(EsmExit, void());
};
