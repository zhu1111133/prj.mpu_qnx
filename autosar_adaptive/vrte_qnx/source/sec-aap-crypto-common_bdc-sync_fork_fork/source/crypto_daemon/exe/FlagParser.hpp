/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_FLAGPARSER_HPP
#define CRYPTO_DAEMON_FLAGPARSER_HPP

#include "ara/core/string_view.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
/// @brief Command line flags parser based on POSIX getopt
class FlagParser final
{
public:
    /// @brief Parse given arguments and store needed configuration values
    /// @param[in] argc number of elements in argv
    /// @param[in] argv list of command line arguments
    /// @return true on succesfull parsing, false otherwise
    bool Parse(int argc, char** argv);

    /// @brief Get key config parser filled in by @Parse()
    /// @return key config parser string
    core::StringView KeyConfigParser() const;

    /// @brief Get config root path filled in by @Parse()
    /// @return config root path string
    core::StringView ConfigRootPath() const;

    /// @brief Get providers library path filled in by @Parse()
    /// @return providers library path string
    core::StringView ProvidersLibPath() const;

private:
    core::StringView mKeyConfigParser{};
    core::StringView mConfigRootPath{};
    core::StringView mProvidersLibPath{};
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
