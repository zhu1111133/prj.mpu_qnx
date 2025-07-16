#ifndef TESTS_VRTE_BT_SECCFG_KEYSTORE_CONFIGURATION_HPP
#define TESTS_VRTE_BT_SECCFG_KEYSTORE_CONFIGURATION_HPP

#include "ara/core/instance_specifier.h"

namespace ara
{
namespace crypto
{
namespace qt
{

auto c1 = core::InstanceSpecifier{"RB/VRTE/COMMAP_to_iam_ks"};
auto c2 = core::InstanceSpecifier{"KeyManagerExe/KeyManagerRSCP/RP_iam_ks_1"};
auto c3 = core::InstanceSpecifier{"ExampleAppExe/ExampleAppExeRSCP/RP_iam_ks_1"};
auto c4 = core::InstanceSpecifier{"ExampleAppExe/ExampleAppExeRSCP/RP_iam_ks_2"};

} // namespace qt
} // namespace crypto
} // namespace ara

#endif
