#include "certificates/config/CertConfigFactory.hpp"

#include "MockICertManagerConfig.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

bool certconfigInitFails = false;

}
} // namespace daemon
} // namespace crypto
} // namespace ara

namespace svc
{
namespace crypto
{
namespace certstore
{
const char* kEcucfgParser{"ecucfg"};
const char* kSeccfgParser{"seccfg"};

bool Init(const std::string& keyParserType, const std::string& rootPath)
{
    return !ara::crypto::daemon::ut::certconfigInitFails;
}

ICertManagerConfig& GetCertManagerInstance(const ICertLib& lib)
{
    static test::MockICertManagerConfig o{lib};
    return o;
}

} // namespace config
} // namespace crypto
} // namespace svc
