/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_upgrade_result_calculate.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wswitch-enum"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wold-style-cast"
#pragma GCC diagnostic ignored "-Wstack-protector"
#pragma GCC diagnostic ignored "-Wstrict-overflow"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wpedantic"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_proxy.h"

#pragma GCC diagnostic pop

#include "upgradehistory.hpp"
#include <iostream>
#include <assert.h>

inline bosch::bsw::swupdate::com::UpgradeResultType cmUpgradeResultType2UpgradeResultType(CM_UpgradeResultType cmUpgradeResult)
{
    // we define swupdate::com::UpgradeResultType the same as ucmm_types.hadl, it is ok to cast it directly
    return static_cast<bosch::bsw::swupdate::com::UpgradeResultType>(cmUpgradeResult);
}

inline bosch::bsw::swupdate::com::UpgradeResultVectorType cmUpgradeResultVectorType2UpgradeResultVectorType(const UpgradeResultVectorType& result)
{
    bosch::bsw::swupdate::com::UpgradeResultVectorType v;
    for (auto& it : result) {
        v.push_back(cmUpgradeResultType2UpgradeResultType(it));
    }
    return v;
}

int main()
{
    bosch::bsw::swupdate::com::UpgradeResultType result;
    // idle case 1
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kIdle};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "idle case 1: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kIdle);
    }

    // idle case 2
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kIdle};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "idle case 2: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kIdle);
    }

    // idle case 3
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "idle case 3: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kIdle);
    }

    // installing case 1
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kInstallFailed, CM_UpgradeResultType::kInstallFailed, CM_UpgradeResultType::kInstalling};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 1: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 2
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kInstalling, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 2: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 3
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferring, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 3: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 4
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferSucceed, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 4: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 5
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferSucceed, CM_UpgradeResultType::kPreInstalling, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 5: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 6
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferSucceed, CM_UpgradeResultType::kPreInstallSucceed, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 6: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 7
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kInstalling};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 7: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 8
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferring};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 8: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 9
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferSucceed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 9: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 10
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferSucceed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 10: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 11
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstalling};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 11: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // installing case 12
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallSucceed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "installing case 12: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstalling);
    }

    // finish case 1
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kInstallSucceed, CM_UpgradeResultType::kInstallSucceed, CM_UpgradeResultType::kInstallSucceed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "finish case 1: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstallSucceed);
    }

    // finish case 2
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kActivating, CM_UpgradeResultType::kActivating, CM_UpgradeResultType::kCloning};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "finish case 2: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstallSucceed);
    }

    // finish case 3
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kVerifying};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "finish case 3: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kInstallSucceed);
    }

    // failed case 1
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kInstallFailed, CM_UpgradeResultType::kInstallFailed, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "failed case 1: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kOtherFailures);
    }

    // failed case 2
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "failed case 2: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kOtherFailures);
    }

    // failed case 3
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kTransferFailed, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "failed case 3: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kOtherFailures);
    }

    // failed case 4
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "failed case 4: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kOtherFailures);
    }

    // failed case 5
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kInstallSucceed, CM_UpgradeResultType::kTransferFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "failed case 5: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kOtherFailures);
    }

    // preinstall failed case 1
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kPreInstallFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "preinstall failed case 1: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kPreInstallFailed);
    }

    // preinstall failed case 2
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kIdle, CM_UpgradeResultType::kIdle};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "preinstall failed case 2: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kPreInstallFailed);
    }

    // preinstall failed case 3
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kTransferFailed, CM_UpgradeResultType::kTransferFailed};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "preinstall failed case 3: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kPreInstallFailed);
    }

    // preinstall failed case 4
    {
        std::ostringstream ss;
        UpgradeResultVectorType cm_rs{CM_UpgradeResultType::kPreInstallFailed, CM_UpgradeResultType::kTransferFailed, CM_UpgradeResultType::kInvalid};
        bosch::bsw::swupdate::com::UpgradeResultVectorType rs = cmUpgradeResultVectorType2UpgradeResultVectorType(cm_rs);
        result = calculateUpgradeResult(rs);
        ss << result;
        std::cout << "preinstall failed case 4: " << ss.str() << std::endl;
        assert(result == bosch::bsw::swupdate::com::UpgradeResultType::kPreInstallFailed);
    }

    return 0;
}
