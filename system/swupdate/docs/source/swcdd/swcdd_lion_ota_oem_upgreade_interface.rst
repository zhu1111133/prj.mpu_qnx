.. _lion_ota_oemupgrade_if:

===============================
Lion OTA OEM Upgrade Interface
===============================

该文档提供了与 Lion OTA OEM 升级接口相关的函数和数据结构的说明。

.. function:: int32_t lionOtaOemInit(void)

   智能ECU初始化。

   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaOemDeinit(void)

   智能ECU反初始化。

   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaRegisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb)

   注册升级进度的回调接口。

   :param upgradeProgressCb: 升级进度的回调接口
   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaUnregisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb)

   反注册升级进度的回调接口。

   :param upgradeProgressCb: 升级进度的回调接口
   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaRegisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb)

   注册升级结果的回调接口。

   :param upgradeResultCb: 升级结果的回调接口
   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaUnregisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb)

   反注册升级结果的回调接口。

   :param upgradeResultCb: 升级结果的回调接口
   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaDoUpgrade(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const ADM_SYSI4UCL_IMAGE_INFO_T* pstImageInfo, const int32_t iImageInfoCount)

   执行智能ECU的升级。

   :param pstEcuId: 升级对象的标识
   :param pstImageInfo: 升级包信息的结构体数组首地址
   :param iImageInfoCount: 升级包信息的结构体数组长度
   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaGetUpgradeProgress(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, int32_t* iProgress)

   查询智能ECU的升级进度。

   :param pstEcuId: 升级对象的标识
   :param iProgress: 升级进度，范围[0-100]
   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaGetUpgradeResult(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, int32_t* iResult)

   查询智能ECU的升级结果。

   :param pstEcuId: 升级对象的标识
   :param iResult: 0:成功，100:分区切换失败，其他:失败
   :return: 0:成功，非0:失败
   :note: 错误代码由零件供应商提供。

.. function:: int32_t lionOtaGetCurrentSlot(void)

   获取切换分区标志位。

   :return: 0:A_SLOT, 1:B_SLOT, 其他:失败
   :note: 错误代码由零件供应商提供。

.. function:: bool lionOtaSetChangeSectionSlot(void)

   设置切换分区标志位。

   :return: true:成功，false:失败
   :note: 错误代码由零件供应

.. function:: void lionOtaUpdateAndReboot()

   :brief: 重启切换分区
   :warning: 同步接口
   :return: none
   :note: 错误的代码定义，由零件供应商提供

.. function:: int32_t lionOtaDidRead(pstEcuId, did, data, dataLen)

   :brief: 获取零件版本信息
   :warning: 同步接口
   :param pstEcuId: [IN] const ADM_SYSI4UCL_OEM_ECU_ID_T* 升级对象的标识信息
   :param did: [IN] const int32_t 待读取的DID
   :param data: [IN/OUT] int8_t[] 读出的DID信息
   :param dataLen: [IN/OUT] const uint32_t DID信息长度
   :return: int32_t 0:Successed，None-0:Failed
   :note: 错误的代码定义，由零件供应商提供   
