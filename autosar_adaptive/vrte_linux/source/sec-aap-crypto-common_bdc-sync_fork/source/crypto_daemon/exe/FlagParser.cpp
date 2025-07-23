#include "FlagParser.hpp"

#include <unistd.h>

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace
{
void Usage()
{
    static_cast<void>(
        printf("Usage: crypto_daemon [FLAGS]\n"
               "Flags:\n"
               "  -h  print this message\n"
               "  -k  type of key config parser: seccfg or ecucfg\n"
               "  -c  specify config root path(optional; using default if not specified)\n"));
}

} // namespace

bool FlagParser::Parse(int argc, char** argv)
{
    optind = 1; // always reset index before calling getopt

    while (true)
    {
        int opt = getopt(argc, argv, ":hk:c:");
        if (opt == -1)
        {
            break;
        }
        {
            if (opt == 'h')
            {
                Usage();
                return 0;
            }
            if (opt == '?')
            {
                CLOG_ERROR("unknown option -%c", optopt);
                return false;
            }
            if (opt == ':')
            {
                CLOG_ERROR("missing arg for -%c", optopt);
                return false;
            }
            if (opt == 'k')
            {
                mKeyConfigParser = core::StringView(optarg);
            }
            if (opt == 'c')
            {
                mConfigRootPath = core::StringView(optarg);
            }
        }
    }

    if (mKeyConfigParser.empty())
    {
        CLOG_ERROR("key config parser(-k flag) must be specified");
        return false;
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

} // namespace daemon
} // namespace crypto
} // namespace ara
