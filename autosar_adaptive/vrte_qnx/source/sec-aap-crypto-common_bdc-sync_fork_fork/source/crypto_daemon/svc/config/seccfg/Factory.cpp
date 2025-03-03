/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "Factory.hpp"
#include "CipherImpl.hpp"
#include "KeyStoreManager.hpp"
#include "fs/impl/Dir.hpp"
#include "fs/impl/Fs.hpp"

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
namespace
{
std::string gRootPath{};

std::shared_ptr<KeyStoreManager> GetKeyStoreManager(const std::string& rootPath)
{
    // clang-format off
    // RULECHECKER_comment(2, 8, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static CipherImpl cipher{};
    static fs::impl::Fs fs{};
    static fs::impl::Dir roDir{fs};
    static fs::impl::Dir rwDir{fs};
    static fs::impl::Dir cpDir{fs};
    static std::shared_ptr<KeyStoreManager> o{
        std::make_shared<KeyStoreManager>(cipher, roDir, rwDir, cpDir, rootPath)};
    return o;
}

} // namespace

svc::crypto::config::IKeyManagerConfig& GetKeyManagerConfigInstance(const std::string& rootPath)
{
    gRootPath = rootPath;
    return static_cast<svc::crypto::config::IKeyManagerConfig&>(
        *(GetKeyStoreManager(rootPath).get()));
}

svc::crypto::ksp::deployment::IPersistantKeyManager::Sptr GetPersistantKeyManagerInstance()
{
    return GetKeyStoreManager(gRootPath);
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
