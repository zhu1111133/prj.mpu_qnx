#include "Factory.hpp"

#include "CipherImpl.hpp"
#include "FsImpl.hpp"
#include "FsUtilImpl.hpp"
#include "KeyStoreManager.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
svc::crypto::config::IKeyManagerConfig& GetInstance(const std::string& rootPath)
{
    // clang-format off
    // RULECHECKER_comment(2, 4, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static const CipherImpl cipher;
    static const FsImpl fs;
    static const FsUtilImpl fsUtil{fs};
    static KeyStoreManager o{cipher, fsUtil, rootPath};
    return o;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
