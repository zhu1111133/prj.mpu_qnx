//
// Created by xqu7sgh on 6/21/24.
//

#ifndef SWUPDATE_UPGRADEREQUESTER_H
#define SWUPDATE_UPGRADEREQUESTER_H

#include "lion_ota_oemUpgrade_if.h"
#include "errorcode.hpp"

namespace bosch
{
namespace bsw
{
namespace lionliteapp
{
using swupdate::com::ErrorCode;

enum class SlotMode : UInt8 {
    SLOT_A,
    SLOT_B,
    SLOT_MAX,
};

class UpgradeRequester
{
public:
    // 获取单例实例的方法
    static UpgradeRequester& getInstance()
    {
        static UpgradeRequester instance;
        return instance;
    }
    ~UpgradeRequester()
    {
        deinit();
    }
    // 删除拷贝构造函数和赋值运算符，以确保单例模式
    UpgradeRequester(const UpgradeRequester&) = delete;
    UpgradeRequester& operator=(const UpgradeRequester&) = delete;

    // 实例方法定义
    ErrorCode init();
    ErrorCode deinit();
    /**
     * 1. 升级进度取值范围是 0-100 的正向递增，不可逆向，相同进度不可重复调用；
     * 2. 升级过程中若长时间（1min）无进度，默认超时，走升级失败结束流程；
     * 3. 升级过程中若长时间无结果反馈，默认超时，走升级失败结束流程，超时时间由零件升级时长决定
     * @param upgradeProgressCb
     * @return 0:Successed，None-0:Failed
     */
    ErrorCode registerUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb);
    /**
     *
     * @param upgradeProgressCb
     * @return 升级结果状态值，0 代表升级成功；非 0 则认为失败，升级失败的具体错误码可由 ADCC/FCM Upgrade 模块进一
步定义。
     */
    ErrorCode unregisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb);
    ErrorCode registerUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb);
    ErrorCode unregisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb);
    /**
     * 此接口属于异步接口，升级进度和升级结果需要通过进度和结果回调接口通知。
     * @param pstEcuId
     * @param imagePath
     * @return
     */
    ErrorCode doUpgrade(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId,  const ADM_SYSI4UCL_IMAGE_INFO_T* pstImageInfo, const Int32 iImageInfoCount);
    ErrorCode getUpgradeProgress(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, Int32* iProgress, ADM_SYSI4UCL_OEM_ECU_ID_T* outEcuId = nullptr);
    ErrorCode getUpgradeResult(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, Int32* iResult, ADM_SYSI4UCL_OEM_ECU_ID_T* outEcuId = nullptr);
    /**
     * 系统当前 slot ID 信息。
     *   0 表示当前系统在 A slot，
     *   1 表示当前系统在 B slot，
     *   其它值表示异常，该函数执行失败。
     * @return
     */
    SlotMode getCurrentSlot();
    /**
     * 此接口无参数，默认切换到非运行面，例如：当前运行在 A 面，调用此接口后，默认切换到 B 面;
     * @return
     */
    bool setChangeSectionSlot();
    /**
     * 当 installer 调用 ADCC/FCM Upgrade 接口后，ADCC/FCM 需要执行系统重启，切换分区的操作；
     */
    void updateAndReboot();
    ErrorCode didRead(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId,
                      const Int32 did,
                      Int8 data[],
                      const UInt32 dataLen);
    inline const char* logComponentName() const { return "Requester"; }
private:
    UpgradeRequester();
    void progressAndResultMonitor();
    void notifyResult(Int32 result);

    std::thread m_monitorThread;
    std::atomic<bool> m_running{false};
    std::atomic<Int32> m_notify{0};
    std::mutex m_callbackMutex;
    ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F m_progressCallback{nullptr};
    ADM_SYSI4UCL_UPGRADE_RESULT_CB_F m_resultCallback{nullptr};
    Int32 m_lastProgress{-1};
    Int32 m_lastResult{-1};
    static const UInt32 m_MaxRetryCount{200};
};
}  // namespace lionliteapp
}  // namespace bsw
}  // namespace bosch
#endif  //SWUPDATE_UPGRADEREQUESTER_H
