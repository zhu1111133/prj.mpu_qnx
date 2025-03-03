/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include <sys/mman.h>

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "MockAcl.hpp"

#ifdef QNX
    #include "MockSyscallerQnx.hpp"
    #include "uds_shm/qnx/ListenerImpl.hpp"
#else
    #include "MockSyscallerLinux.hpp"
    #include "uds_shm/linux/ListenerImpl.hpp"
#endif

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace sct
{

using namespace ::testing;

namespace
{

class Server
{
public:
    Server(InitHandler initHandler,
           ConnectionHandler connHandler,
           std::function<void(udsshm::ut::MockSyscaller&)> sysSetup):
        mListener{mSys,mAcl}
    {
        sysSetup(mSys);

        LOG_INFO << "listen";

        LOG_INFO << "listener init";
        if (!mListener.Init())
        {
            LOG_ERROR << "listener init failed";
            return;
        }

        LOG_INFO << "listener start";
        mListener.Start(initHandler, connHandler);

        // wait for it to start
        std::this_thread::sleep_for(std::chrono::milliseconds{200});
        LOG_INFO << "listener started";
    }

    ~Server()
    {
        LOG_INFO << "listener stop";
        mListener.Stop();
        LOG_INFO << "listener stopped";
    }

    NiceMock<udsshm::ut::MockSyscaller> mSys;
    NiceMock<udsshm::ut::MockAcl> mAcl;
    udsshm::ListenerImpl mListener;
};

auto HappyInitHandler(const Connection& conn) -> CryptoErrc
{
    return CryptoErrc::kNoError;
}

auto BasicConnHandler(Connection::Uptr conn)
{
    LOG_INFO << "BasicConnHandler start";
    while (true)
    {
        IPCRequest req;
        size_t reqSize = sizeof(req);
        if (!conn->Recv(&req, reqSize))
        {
            break;
        }

        IPCResponse rsp{IPCReturnCode::NO_ERROR};
        conn->Send(&rsp, sizeof(rsp));
    }
    LOG_INFO << "BasicConnHandler stop";
}

auto SysSetupForInit(udsshm::ut::MockSyscaller& sys)
{
    ON_CALL(sys, name_attach)
        .WillByDefault(Invoke([](dispatch_t* dpp, const char* path, unsigned flags) {
            return ::name_attach(dpp, path, flags);
        }));

    ON_CALL(sys, name_detach).WillByDefault(Invoke([](name_attach_t* attach, unsigned flags) {
        return ::name_detach(attach, flags);
    }));

    ON_CALL(sys, ConnectAttach)
        .WillByDefault(Invoke([](uint32_t nd, pid_t pid, int chid, unsigned index, int flags) {
            return ::ConnectAttach(nd, pid, chid, index, flags);
        }));

    ON_CALL(sys, ConnectDetach).WillByDefault(Invoke([](int coid) {
        return ::ConnectDetach(coid);
    }));
}

auto SysSetupForAccept(udsshm::ut::MockSyscaller& sys)
{
    SysSetupForInit(sys);

    ON_CALL(sys, MsgReceive)
        .WillByDefault(Invoke([](int chid, void* msg, size_t bytes, struct _msg_info* info) {
            return ::MsgReceive(chid, msg, bytes, info);
        }));

    ON_CALL(sys, MsgError).WillByDefault(Invoke([](int rcvid, int error) {
        return ::MsgError(rcvid, error);
    }));

    ON_CALL(sys, MsgReply)
        .WillByDefault(Invoke([](int rcvid, long status, const void* msg, size_t bytes) {
            return ::MsgReply(rcvid, status, msg, bytes);
        }));

    ON_CALL(sys, ChannelCreate).WillByDefault(Invoke([](unsigned flags) {
        return ::ChannelCreate(flags);
    }));

    ON_CALL(sys, ChannelDestroy).WillByDefault(Invoke([](int chid) {
        return ::ChannelDestroy(chid);
    }));
}

} // namespace

TEST(IpcUdsShmFailureSCT, ErrorDuringInit)
{
    const auto sysSetup = [](udsshm::ut::MockSyscaller& sys) {
        ON_CALL(sys, name_attach).WillByDefault(Return(nullptr));
    };

    Server s{HappyInitHandler, BasicConnHandler, sysSetup};

    const auto c = ipc::Connect(CtxID::CryptoProvider, crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_FALSE(c);
}

TEST(IpcUdsShmFailureSCT, ErrorDuringHandleConnection_ShmCreateFails)
{
    const auto sysSetup = [](udsshm::ut::MockSyscaller& sys) {
        SysSetupForAccept(sys);

        EXPECT_CALL(sys, ShmOpen).WillOnce(Return(-1));
    };

    Server s{HappyInitHandler, BasicConnHandler, sysSetup};

    const auto c = ipc::Connect(CtxID::CryptoProvider, crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_FALSE(c);
}

} // namespace sct
} // namespace ipc
} // namespace crypto
} // namespace ara
