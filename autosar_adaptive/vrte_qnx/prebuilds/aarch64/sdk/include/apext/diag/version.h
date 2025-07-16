//! @copyright 2025 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_INCLUDE_APEXT_DIAG_VERISON_H_INCLUDED
#define LIBS_RB_DIAG_INCLUDE_APEXT_DIAG_VERISON_H_INCLUDED

#include <ara/core/extension/version_info.h>

#define DIA_VERSION_MAJOR        13
#define DIA_VERSION_MINOR        13
#define DIA_VERSION_PATCH        3
#define DIA_VERSION_STRING       "13.13.3"
#define DIA_VERSION_CONTROL_ID   "cb4ff85dbf9e57b234f6fa89baf41c51f229d1f9"

namespace apext {

namespace diag {

const ara::core::extension::VersionInfoView Version() noexcept;

} // namespace diag

} // namespace apext

#endif // LIBS_RB_DIAG_INCLUDE_APEXT_DIAG_VERISON_H_INCLUDED
