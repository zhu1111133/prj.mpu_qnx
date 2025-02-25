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

/// @file         src/app/lionDemo/Executable/src/Upgrader.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#ifndef UPGRADER_HPP
#define UPGRADER_HPP

#include <cstdint>
#include <string>

extern "C" {
#include "lion_ota_oemUpgrade_if.h"
};


class Upgrader
{
public:
    Upgrader();

    void start();
    void monitor();
    void stop();

    void getResult();
    void reboot();

    void updateJson() const;

    int32_t upgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress) const;
    int32_t upgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result) const;

    static int32_t static_UpgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress);
    static int32_t static_UpgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result);
    inline const char* logComponentName() const { return "Upgrader"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
private:
    bool init();
    static Upgrader* instance;
    mutable uint32_t m_progress{0};
    ADM_SYSI4UCL_OEM_ECU_ID_T ecuId = {1, 2, 3, 4};
    bool m_stop{false};
    mutable std::string m_result{""};
    mutable int m_int_result;
};

#endif  //UPGRADER_HPP
