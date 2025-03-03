#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "ICEsmUrIPC.h"

class CEsmServerMock: public ICEsmServer
{
public:
    MOCK_METHOD2(onRegister, void(void*, uint8_t));
    MOCK_METHOD2(reply, void(uint16_t, void*));
};


    //virtual void replyUrProgress(uint16_t progress, UrRespCode status) = 0;
