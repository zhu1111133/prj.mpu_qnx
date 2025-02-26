//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "CertConfigFactory.hpp"

#include "CryptoLog.hpp"
#include "flatcfg/EcuCfgCertManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

const char* kEcucfgParser{"ecucfg"};
const char* kSeccfgParser{"seccfg"};

namespace
{

std::string gKeyParserType{};
// coverity[autosar_cpp14_m3_4_1_violation] Because of better readability and maintenance.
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

/* RULECHECKER_comment(19, 1, check_static_object_dynamic_initialization,
"even if in general, using non-const global and static variables obscures the true dependencies of \
an API, and makes the code more difficult to maintain, in this case it is ok as \
CertConfigFactory is a singleton design pattern, and GetInstance is the standard name \
for the getter method of a singleton class. therefore it is not less readable in this \
particular case", true) */

/* RULECHECKER_comment(16, 1, check_static_object_dynamic_initialization,
"even if in general, using non-const global and static variables obscures the true dependencies of \
an API, and makes the code more difficult to maintain, in this case it is ok as \
CertConfigFactory is a singleton design pattern, and GetInstance is the standard name \
for the getter method of a singleton class. therefore it is not less readable in this \
particular case", true) */

ICertManagerConfig& GetCertManagerInstance(const ICertLib& lib)
{
    if (gKeyParserType == kSeccfgParser)
    {
        // FIXME: temp workaround to support seccfg variant.
        static EcuCfgCertManagerConfig o{lib};
        return o;
    }

    static EcuCfgCertManagerConfig o{lib};
    return o;
}

bool IsEcuCfgConfigSelected()
{
    return gKeyParserType == kEcucfgParser;
}

} // namespace certstore
} // namespace crypto
} // namespace svc
