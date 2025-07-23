/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_IPC_SRC_UDSSHM_QNX_MESSAGE_HPP
#define CRYPTO_IPC_SRC_UDSSHM_QNX_MESSAGE_HPP

#include <sys/neutrino.h>

#include <utility>

#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

enum class MessageType : uint8_t
{
    kUndefined,

    // handshake message between client and server
    kHandshake,

    // sent by server connection to listener thread
    kConnClosed,
};

/// @brief Definition of a message for QNX message passing.
///
/// @remark
/// A message sent via QNX always incorporates the pulse
/// information at the beginning, even if it's not used.
template<typename T>
struct Message
{
    /// @brief Constructor with forwarding arguments to the payload.
    template<typename... Args>
    inline Message(Args&&... args): pulse{}, payload(std::forward<Args>(args)...)
    {
    }

    /// @brief QNX pulse information.
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    struct _pulse pulse;

    /// @brief Custom message type.
    MessageType type{MessageType::kUndefined};

    /// @brief The typed payload.
    T payload;
};

struct HandshakeResponse
{
    IPCHandshakeResponse base{};
    int channelId{-1};
    pid_t pid{-1};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
