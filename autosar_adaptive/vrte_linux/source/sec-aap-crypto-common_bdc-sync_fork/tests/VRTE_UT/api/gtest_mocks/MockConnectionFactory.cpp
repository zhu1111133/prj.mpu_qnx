#include "CryptoLog.hpp"
#include "IpcConnectionHelper.hpp"
#include "IpcHelper.hpp"

namespace ara
{
namespace crypto
{

ipc::CryptoDataType ipc::ut::ipcConnectionFactoryTargetMem = {};

ACTION_P(SetReturnCode, code)
{
    ipc::IPCResponse* rsp = static_cast<ipc::IPCResponse*>(arg0);
    ipc::IPCResponse newRsp{code};
    *rsp = newRsp;
}

// extern variable declared in IpcHelper.hpp
bool ipc::ut::ipcConnectionFactoryWillReturnNull = false;

// extern variable declared in IpcHelper.hpp
bool ipc::ut::ipcConnectionFactorySendWillFail = false;

ipc::Connection::Uptr
NewIpcConnection(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId)

{
    if (ipc::ut::ipcConnectionFactoryWillReturnNull)
        return nullptr;

    auto ptr = new NiceMock<ipc::ut::MockConnection>{};

    ON_CALL(*ptr, Send).WillByDefault(Invoke([](const void* buf, size_t bufSize) -> bool {
        if (ipc::ut::ipcConnectionFactorySendWillFail)
            return false;
        return true;
    }));

    ON_CALL(*ptr, Recv(_, _))
        .WillByDefault(DoAll(SetReturnCode(ipc::IPCReturnCode::NO_ERROR),
                             SetArgReferee<1>(sizeof(ipc::IPCResponse)),
                             Return(true)));

    ON_CALL(*ptr, GetTargetMem).WillByDefault(Return(&ipc::ut::ipcConnectionFactoryTargetMem));

    return ipc::Connection::Uptr{ptr};
}

} // namespace crypto
} // namespace ara
