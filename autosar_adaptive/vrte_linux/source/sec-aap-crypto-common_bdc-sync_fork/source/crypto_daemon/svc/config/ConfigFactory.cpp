#include "config/ConfigFactory.hpp"
#include "CryptoLog.hpp"
#include "config/seccfg/Factory.hpp"
#include "flatcfg/EcuCfgKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
const char* kEcucfgParser{"ecucfg"};
const char* kSeccfgParser{"seccfg"};

namespace
{
std::string gKeyParserType{};
std::string gRootPath{};

bool IsValidKeyParser(const std::string& parserType)
{
    return (parserType == kEcucfgParser) || (parserType == kSeccfgParser);
}

} // namespace

bool Init(const std::string& keyParserType, const std::string& rootPath)
{
    if (!IsValidKeyParser(keyParserType))
    {
        CLOG_ERROR("unknown key parser '%s'", keyParserType.c_str());
        return false;
    }
    gKeyParserType = keyParserType;
    gRootPath = rootPath;
    CLOG_INFO("using the '%s' key config parser", gKeyParserType.c_str());

    return true;
}

IKeyManagerConfig& GetInstance()
{
    if (gKeyParserType == kSeccfgParser)
    {
        return ara::crypto::daemon::config::seccfg::GetInstance(gRootPath);
    }
    static EcuCfgKeyManagerConfig o;

    return o;
}

} // namespace config
} // namespace crypto
} // namespace svc
