#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_IPCHELPER_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_IPCHELPER_HPP_

#include "IpcCommonTypes.hpp"
#include "MockConnection.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{
class IpcHelper
{
public:
    std::shared_ptr<CryptoDataType> mTargetMem; // use this to set returned shm values

    NiceMock<MockConnection>* mMock;

    IpcHelper(CtxID ctxId);
    ~IpcHelper();

    void Send_SetOnce(bool retval);
    void Recv_SetOnce(bool retval, IPCReturnCode retcode);

    void Send_ExpectOnceWithReqId(bool retval, ipc::ReqID expectedId);

private:
    void send_SetDefaults();
    void recv_SetDefaults();
};

extern bool ipcConnectionFactoryWillReturnNull;

// Declare an object of this type to make ipc::Connect return nullptr
struct IpcConnectionFactoryWillReturnNull
{
    IpcConnectionFactoryWillReturnNull()
    {
        ipcConnectionFactoryWillReturnNull = true;
    }
    ~IpcConnectionFactoryWillReturnNull()
    {
        ipcConnectionFactoryWillReturnNull = false;
    }
};

extern bool ipcConnectionFactorySendWillFail;

// Declare an object of this type to make the ipc::Connection returned by ipc::Connect() return
// false when Send() is called on it
struct IpcConnectionFactorySendWillFail
{
    IpcConnectionFactorySendWillFail()
    {
        ipcConnectionFactorySendWillFail = true;
    }
    ~IpcConnectionFactorySendWillFail()
    {
        ipcConnectionFactorySendWillFail = false;
    }
};

// Use this to access the target memory of the ipc::Connection returned by ipc::Connect()
extern ipc::CryptoDataType ipcConnectionFactoryTargetMem;

// Declare an object of this type to make the ipc::Connection returned
struct IpcConnectionFactoryTargetMemErrorCode
{
    IpcConnectionFactoryTargetMemErrorCode(CryptoErrc err)
    {
        ipcConnectionFactoryTargetMem.ErrorCode = err;
    }
    ~IpcConnectionFactoryTargetMemErrorCode()
    {
        ipcConnectionFactoryTargetMem.ErrorCode = CryptoErrc::kNoError;
    }
};

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
