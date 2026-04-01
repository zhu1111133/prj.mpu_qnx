#ifndef PKGFUNCTIONMANAGER_COMMONPATH_STUB_HPP
#define PKGFUNCTIONMANAGER_COMMONPATH_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
static const String OTA_PARTITION_DIR{"/tmp"};
static const String BASE_DIR{OTA_PARTITION_DIR + "/update/bsw"};
static const String UCM_SOC_UNZIP_DIR{OTA_PARTITION_DIR + "/unzip"};
static const String OTACLIENT_DIR{BASE_DIR + "/otaclient"};
static const String UCMM_DIR{BASE_DIR + "/ucmm"};
static const String UCM_DIR{BASE_DIR + "/ucm"};
static const String FLA_DIR{BASE_DIR + "/fla"};
static const String LOG_DIR{BASE_DIR + "/log"};
static const String ERROR_LOG_FILE{LOG_DIR + "/error.log"};
static const String FIXME_DIR{BASE_DIR + "/fixme/"};
static const String LOCK_FILE_DIR{BASE_DIR + "/lock"};
static const String ERROR_LOG_LOCK_FILE{LOCK_FILE_DIR + "/errorloglockfile"};
static const String FLAG_FILE_DIR{BASE_DIR + "/flag"};
static const String BACKUP_BASE_DIR{"/tmp/firmware"};
static const String BACKUP_UCM_DIR{BACKUP_BASE_DIR + "/ucm"};
static const String BACKUP_FLA_DIR{BACKUP_BASE_DIR + "/fla"};
}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif
