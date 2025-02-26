/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "IpcHelper.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{
using namespace ::testing;

ACTION_P(SetReturnCode, code)
{
    IPCResponse* rsp = static_cast<IPCResponse*>(arg0);
    IPCResponse newRsp{code};
    *rsp = newRsp;
}

IpcHelper::IpcHelper(CtxID ctxId)
{
    mTargetMem = std::make_shared<CryptoDataType>();

    mMock = new NiceMock<MockConnection>{};

    ON_CALL(*mMock, GetTargetMem).WillByDefault(Return(mTargetMem.get()));
    ON_CALL(*mMock, GetCtxId).WillByDefault(Return(ctxId));
    ON_CALL(*mMock, GetServiceProvider)
        .WillByDefault(Return(crypto_providers::WOLFCRYPT_PROVIDER));

    send_SetDefaults();
    recv_SetDefaults();
}

IpcHelper::~IpcHelper()
{
}

void IpcHelper::Send_SetOnce(bool retval)
{
    EXPECT_CALL(*mMock, Send).WillOnce(Return(retval));
}

void IpcHelper::Recv_SetOnce(bool retval, IPCReturnCode retcode)
{
    EXPECT_CALL(*mMock, Recv(_, _))
        .WillOnce(
            DoAll(SetReturnCode(retcode), SetArgReferee<1>(sizeof(IPCResponse)), Return(retval)));
}

void IpcHelper::Send_ExpectOnceWithReqId(bool retval, ipc::ReqID expectedId)
{
    EXPECT_CALL(
        *mMock,
        Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(Pointee(expectedId))),
             sizeof(ipc::IPCRequest)))
        .WillOnce(Return(retval));
}

void IpcHelper::send_SetDefaults()
{
    ON_CALL(*mMock, Send).WillByDefault(Return(true));
}

void IpcHelper::recv_SetDefaults()
{
    ON_CALL(*mMock, Recv(_, _))
        .WillByDefault(DoAll(SetReturnCode(IPCReturnCode::NO_ERROR),
                             SetArgReferee<1>(sizeof(ipc::IPCResponse)),
                             Return(true)));
}

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara
