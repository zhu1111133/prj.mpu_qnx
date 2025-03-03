#ifndef UT_IPC_UDSSHM_CONNECTION_UT_MOCKS_MOCKSHM_HPP
#define UT_IPC_UDSSHM_CONNECTION_UT_MOCKS_MOCKSHM_HPP

#include <gmock/gmock.h>

#include "IpcCommonTypes.hpp"
#include "Shm.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace shm
{
namespace ut
{

using namespace ::testing;

class MockShm
{
public:
    static MockShm* mPtr;

    Shm shm{
        .Addr = nullptr,
        .Size = sizeof(CryptoDataType),
        .Name = "dummy",
    };

    std::unique_ptr<CryptoDataType> addr;

    MockShm()
    {
        addr = std::make_unique<CryptoDataType>();
        shm.Addr = addr.get();

        mPtr = this;

        ON_CALL(*this, Create).WillByDefault(Return(std::pair<udsshm::shm::Shm, bool>{shm, true}));
        ON_CALL(*this, Open).WillByDefault(Return(std::pair<udsshm::shm::Shm, bool>{shm, true}));
        ON_CALL(*this, Close).WillByDefault(Return(true));
        ON_CALL(*this, Destroy).WillByDefault(Return(true));
    }

    MOCK_METHOD((std::pair<udsshm::shm::Shm, bool>),
                Create,
                (const Syscaller& sys, const std::string& name, size_t size, gid_t newGid),
                (noexcept));

    MOCK_METHOD(bool, Destroy, (const Syscaller& sys, Shm& s), (noexcept));

    MOCK_METHOD((std::pair<udsshm::shm::Shm, bool>),
                Open,
                (const Syscaller& sys, const std::string& name, size_t size),
                (noexcept));

    MOCK_METHOD(bool, Close, (const Syscaller& sys, Shm& s), (noexcept));

    MOCK_METHOD(std::string, CreateShmFilename, (uint64_t connectionId), (noexcept));
};

} // namespace ut
} // namespace shm
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
