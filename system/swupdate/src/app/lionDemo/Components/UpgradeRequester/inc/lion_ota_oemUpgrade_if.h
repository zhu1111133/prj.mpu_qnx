/**
 * @file    adm_sysi4ucl_oemUpgrade_if.h
 * @brief   OTA升级过程中,对智能ECU依赖的接口
 * @details detail description
 * @version v0.1.0
 * @author  lion
 * @date    Created in the 2024-5-31
 * @copyright
 *
 * @par     Function List :
 *
 * @history
  1.Date        : 2024-5-31
    Author      : lion
    Modification: modification record
 *
 */

#ifndef __LION_OTA_OEMUPGRADE_IF_H__
#define __LION_OTA_OEMUPGRADE_IF_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief 智能ECU初始化
 * 
 * @return int32_t     0:Successed, None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaOemInit(void);

/**
 * @brief 智能ECU反初始化
 * 
 * @return int32_t     0:Successed, None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaOemDeinit(void);

/**
 * @brief 升级对象的标识信息
 *
 */
typedef struct
{
    uint32_t requestId;         //!< 诊断地址或以太网逻辑地址
    uint32_t responseId;        //!< 响应地址
    uint32_t functionId;        //!< 功能地址
    uint32_t swDid;             //!< 软件版本号的DID，用于区分一个ECU的多个升级对象
} ADM_SYSI4UCL_OEM_ECU_ID_T;

/**
 * @brief 零件升级进度的回调接口，注：零件的升级过程中调用，由雄狮实现
 *
 */
typedef int32_t (*ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F)(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId,
        const uint32_t progress);

/**
 * @brief 注册升级进度的回调接口
 * @warning 同步接口
 * @param upgradeProgressCb [IN]     const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F    零件升级进度的回调接口
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaRegisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb);

/**
 * @brief 反注册升级进度的回调接口
 * @warning 同步接口
 * @param upgradeProgressCb [IN]     const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F    零件升级进度的回调接口
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaUnregisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb);

/**
 * @brief 零件升级结果的回调接口，注：零件升级且重启完成后调用，由雄狮实现
 *
 */
typedef int32_t (*ADM_SYSI4UCL_UPGRADE_RESULT_CB_F)(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result);

/**
 * @brief 注册升级结果的回调接口
 * @warning 同步接口
 * @param upgradeResultCb [IN]       const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F    零件升级结果的回调接口
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaRegisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb);

/**
 * @brief 反注册升级结果的回调接口
 * @warning 同步接口
 * @param upgradeResultCb [IN]       const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F    零件升级结果的回调接口
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaUnregisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb);

/**
 * @brief image 文件的格式类型定义
 */
typedef enum
{
  ADM_SYSI4UCL_IMAGE_TYPE_CBF = 0x01,     ///< CBF 文件
  ADM_SYSI4UCL_IMAGE_TYPE_BIN = 0x02,     ///< BIN 文件
  ADM_SYSI4UCL_IMAGE_TYPE_S19 = 0x03,     ///< S19 文件
  ADM_SYSI4UCL_IMAGE_TYPE_HEX = 0x04,     ///< HEX 文件
  ADM_SYSI4UCL_IMAGE_TYPE_ZIP = 0x05,     ///< zip 文件
  ADM_SYSI4UCL_IMAGE_TYPE_TGZ = 0x06,     ///< tar.gz 文件
  ADM_SYSI4UCL_IMAGE_TYPE_RSA = 0x07,     ///< RSA 文件
  ADM_SYSI4UCL_IMAGE_TYPE_OTHER = 0x08,   ///< Other 类型
} ADM_SYSI4UCL_IMAGE_TYPE_E;

/**
 * @brief image 文件信息的结构体定义
 */
typedef struct 
{
  ADM_SYSI4UCL_IMAGE_TYPE_E eType;      ///< image 文件的格式类型
  int8_t* imagePath;                    ///< image 文件的绝对路径
} ADM_SYSI4UCL_IMAGE_INFO_T;


/**
 * @brief 执行智能ECU的升级
 * @warning 异步接口
 *
 * @param pstEcuId [IN]      const ADM_SYSI4UCL_OEM_ECU_ID_T*    升级对象的标识
 * @param pstImageInfo [IN]  const ADM_SYSI4UCL_IMAGE_INFO_T*   升级包信息的结构体数组首地址
 * @param iImageInfoCount [IN]  const int32_t                   升级包信息的结构体数组长度     sizeof(pstImageInfo) / sizeof(pstImageInfo[0])
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaDoUpgrade(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const ADM_SYSI4UCL_IMAGE_INFO_T* pstImageInfo, const int32_t iImageInfoCount);

/**
 * @brief 查询智能ECU的升级进度
 * @warning 同步接口
 * @param pstEcuId [IN]      const ADM_SYSI4UCL_OEM_ECU_ID_T*    升级对象的标识
 * @param imagePath [OUT]     int32_t*    升级进度 范围[0-100]
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaGetUpgradeProgress(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, int32_t* iProgress);

/**
 * @brief 查询智能ECU的升级结果
 * @warning 同步接口
 * @param pstEcuId [IN]      const ADM_SYSI4UCL_OEM_ECU_ID_T*    升级对象的标识
 * @param imagePath [OUT]     int32_t*    0:Successed,100:分区切换失败,other:Failed
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaGetUpgradeResult(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, int32_t* iResult);

/**
 * @brief 获取切换分区标志位
 * @warning 同步接口
 * @return int32_t     0:A_SLOT,1:B_SLOT,other:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaGetCurrentSlot(void);

/**
 * @brief 设置切换分区标志位
 * @warning 同步接口
 * @return bool     true:Successed,false:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
bool lionOtaSetChangeSectionSlot(void);

/**
 * @brief 重启切换分区
 * @warning 同步接口
 * @return none
 * @note 错误的代码定义，由零件供应商提供
 */
void lionOtaUpdateAndReboot(void);

/**
 * @brief 获取零件版本信息
 * @warning 同步接口
 * @param pstEcuId [IN]      const ADM_SYSI4UCL_OEM_ECU_ID_T*    升级对象的标识信息
 * @param did [IN]           const int32_t      待读取的DID
 * @param data [IN/OUT]         int8_t[]   读出的DID信息
 * @param dataLen [IN/OUT]      const uint32_t   DID信息长度
 * @return int32_t     0:Successed，None-0:Failed
 * @note 错误的代码定义，由零件供应商提供
 */
int32_t lionOtaDidRead(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t did, int8_t data[], const uint32_t dataLen);


#ifdef __cplusplus  // close out "C" linkage in case of c++ compiling
}
#endif

#endif//__LION_OTA_OEMUPGRADE_IF_H__