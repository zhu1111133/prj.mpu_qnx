#include "gtest/gtest.h"
#include "message.hpp"

using namespace bosch::bsw::swupdate::com;

TEST(MessageTest, ConstructorStoresFieldsCorrectly)
{
    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    Message msg(info);

    EXPECT_EQ(msg.getMsgType(), MsgType::kPrcReq);
    EXPECT_EQ(msg.getMsgId(), MsgId::kIdTest1);
    EXPECT_FALSE(msg.isError());
    EXPECT_EQ(msg.getErrCode(), ErrorCode::Ok);
}

TEST(MessageTest, SetErrCodeSetsErrorFlag)
{
    MessageInfo info(MsgType::kPrcRes, MsgId::kIdTest2);
    Message msg(info);

    msg.setErrCode(ErrorCode::GeneralReject);
    EXPECT_TRUE(msg.isError());
    EXPECT_EQ(msg.getErrCode(), ErrorCode::GeneralReject);
}
