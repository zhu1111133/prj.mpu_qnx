#ifndef COMMON_GLOBAL_CONFIG_HPP_
#define COMMON_GLOBAL_CONFIG_HPP_
#include <cstdint>
#include <type_traits>

namespace stm
{

/* here is MCU reset type define
    typedef enum
    {
        RBW3SYSMGR_RXSIGVAL_ECU_SOFT_RESET = 0x00,
        RBW3SYSMGR_RXSIGVAL_ECU_HARD_RESET = 0x01,
        RBW3SYSMGR_RXSIGVAL_ECU_KEY_OFFON_RESET = 0x02,
        RBW3SYSMGR_RXSIGVAL_ECU_CUSTOM_RESET = 0x03,
        RBW3SYSMGR_RXSIGVAL_ECU_RESET_NUM
    }rbW3SysMgr_RxSiganl_EcuResetType;
*/
/*reset type */
constexpr const uint8_t HARD_RESET = 0x01;  /*PRQA S 2300 */
constexpr const uint8_t SOFT_RESET = 0x00;  /*PRQA S 2300 */
constexpr const uint8_t INVALID_RESET = 0xFF;   /*PRQA S 2300 */

/*postrun timeout value*/
constexpr const uint32_t kPostRunTimeoutValue = 7 * 1000uL; /*PRQA S 2300 */
/*prepare shutdown timeout value*/
constexpr const uint32_t kPrepareShutdownTimeoutValue = 10 * 1000uL;    /*PRQA S 2300 */
/*machine FG shutdown timeout value*/
// constexpr const uint32_t kMachineFGShutdownTimeoutValue = 4 * 1000uL;   /*PRQA S 2300 */
constexpr const uint32_t kMachineFGShutdownTimeoutValue = 14 * 1000uL;   /*PRQA S 2300 */
constexpr const uint32_t kP2StartTimeoutValue = 2 * 1000uL;   /*PRQA S 2300 */

/*parameter update result timeout value*/
constexpr const uint32_t kParameterUpdateTimeoutValue = 4 * 1000uL; /*PRQA S 2300 */
/*ecu mode sync timeout value*/
constexpr const uint32_t kEcuModeSyncTimeoutValue = 60 * 1000uL;    /*PRQA S 2300 */
template<typename ENUM, typename RET = typename std::underlying_type<ENUM>::type>
inline constexpr RET Enum2Int(ENUM const value)     /*PRQA S 2000*/
{
    return static_cast<RET>(value);
}

struct FunctionGroupCommon
{
    static constexpr const char * OFF = "Off";
};

struct FunctionGroupMachineFG
{
    static constexpr const char *NAME = "MachineFG";
};
struct FunctionGroupMachineFGState
{
    static constexpr const char *SHUTDOWN   = "Shutdown";    ///< MachineFG by shutdown of the system.
    static constexpr const char *SHUTDOWNOS = "ShutdownOS";  ///< MachineFG by shutdown OS of the system.
};

struct FunctionGroupPlatformFG
{
    static constexpr const char *NAME = "PlatformFG";
};

struct FunctionGroupPlatformState
{
    static constexpr const char *STM_PLATFORMFUNCTIONGROUP_ON     = "On";
    static constexpr const char *STM_PLATFORMFUNCTIONGROUP_VERIFY = "Verify";
};

struct FunctionGroupSysModeFG
{
    static constexpr const char *NAME = "SysModeFG";
};
struct FunctionGroupSysModeFGState
{
    static constexpr const char *ON = "On";
    static constexpr const char *HIL = "HIL";  ///< HIL Mode.
    static constexpr const char *HOL = "HOL";  ///< HIL Mode.
    static constexpr const char *RUNNING = "kRunning";  ///< FG is Running.In VRTE it is the state once FG is started by EXM
    static constexpr const char *UPDATE   = "kUpdate";  ///< FG is being updated by UCM
    static constexpr const char *SWUPDATE = "SWUpdate";  ///< FG is being updated by UCM
    static constexpr const char *DV       = "DV";  ///
    static constexpr const char *CF       = "CF";  ///
    static constexpr const char *EOL      = "EOL";  ///
    static constexpr const char *RCM      = "RCM";  ///
    static constexpr const char *VERIFY = "Verify";  ///< FG is being verified by UCM after update
    static constexpr const char *CALIBRATE = "Calibrate";  ///< FG is in state calibrate
};

struct FunctionGroupHlAppFG
{
    static constexpr const char *NAME = "HLAppFG";
};
struct FunctionGroupHlAppFGState
{
    static constexpr const char *ON = "On";
    // ADAPTIVE AUTOSAR 19-11 specification defines following default Function Group States
    static constexpr const char *HIL = "HIL";  ///< HIL Mode.
    static constexpr const char *HOL = "HOL";  ///< HIL Mode.
    static constexpr const char *RUNNING = "kRunning";  ///< FG is Running.In VRTE it is the state once FG is started by EXM
    static constexpr const char *UPDATE   = "kUpdate";  ///< FG is being updated by UCM
    static constexpr const char *SWUPDATE = "SWUpdate";  ///< FG is being updated by UCM
    static constexpr const char *DV       = "DV";  ///
    static constexpr const char *CF       = "CF";  ///
    static constexpr const char *EOL      = "EOL";  ///
    static constexpr const char *RCM      = "RCM";  ///
    static constexpr const char *VERIFY = "Verify";  ///< FG is being verified by UCM after update
    static constexpr const char *CALIBRATE = "Calibrate";  ///< FG is in state calibrate
};

} // namespace stm
#endif // COMMON_GLOBAL_CONFIG_HPP_
