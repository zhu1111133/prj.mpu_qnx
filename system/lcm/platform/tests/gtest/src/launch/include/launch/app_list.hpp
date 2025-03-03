#ifndef GTEST_SRC_PM_APP_LIST_HPP
#define GTEST_SRC_PM_APP_LIST_HPP

#include <string>

#include "launch/soc_mode_bit_helper.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "app_state/AppState_Enum.hpp"

namespace stm
{
namespace launch
{

constexpr const uint32_t kInitDoneTimeoutVal = 1; // 1ms

static const std::map<std::string, AppName> g_appName2EnumMap
{
    {"Thermal",         AppName::THERMAL},
    {"Exe_EvM",         AppName::EXE_EVM},
    {"Exe_PkgManager",  AppName::EXE_PKG_MANAGER},
};

static const std::map<AppName, uint32_t> g_appAvailableSocModesMap
{
    {AppName::THERMAL,          IN_NORMAL | IN_DV | IN_EOL | IN_CF},
    {AppName::EXE_EVM,          IN_NORMAL | IN_HOL | IN_HIL | IN_DV | IN_CF | IN_EOL},
    {AppName::EXE_PKG_MANAGER,  IN_NORMAL | IN_SWUPDATE | IN_CF},
};

}  // namespace launch
}  // namespace stm


#endif // GTEST_SRC_PM_APP_LIST_HPP
