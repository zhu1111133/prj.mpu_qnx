
#include <gmock/gmock.h>

#include "IpcCommonTypes.hpp"
#include "MockIKeyManagerConfigksp.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "config/IKeyManagerConfig.hpp"
#include "config/flatcfg/EcuCfgKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
using namespace svc::crypto;
using namespace svc::crypto::keystore::test;

IKeyManagerConfig& GetInstance()
{
    static MockIKeyManagerConfig obj;
    return obj;
}

} // namespace config
} // namespace crypto
} // namespace svc
