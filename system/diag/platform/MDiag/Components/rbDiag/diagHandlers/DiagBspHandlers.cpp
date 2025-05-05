/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
#ifdef QNX_ENABLED
extern "C"{
    #include "libgpio.h"
    #include "ufs_health_param.h"
}
#endif
#include "DiagBspHandlers.h"
#include "DiagType.h"
#include "DiagLog.h"

namespace Diag{
namespace MDiag{
namespace Bsp{
/**
* @brief The ReadSOCPinStatus class is used for ReadSOCPinStatus
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSOCPinStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    std::vector<uint8_t> resp;
#ifdef QNX_ENABLED
    std::vector<uint32_t> devs = {
        498u,   //PIN AJ34
        475u,   //PIN AF37
        478u,   //PIN AE34
        423u,   //GNSS_L1_ERRN
        424u,   //GNSS_L1_ERRP
        425u,   //GNSS L1 Tx Ready
        427u,   //GNSS_L5_ERRN
        428u,   //GNSS_L5_ERRP
        430u,   //GNSS_L5_TX_READY
        462u    //PIN AM9
    };

    for(const auto dev : devs)
    {
        const auto value = gpio_get_value(dev);

        if(value < 0)
        {
            DIAG_LOG_E << "ReadSOCPinStatus value is invalid" ;
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
            return retCode;
        }

        resp.push_back(static_cast<uint8_t>(value));
    }
#endif
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadUfsHealthData)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    std::vector<uint8_t> health_data_vector(UFS_HEALTH_DATA_SIZE);
#ifdef QNX_ENABLED
    // get UFS health data from get_ufs_health_monitor_data and convert to structure
    unsigned char UfsHealthInfo[4096] = {0};
    ufs_health stUfsHealthInfo{}; /*PRQA S 0045 # RB_DEVIATION_PJ-W3_qac_0045*/ //PRQA S 2427 #RB_DEVIATION_PJ-W3_qacpp_2427
    constexpr int DEFAULT_PARAM = 0;
    const int32_t length = get_ufs_health_monitor_data(reinterpret_cast<unsigned char*>(UfsHealthInfo), sizeof(UfsHealthInfo), nullptr, DEFAULT_PARAM); /*PRQA S 0400 # RB_DEVIATION_PJ-W3_qac_0400*/
    if (length <= -1)
    {
        DIAG_LOG_E << "Error detected while reading health information";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    memcpy(&stUfsHealthInfo, static_cast<const void*>(UfsHealthInfo),length < (int32_t)sizeof(struct ufs_health)?length:sizeof(struct ufs_health));
    // copy UFS data into a vector
    DIAG_LOG_D << "stUfsHealthInfo.u8VendorName " << reinterpret_cast<const char*>(stUfsHealthInfo.u8VendorName);
    DIAG_LOG_D << "stUfsHealthInfo.u8productID " << reinterpret_cast<const char*>(stUfsHealthInfo.u8productID);
    DIAG_LOG_D << "stUfsHealthInfo.u8RevLevel " << reinterpret_cast<const char*>(stUfsHealthInfo.u8RevLevel);
    DIAG_LOG_D << "stUfsHealthInfo.u8SerialNo " << reinterpret_cast<const char*>(stUfsHealthInfo.u8SerialNo);
    DIAG_LOG_D << "stUfsHealthInfo.u8bPreEOLInfo " << stUfsHealthInfo.u8bPreEOLInfo;
    DIAG_LOG_D << "stUfsHealthInfo.u8bDeviceLifeTimeEstA " << stUfsHealthInfo.u8bDeviceLifeTimeEstA;
    DIAG_LOG_D << "stUfsHealthInfo.u8bDeviceLifeTimeEstB " << stUfsHealthInfo.u8bDeviceLifeTimeEstB;
    DIAG_LOG_D << "stUfsHealthInfo.u32RunTimeBBCnt " << stUfsHealthInfo.u32RunTimeBBCnt;
    DIAG_LOG_D << "stUfsHealthInfo.u32UECCCnt " << stUfsHealthInfo.u32UECCCnt;

    memcpy(health_data_vector.data() + UFS_HEALTH_DATA_START_INDEX_VENDOR_NAME, (const unsigned char*)stUfsHealthInfo.u8VendorName, INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN + 1);
    memcpy(health_data_vector.data() + UFS_HEALTH_DATA_START_INDEX_PRODUCT_ID, (const unsigned char*)stUfsHealthInfo.u8productID, INQUIRY_CMD_RESP_UFS_PRODUCT_IDENTIFICATION_LEN + 1);
    memcpy(health_data_vector.data() + UFS_HEALTH_DATA_START_INDEX_REVISION_LEVEL, (const unsigned char*)stUfsHealthInfo.u8RevLevel, INQUIRY_CMD_RESP_UFS_PRODUCT_REV_LEVEL_LEN + 1);
    memcpy(health_data_vector.data() + UFS_HEALTH_DATA_START_INDEX_SERIAL_NO, (const unsigned char*)stUfsHealthInfo.u8SerialNo, INQUIRY_CMD_RESP_UFS_SERIAL_NO_LEN + 1);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_PRE_EOL_INFO] = stUfsHealthInfo.u8bPreEOLInfo;
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_LIFE_TIME_ESTA] = stUfsHealthInfo.u8bDeviceLifeTimeEstA;
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_LIFE_TIME_ESTB] = stUfsHealthInfo.u8bDeviceLifeTimeEstB;
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ACTUAL_BAD_BLOCKS] = static_cast<uint8_t>(stUfsHealthInfo.u32RunTimeBBCnt >> 24u);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ACTUAL_BAD_BLOCKS + 1] = static_cast<uint8_t>(stUfsHealthInfo.u32RunTimeBBCnt >> 16u);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ACTUAL_BAD_BLOCKS + 2] = static_cast<uint8_t>(stUfsHealthInfo.u32RunTimeBBCnt >> 8u);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ACTUAL_BAD_BLOCKS + 3] = static_cast<uint8_t>(stUfsHealthInfo.u32RunTimeBBCnt);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ECC_UNCORRECTABLE] = static_cast<uint8_t>(stUfsHealthInfo.u32UECCCnt >> 24u);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ECC_UNCORRECTABLE + 1] = static_cast<uint8_t>(stUfsHealthInfo.u32UECCCnt >> 16u);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ECC_UNCORRECTABLE + 2] = static_cast<uint8_t>(stUfsHealthInfo.u32UECCCnt >> 8u);
    health_data_vector[UFS_HEALTH_DATA_START_INDEX_ECC_UNCORRECTABLE + 3] = static_cast<uint8_t>(stUfsHealthInfo.u32UECCCnt);
#endif
    vendor_response.assign(health_data_vector.begin(), health_data_vector.end());
    return retCode;
}

} //namespace BSP
} //namespace MDiag
} //namespace Diag
