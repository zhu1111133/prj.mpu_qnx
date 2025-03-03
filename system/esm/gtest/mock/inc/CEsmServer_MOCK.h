#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "ICEsmUrIPC.h"

//using namespace std;

class CEsmServerMock: public ICEsmServer
{
public:
    MOCK_METHOD2(onRegister, void(void *, uint8_t));
    MOCK_METHOD2(reply, void(uint16_t, void*));  
};
