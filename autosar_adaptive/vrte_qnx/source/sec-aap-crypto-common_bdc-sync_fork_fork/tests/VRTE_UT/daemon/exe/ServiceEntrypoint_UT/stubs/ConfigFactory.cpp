#include "config/ConfigFactory.hpp"

#include "MockIKeyManagerConfig.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

bool configInitFails = false;

}
} // namespace daemon
} // namespace crypto
} // namespace ara

namespace svc
{
namespace crypto
{
namespace config
{
const char* kEcucfgParser{"ecucfg"};
const char* kSeccfgParser{"seccfg"};

bool Init(const std::string& keyParserType, const std::string& rootPath)
{
    return !ara::crypto::daemon::ut::configInitFails;
}

IKeyManagerConfig& GetInstance()
{
    static testing::NiceMock<test::MockIKeyManagerConfig> o;
    return o;
}

} // namespace config
} // namespace crypto
} // namespace svc
