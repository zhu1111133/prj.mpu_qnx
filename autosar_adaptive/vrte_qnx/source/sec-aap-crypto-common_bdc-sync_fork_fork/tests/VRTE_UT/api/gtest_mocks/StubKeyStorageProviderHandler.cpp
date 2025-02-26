#include "keys/KeyStorageProviderHandler.hpp"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>

namespace ara
{
namespace crypto
{
namespace keys
{
KeyStorageProviderHandler::KeyStorageProviderHandler(ipc::Connection::Uptr conn) noexcept:
    KeyHandlerCommon{std::move(conn)}
{
}

core::Result<KeySlot::Uptr> KeyStorageProviderHandler::LoadKeySlot(core::StringView iSpecify)
{
    return {{}};
}

} // namespace keys
} // namespace crypto
} // namespace ara
