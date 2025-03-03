#include "FlagParser.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{

namespace ut
{

bool flagParserParseFails = false;

}

bool FlagParser::Parse(int argc, char** argv)
{
    if (ut::flagParserParseFails)
        return false;
    if (argv != nullptr)
    {
        mKeyConfigParser = argv[0];
    }
    return true;
}

core::StringView FlagParser::KeyConfigParser() const
{
    return mKeyConfigParser;
}

core::StringView FlagParser::ConfigRootPath() const
{
    return mConfigRootPath;
}

core::StringView FlagParser::ProvidersLibPath() const
{
    return mProvidersLibPath;
}

} // namespace daemon
} // namespace crypto
} // namespace ara
