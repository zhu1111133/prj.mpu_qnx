/// @copyright  2017-2023 Robert Bosch GmbH & DENSO Corporation. All rights reserved.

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
        LOG_ERROR << "unknown key parser" << keyParserType;
        return false;
    }
    gKeyParserType = keyParserType;
    gRootPath = rootPath;
    LOG_INFO << "using the" << gKeyParserType << "key config parser";

    return true;
}

IKeyManagerConfig& GetInstance()
{
    if (gKeyParserType == kSeccfgParser)
    {
        return ara::crypto::daemon::config::seccfg::GetKeyManagerConfigInstance(gRootPath);
    }

    static EcuCfgKeyManagerConfig o{};
    return o;
}

bool IsEcuCfgConfigSelected()
{
    return gKeyParserType == kEcucfgParser;
}

} // namespace config
} // namespace crypto
} // namespace svc
