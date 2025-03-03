/**
 * @file    adm_sysi4ucl_oemUpgrade_if.h
 * @brief   OTA升级过程中,对智能ECU依赖的接口
 * @details detail description
 * @version v0.1.0
 */

#include <stdint.h>
#include <stdbool.h>  // 包含 bool 类型的定义

#include "lion_ota_oemUpgrade_if.h"
#include "UpgradeRequester.h"

#ifdef __cplusplus
extern "C" {
#endif
using namespace bosch::bsw::lionliteapp;

/**
 * @brief 智能ECU初始化
 */
int32_t lionOtaOemInit(void)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().init());
}

/**
 * @brief 智能ECU反初始化
 */
int32_t lionOtaOemDeinit(void)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().deinit());
}

/**
 * @brief 注册升级进度的回调接口
 */
int32_t lionOtaRegisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().registerUpgradeProgressCallback(upgradeProgressCb));
}

/**
 * @brief 反注册升级进度的回调接口
 */
int32_t lionOtaUnregisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().unregisterUpgradeProgressCallback(upgradeProgressCb));
}

/**
 * @brief 注册升级结果的回调接口
 */
int32_t lionOtaRegisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().registerUpgradeResultCallback(upgradeResultCb));
}

/**
 * @brief 反注册升级结果的回调接口
 */
int32_t lionOtaUnregisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().unregisterUpgradeResultCallback(upgradeResultCb));
}

/**
 * @brief 执行智能ECU的升级
 */
int32_t lionOtaDoUpgrade(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const ADM_SYSI4UCL_IMAGE_INFO_T* pstImageInfo, const int32_t iImageInfoCount)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().doUpgrade(pstEcuId, pstImageInfo, iImageInfoCount));
}

/**
 * @brief 查询智能ECU的升级进度
 */
int32_t lionOtaGetUpgradeProgress(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, int32_t* iProgress)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().getUpgradeProgress(pstEcuId, iProgress));
}

/**
 * @brief 查询智能ECU的升级结果
 */
int32_t lionOtaGetUpgradeResult(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, int32_t* iResult)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().getUpgradeResult(pstEcuId, iResult));
}

/**
 * @brief 获取切换分区标志位
 */
int32_t lionOtaGetCurrentSlot(void)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().getCurrentSlot());
}

/**
 * @brief 设置切换分区标志位
 */
bool lionOtaSetChangeSectionSlot(void)
{
    return UpgradeRequester::getInstance().setChangeSectionSlot();
}

/**
 * @brief 重启切换分区
 */
void lionOtaUpdateAndReboot(void)
{
    UpgradeRequester::getInstance().updateAndReboot();
}

/**
 * @brief 获取零件版本信息
 */
int32_t lionOtaDidRead(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId,
                       const int32_t did,
                       int8_t data[],
                       const uint32_t dataLen)
{
    return static_cast<int32_t>(UpgradeRequester::getInstance().didRead(pstEcuId, did, data, dataLen));
}

#ifdef __cplusplus
}
#endif
