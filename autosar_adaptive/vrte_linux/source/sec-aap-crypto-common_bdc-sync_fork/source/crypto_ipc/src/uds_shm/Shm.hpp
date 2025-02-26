#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SHM_HPP_
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SHM_HPP_

#include <string>

#include "Syscaller.hpp"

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

struct Shm
{
    void* Addr{nullptr};
    size_t Size{0U};
    std::string Name{""};
};

/*
@brief Create shared memory
@param[in] sys: system call interface
@param[in] name: shared memory file name
@param[in] size: shared memory size
@param[in] newGid: gid of the client
@returns: valid object and true on success, false otherwise
 */
std::pair<Shm, bool>
Create(const Syscaller& sys, const std::string& name, size_t size, gid_t newGid) noexcept;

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
@param[in] name: shared memory file name
@param[in] size: shared memory size
@returns: valid object and true on success, false otherwise
*/
std::pair<Shm, bool> Open(const Syscaller& sys, const std::string& name, size_t size) noexcept;

/*
@brief Close shared memory(without unlink)
@param[in] sys: system call interface
@param[in] name: shm object
@returns: true on success, false otherwise
*/
bool Close(const Syscaller& sys, Shm& s) noexcept;

/*
@brief Create shm file name using common prefix and given connection ID
@param[in] connectionId: id of the IPC connection
@returns: filename as string
*/
std::string CreateShmFilename(uint64_t connectionId) noexcept;

} // namespace shm
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
