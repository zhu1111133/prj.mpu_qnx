/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SHM_HPP_
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SHM_HPP_

#include "Acl.hpp"
#include "Syscaller.hpp"
#include "ara/core/array.h"
#include "ara/core/string.h"
#include "ipcConfig.hpp"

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

/// uint64_t max = 18446744073709551615 => 20
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used below - PWI #49860
constexpr size_t kConnectionIdStringMaxLen{20U};

/// SHM filename type. Size calculated based on:
/// sizeof(kCryptoServiceShmPrefix) + kConnectionIdStringMaxLen
/// NULL terminator included by sizeof(kCryptoServiceShmPrefix)
using ShmFilename = core::Array<char, sizeof(kCryptoServiceShmPrefix) + kConnectionIdStringMaxLen>;

struct Shm
{
    void* Addr{nullptr};
    size_t Size{0U};
    ShmFilename Name{};
};

/*
@brief Create shared memory
@param[in] sys: system call interface
@param[in] acl: acl function call interface
@param[in] connectionId: shared memory file ID
@param[in] size: shared memory size
@param[in] newGid: gid of the client
@returns: valid object and true on success, false otherwise
 */
std::pair<Shm, bool> Create(const Syscaller& sys,
                            const Acl& acl,
                            uint64_t connectionId,
                            size_t size,
                            gid_t newGid,
                            uid_t newUid) noexcept;

/*
@brief Destroy shared memory(with unlink of shm)
@param[in] sys: system call interface
@param[in] name: shm object
@returns: true on success, false otherwise
 */
bool Destroy(const Syscaller& sys, Shm& s) noexcept;

/*
@brief Opens existing shared memory
@param[in] sys: system call interface
@param[in] acl: acl function call interface
@param[in] connectionId: shared memory file ID
@param[in] size: shared memory size
@returns: valid object and true on success, false otherwise
*/
std::pair<Shm, bool>
Open(const Syscaller& sys, const Acl& acl, uint64_t connectionId, size_t size) noexcept;

/*
@brief Close shared memory(without unlink)
@param[in] sys: system call interface
@param[in] name: shm object
@returns: true on success, false otherwise
*/
bool Close(const Syscaller& sys, Shm& s) noexcept;

} // namespace shm
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
