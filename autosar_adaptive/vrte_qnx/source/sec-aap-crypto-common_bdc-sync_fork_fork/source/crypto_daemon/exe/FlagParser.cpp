/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
               "  -c  specify config root path(optional; using default if not specified)\n"
               "  -p  specify providers library path (optional)\n"));
}

} // namespace

bool FlagParser::Parse(int argc, char** argv)
{
    optind = 1; // always reset index before calling getopt

    while (true)
    {
        // clang-format off
        // Initializing variable "opt" without using braced-initialization {}.
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive, this follows the rule of variable initialization
        int opt = getopt(argc, argv, ":hk:c:p:");
        // clang-format on

        if (opt == -1)
        {
            break;
        }
        {
            // clang-format off
            // Converting "opt" from "32-bit signed int" to "char" may lead to data loss
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive, no data loss, we are reading exactly one character - PWI #63944
            if (opt == 'h')
            // clang-format on
            {
                Usage();
                return false;
            }
            // clang-format off
            // Converting "opt" from "32-bit signed int" to "char" may lead to data loss
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive, no data loss, we are reading exactly one character - PWI #63944
            if (opt == '?')
            // clang-format on
            {
                LOG_ERROR << "unknown option:" << optopt;
                return false;
            }
            // clang-format off
            // Converting "opt" from "32-bit signed int" to "char" may lead to data loss
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive, no data loss, we are reading exactly one character - PWI #63944
            if (opt == ':')
            // clang-format on
            {
                LOG_ERROR << "missing arg for option:" << optopt;
                return false;
            }
            // clang-format off
            // Converting "opt" from "32-bit signed int" to "char" may lead to data loss
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive, no data loss, we are reading exactly one character. - PWI #63944
            if (opt == 'k')
            // clang-format on
            {
                mKeyConfigParser = core::StringView(optarg);
            }
            // clang-format off
            // Converting "opt" from "32-bit signed int" to "char" may lead to data loss
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive, no data loss, we are reading exactly one character. - PWI #63944
            if (opt == 'c')
            // clang-format on
            {
                mConfigRootPath = core::StringView(optarg);
            }
        }
        // clang-format off
        // Converting "opt" from "32-bit signed int" to "char" may lead to data loss
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive, no data loss, we are reading exactly one character. - PWI #63944
        if (opt == 'p')
        // clang-format on
        {
            mProvidersLibPath = optarg;
        }
    }

    if (mKeyConfigParser.empty())
    {
        LOG_ERROR << "key config parser(-k flag) must be specified";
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

core::StringView FlagParser::ProvidersLibPath() const
{
    return mProvidersLibPath;
}

} // namespace daemon
} // namespace crypto
} // namespace ara
