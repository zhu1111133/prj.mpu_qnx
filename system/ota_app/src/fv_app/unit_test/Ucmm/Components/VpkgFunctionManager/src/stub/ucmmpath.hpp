#ifndef UCMM_COMMON_UCMMPATH_STUB_HPP
#define UCMM_COMMON_UCMMPATH_STUB_HPP

#include "commonpath.hpp"

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
static const String UCMM_WORK_DIRECTORY = UCMM_DIR + "/vpkg";
static const String SIGNEDCONTAINER_TAR = UCMM_WORK_DIRECTORY + "/signedcontainer.tar";
static const String SIGNEDCONTAINER_ZIP = UCMM_WORK_DIRECTORY + "/signedcontainer";
static const String SIGNATURE_CRT = UCMM_WORK_DIRECTORY + "/signature.crt";
static const String VEHICLEPKG_TAR = UCMM_WORK_DIRECTORY + "/vehiclepkg.tar";
static const String VEHICLEPKG_ZIP = UCMM_WORK_DIRECTORY + "/vehiclepkg";
static const String MANIFEST_JSON = UCMM_WORK_DIRECTORY + "/vehicle_package_manifest.json";
}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif
