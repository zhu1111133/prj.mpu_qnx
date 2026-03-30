#ifndef UCM_HORIZON_API_H_
#define UCM_HORIZON_API_H_

#include "test_types.hpp"

#undef Log_Info
#undef Log_Error
#undef Log_Warn
#undef Log_Debug
#undef Log_Trace
#define Log_Info(logger)  ((void)logComponentName(), bosch::bsw::swupdate::log::WriteLevel(logger))
#define Log_Error(logger) ((void)logComponentName(), bosch::bsw::swupdate::log::WriteLevel(logger))
#define Log_Warn(logger)  ((void)logComponentName(), bosch::bsw::swupdate::log::WriteLevel(logger))
#define Log_Debug(logger) ((void)logComponentName(), bosch::bsw::swupdate::log::WriteLevel(logger))
#define Log_Trace(logger) ((void)logComponentName(), bosch::bsw::swupdate::log::WriteLevel(logger))

#define OTA_LOCK_FILE const_cast<char*>("/tmp/ota.lock")
#define HSM_M2B_CMD 0x33
#define HSM_B2M_CMD 0x44
#define BAK 1
#define OTA_NOR 2
#define ARRAY_64 64

typedef struct {
    std::uint32_t num;
    std::uint8_t type[8];
    std::uint8_t medium[8];
} update_part_t;

typedef enum {
    UPGRADE_NOT_START = 0,
    UPGRADE_IN_PROGRESS = 1,
    UPGRADE_SUCCESS = 2,
    UPGRADE_FAILED = 3,
} ota_update_result_e;

using ota_update_result = ota_update_result_e;

typedef enum {
    NORMAL_BOOT = 0,
    OTA_SERVICE = 1,
} ota_update_owner;

namespace bosch
{
namespace bsw
{
namespace ucm
{
namespace api
{
Bool updateHsmBak(ComponentParameterRef& paraRef);
}
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

extern "C" {
int get_file_lock(char* path);
int put_file_lock(char* path);
int ota_get_part_array(update_part_t* updatePart);
int ota_sync_back_part(int cmd);
int otaInitLib();
int otaDeinitLib();
unsigned int otaGetProgress();
int otaGetResult();
void otaGetUpdatingImageName(char* buffer, std::size_t size);
int ota_set_owner(ota_update_owner owner);
int otaPartitionSync();
int otaCloneBackPart(int cmd);
int otaRequestStart(const char* packagePath, ota_update_owner owner);
int otaSetPartition(std::uint8_t value);
int otaGetPartition(std::uint8_t* active);
int otaGetOwnerFlag(ota_update_owner* owner);
int otaCheckUpdate();
int otaMarkOTASuccessful();
void otaClearFlags();
}

#endif