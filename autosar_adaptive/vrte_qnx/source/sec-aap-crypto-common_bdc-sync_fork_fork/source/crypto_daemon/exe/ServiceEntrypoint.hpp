/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SERVICEENTRYPOINT_HPP
#define CRYPTO_DAEMON_SERVICEENTRYPOINT_HPP

#include "Syscaller.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{

/// @brief Main class of the crypto daemon
class ServiceEntrypoint final
{
public:
    ServiceEntrypoint(const Syscaller& sys): mSys{sys}
    {
    }

    /// @brief Run the service with the arguments received from main
    /// @param[in] argc number of elements in argv
    /// @param[in] argv list of command line arguments
    /// @return 0 on succesfull run, 1 otherwise
    int Run(int argc, char** argv) const;

private:
    const Syscaller& mSys;
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
