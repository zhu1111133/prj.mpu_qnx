#ifndef DIAGBSPHANDLERS_H_
#define DIAGBSPHANDLERS_H_

#include "Dispatcher.h"

namespace Diag{
namespace MDiag{
namespace Bsp{

constexpr size_t UFS_HEALTH_DATA_SIZE = 169U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_VENDOR_NAME = 0U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_PRODUCT_ID = 9U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_REVISION_LEVEL = 26U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_SERIAL_NO = 31U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_PRE_EOL_INFO = 158U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_LIFE_TIME_ESTA = 159U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_LIFE_TIME_ESTB = 160U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_ACTUAL_BAD_BLOCKS = 161U;
constexpr uint16_t UFS_HEALTH_DATA_START_INDEX_ECC_UNCORRECTABLE = 165U;
/**
* @brief The ReadSOCPinStatus class is used for Read SOC Pin Status
* RID: FDF0
*/
DEF_DISPACTHER_HANDLER(ReadSOCPinStatus)

/**
* @brief The ReadUfsHealthData class is used for Read Ufs Health Data
* RID: FEA1
*/
DEF_DISPACTHER_HANDLER(ReadUfsHealthData)


} //namespace BSP
} //namespace MDiag
} //namespace Diag
#endif //DIAGBSPHANDLERS_H_
