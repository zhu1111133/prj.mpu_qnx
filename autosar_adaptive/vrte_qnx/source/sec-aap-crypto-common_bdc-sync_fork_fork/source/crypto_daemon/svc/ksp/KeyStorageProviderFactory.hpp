#ifndef KEYSTORAGEPROVIDERFACTORY_HPP
#define KEYSTORAGEPROVIDERFACTORY_HPP

#include <memory>
#include <vector>

#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"

#include "IpcCommonTypes.hpp"

#include "IKeyStorageProvider.hpp"
#include "KeyStorageProviderHandles.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
class KeyStorageProviderFactory
{
public:
    static IKeyStorageProvider& GetKeyStorageProvider();

private:
    KeyStorageProviderFactory();

    std::unique_ptr<IKeyStorageProvider> m_keyStorageProvider;
};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
