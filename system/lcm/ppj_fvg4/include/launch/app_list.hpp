#ifndef INLCUDE_PM_APP_LIST_HPP
#define INLCUDE_PM_APP_LIST_HPP

#include <string>

#include "launch/soc_mode_bit_helper.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "app_state/AppState_Enum.hpp"


namespace stm
{
namespace launch
{

constexpr const uint32_t kInitDoneTimeoutVal = 180 * 1000u; // 180s

static const std::map<std::string, AppName> g_appName2EnumMap
{
// #ifdef ECU_EP_MASTER
//     {"Exe_MDiag",       AppName::EXE_DIAG},
// #endif
//     {"Thermal",         AppName::THERMAL},
//     {"Exe_EvM",         AppName::EXE_EVM},
//     {"Exe_SecManager",  AppName::EXE_SEC_MANAGER},
    {"ESME",            AppName::ESME},
//     {"Exe_PkgManager",  AppName::EXE_PKG_MANAGER},
    {"Self",            AppName::SELF},                 // used for empty set case
};

static const std::map<AppName, uint32_t> g_appAvailableSocModesMap
{
    // {AppName::EXE_DIAG,         IN_NORMAL | IN_SWUPDATE | IN_HOL | IN_HIL | IN_DV | IN_CF | IN_EOL},
    // {AppName::THERMAL,          IN_NORMAL | IN_DV | IN_EOL | IN_CF},
    // {AppName::EXE_EVM,          IN_NORMAL | IN_HOL | IN_HIL | IN_DV | IN_CF | IN_EOL},
    // {AppName::EXE_SEC_MANAGER,  IN_NORMAL | IN_DV | IN_EOL | IN_SWUPDATE | IN_CF},
       {AppName::ESME,             IN_NORMAL | IN_CF | IN_HOL | IN_HIL },
    // {AppName::EXE_PKG_MANAGER,  IN_NORMAL | IN_SWUPDATE | IN_CF},
};

}  // namespace launch
}  // namespace stm


#endif // INLCUDE_PM_APP_LIST_HPP
