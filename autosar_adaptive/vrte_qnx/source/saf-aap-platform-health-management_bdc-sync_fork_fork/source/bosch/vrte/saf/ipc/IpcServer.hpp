//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// @copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================
#ifndef IPC_SERVER_HPP_INCLUDED
#define IPC_SERVER_HPP_INCLUDED

#include <sys/stat.h>

#include <memory>

#include "ara/core/string.h"
#include "bosch/vrte/saf/ipc/IpcBase.hpp"
#include "pipc_sa/pimp/Socket.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ipc
{

/// @brief Abstraction for a server to open a new IPC channel that clients can connect to
/// Provides interface to read and write to the IPC channel.
/// Note that only POD types are supported as payload, e.g. primitive types or struct containing primitive types.
/// @tparam Payload The type of payload to send via IPC
/// @tparam MaxNumberElements The maximum number of elements that can be stored at once in IPC channel.
/// Valid interval is [4, 32768]. Only numbers divisible by 2 are valid.
/// @tparam Socket The socket type (default: pipc socket, templated for dependency injection)
template <class Payload, std::uint16_t MaxNumberElements,
          class Socket = pipc_sa::pimp::Socket<sizeof(Payload), MaxNumberElements>>
// coverity[autosar_cpp14_a12_1_6_violation:FALSE] Base class constructor is used
class IpcServer final : public IpcBase<Payload, MaxNumberElements, Socket>
{
    /// @brief Take over definitions from base class
    using Base = IpcBase<Payload, MaxNumberElements, Socket>;
    /// @brief Take over definitions from base class
    using Base::socket;
    /// @brief Take over definitions from base class
    using Base::isInitialized;
    /// @brief Permission bits for read/write permission by owner
    /// Octal representation is 0600
    static constexpr mode_t kOwnerReadWrite = 384U;

public:
    /// @brief Make base class enum accessible
    using typename Base::EIpcPeekResult;

    /// @brief Default Constructor
    /// @throws std::bad_alloc in case of insufficient heap and usage of default socket argument
    explicit IpcServer(std::unique_ptr<Socket> f_socket = std::make_unique<Socket>()) noexcept(false) :
        Base(std::move(f_socket))
    {
    }

    /// @brief Default destructor
    ~IpcServer() noexcept(true) override = default;
    /// @brief Default move constructor
    IpcServer(IpcServer&&) noexcept(true) = default;
    /// @brief Default move assignment
    /* RULECHECKER_comment(0,3, check_inherited_member_function_hidden, "Move assignment operator shall be\
     defined due to rule of five", false) */
    IpcServer& operator=(IpcServer&& rhs) noexcept(true)
    {
        Base::operator=(std::move(rhs));
        return *this;
    }
    /// @brief Deleted copy constructor
    IpcServer(const IpcServer&) = delete;
    /// @brief Deleted copy assignment
    IpcServer& operator=(const IpcServer&) = delete;

    /// @brief Create ipc channel (i.e. shared memory)
    /// If a shared memory file with the same name already exists,
    /// initialization fails.
    /// @param [in] f_ipcName_r The name of the ipc channel
    /// @param [in] f_mode The permission bits of the ipc channel
    /// @return True if initialization of ipc channel successful, else false
    bool init(const ara::core::String& f_ipcName_r, mode_t f_mode = kOwnerReadWrite) noexcept(false)
    {
        // pipc is not aborting if shmem files already exist
        // need to perform this check explicitly beforehand
        if (exists(f_ipcName_r, f_mode))
        {
            return false;
        }

        isInitialized = socket->create(f_ipcName_r.c_str(), f_mode) == pipc_sa::ReturnCode::kOk;
        return isInitialized;
    }

    /// @brief Set access rights for the ipc channel
    /// @details The owner (caller of this function) will receive rw- permissions
    /// @param f_uid    User id which will receive read and write access to the ipc channel
    /// @return True if setting access rights was successful, else false
    /// @warning Not yet implemented, only introduced for Architecture will always return false
    bool setAccessRights(uid_t f_uid) noexcept(false)
    {
        static_cast<void>(f_uid);
        return false;
    }

private:
    /// @brief Check if a shared memory file with given path already exists
    /// @param [in] f_name The name of shared memory file
    /// @param [in] f_mode The permission bits of shared memory file
    /// @return True if shmem file already exists, else false
    static bool exists(const ara::core::String& f_name, mode_t f_mode) noexcept(false)
    {
        // Try opening the shmem without creating it to check if shmem files already exist
        const ara::core::String name{"/" + f_name};
        return shm_open(name.c_str(), O_RDONLY, f_mode) != -1;
    }
};

}  // namespace ipc
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif