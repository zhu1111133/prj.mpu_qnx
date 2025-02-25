/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/lionDemo/Executable/src/Upgrader.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#include "Upgrader.hpp"
#include "logcontextcapturer.hpp"
#include <fstream>

Upgrader* Upgrader::instance = nullptr;

static std::map<int32_t,std::string> errorMap{
    {0, "升级成功"},
    {1, "空闲状态"},
    {2, "升级中"},
    {3, "等待重启"},
    {4, "数据备份"},
    {-1, "常规失败"},
    {-2, "升级失败：升级包路径不存在"},
    {-3, "升级失败：升级包验证失败"},
    {-4, "升级失败：升级包解压失败"},
    {-5, "升级失败：升级存储空间不足"},
    {-6, "升级失败：升级分区切换失败"},
    {-7, "升级失败：升级包还原失败"},
    {-8, "升级失败：前置升级状态不满足"},
    {-9, "升级失败：升级配置信息解析失败"},
    {-10, "升级失败：代码内部逻辑失败"},
    {-11, "升级失败：无法进入升级模式"},
    {-12, "升级失败：升级包传输失败"},
    {-13, "升级失败：激活失败"},
    {-14, "升级失败：自动回滚失败"},
    {-15, "升级失败：自动回滚成功"},
    {-16, "升级失败：无法退出升级模式"},
};

Upgrader::Upgrader()
{
}

void Upgrader::start()
{

    if (!init())
    {
        return;
    }

    int32_t upgradeResult = 0;

    if (lionOtaGetUpgradeResult(&ecuId,&upgradeResult) != 0)
    {
        ErrorL << "lionOtaGetUpgradeResult Error ";
        return;
    }
    else
    {

        if (upgradeResult != 2)
        {
            InfoL << "Current state is not UPGRADING ,start upgrade";
            char zipPath[256] = {"/ota/update.zip"};
            char rsaPath[256] = {"/ota/update.rsa"};

            ADM_SYSI4UCL_IMAGE_INFO_T imageInfoArray[2];
            imageInfoArray[0].imagePath = (int8_t*)zipPath;
            imageInfoArray[0].eType = ADM_SYSI4UCL_IMAGE_TYPE_ZIP;

            imageInfoArray[1].imagePath = (int8_t*)rsaPath;
            imageInfoArray[1].eType = ADM_SYSI4UCL_IMAGE_TYPE_RSA;


            if (lionOtaDoUpgrade(&ecuId, imageInfoArray, 2) != 0)
            {
                ErrorL << "lionOtaDoUpgrade Error";
                return;
            }
        }
        else
        {
            ErrorL << "Current state is UPGRADING,can't start upgrade " << upgradeResult;
        }
//        if (upgradeResult == 1)
//        {
//            InfoL << "Current state is IDLE,start upgrade";
//            char zipPath[256] = {"/ota/update.zip"};
//            char rsaPath[256] = {"/ota/update.rsa"};
//
//            ADM_SYSI4UCL_IMAGE_INFO_T imageInfoArray[2];
//            imageInfoArray[0].imagePath = (int8_t*)zipPath;
//            imageInfoArray[0].eType = ADM_SYSI4UCL_IMAGE_TYPE_ZIP;
//
//            imageInfoArray[1].imagePath = (int8_t*)rsaPath;
//            imageInfoArray[1].eType = ADM_SYSI4UCL_IMAGE_TYPE_RSA;
//
//
//            if (lionOtaDoUpgrade(&ecuId, imageInfoArray, 2) != 0)
//            {
//                ErrorL << "lionOtaDoUpgrade Error";
//                return;
//            }
//        }
//        else
//        {
//            ErrorL << "Current state is not IDLE,can't start upgrade " << upgradeResult;
//        }
    }




}
void Upgrader::stop()
{
    InfoL << "stop";
    m_stop = true;
    lionOtaOemDeinit();
}
int32_t Upgrader::upgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress) const
{
    std::ignore = pstEcuId;
    InfoL << "Progress: " << progress;
    m_progress = progress;

    updateJson();

    return 0;
}

int32_t Upgrader::upgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result) const
{
    std::ignore = pstEcuId;
    m_int_result = result;


    updateJson();
    return 0;
}
int32_t Upgrader::static_UpgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress)
{
    if(instance)
    {
        return instance->upgradeProgressCallback(pstEcuId, progress);
    }
    return -1;
}
int32_t Upgrader::static_UpgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result)
{
    if(instance)
    {
        return instance->upgradeResultCallback(pstEcuId, result);
    }
    return -1;
}

void Upgrader::monitor()
{
    if (!init())
    {
        return;
    }
    while(!m_stop)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}
bool Upgrader::init()
{

    instance = this;

    if (lionOtaOemInit() != 0)
    {
        ErrorL << "lionOtaOemInit failed";
        return false;
    }

    if (lionOtaRegisterUpgradeProgressCallback(&Upgrader::static_UpgradeProgressCallback) != 0)
    {
        ErrorL << "lionOtaRegisterUpgradeResultCallback failed";
        return false;
    }

    if (lionOtaRegisterUpgradeResultCallback(&Upgrader::static_UpgradeResultCallback) != 0)
    {
        ErrorL << "lionOtaRegisterUpgradeResultCallback failed";
        return false;
    }


    int8_t data[256] = {0};
    const uint32_t dataLen = sizeof(data);

    std::map<uint32_t,std::string> did_map {
        {0xF180, "BootLoader软件版本号"},
        {0xF187, "整车厂定义零件号"},
        {0xF189, "整车厂ECU软件版本号"},
        {0xF089, "整车厂ECU硬件版本号"},
        {0xF013, "整车厂定义软件零件号"},
        {0xF18A, "供应商代码"},
        {0xF18C, "ECU 序列号"},
        {0xF190, "车辆识别号"},

    };

    for (const auto& pair : did_map) {
        if (lionOtaDidRead(&ecuId, pair.first, data, dataLen) != 0)
        {
            ErrorL  << "Read "<< std::hex << pair.first <<  " HardWareVersion Error";
            return false;
        }
        else
        {
            InfoL << "Read "<< std::hex <<  pair.first <<   " :" <<pair.second << data;
        }
    }
    return true;
}

void Upgrader::getResult()
{
    instance = this;

    if (lionOtaOemInit() != 0)
    {
        ErrorL << "lionOtaOemInit failed";
        return;
    }

    int32_t upgradeResult = 0;

    if (lionOtaGetUpgradeResult(&ecuId,&upgradeResult) != 0)
    {
        ErrorL << "lionOtaGetUpgradeResult Error ";
        return;
    }
    int32_t progress = 0;
    if (lionOtaGetUpgradeProgress(&ecuId,&progress) != 0)
    {
        ErrorL << "lionOtaGetUpgradeProgress Error ";
        return;
    }

    m_int_result = upgradeResult;
    m_progress = progress;

    updateJson();


}
void Upgrader::updateJson() const
{
    switch(m_int_result)
    {
    case 0:
        InfoL << "SUCCEED";
        m_result = "success";
        break;
    case 1:
        InfoL << "IDLE";
        m_result = "idle";
        break;
    case 2:
        InfoL << "UPGRADING";
        m_result = "upgrading";
        break;
    case 3: // 写入成功等待重启
        m_result = "upgrading";
        WarnL << "WRITEDONE: trigger a reboot";
        lionOtaUpdateAndReboot();
        break;
    default:
        m_result = "fail";

        if (errorMap.count(m_int_result) != 0) {

            ErrorL << "Notify Error: " << errorMap[m_int_result];
        }
        else {
            ErrorL << "need defined in " << __builtin_FILE() <<  m_int_result;
        }
        break;
    }

    std::string jsonString = "{\"result\":\"" + m_result +
                             "\",\"percent\":\"" + std::to_string(m_progress) +
                             "\",\"reason\":\"" + errorMap[m_int_result] + "\"}\n";

    std::ofstream outFile("/ota/bsw/log/result.json");

    if (outFile.is_open()) {
        outFile << jsonString;
        outFile.close();
    } else {
        std::cerr << "无法打开文件进行写入" << std::endl;
    }
}
void Upgrader::reboot()
{
    instance = this;
    lionOtaUpdateAndReboot();
}
