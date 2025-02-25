#ifndef _TRIGGEROUT_ECUSTATENOTIFIER_PROXY_H_
#define _TRIGGEROUT_ECUSTATENOTIFIER_PROXY_H_  /*PRQA S 5003 ++*/

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/future.h"
#include <ara/com/types.h>
#include <ara/common/mock_aracomproxybase.h>


namespace ara{
namespace sm{
    using ClientIDType = enum class ClientIDType:uint8_t {
                            kClientInvalid = 0U,
                            /**********************************************
                             * reserved
                             */
                            kDiagnosticClient = 1U,
                            /**********************************************
                             * Diagnostic Client
                             */
                            kDOIPClient = 2U,
                            /**********************************************
                             * DOIP Client
                             */
                            kOTAClient = 3U,
                            /**********************************************
                             * OTA Client
                             */
                            kClientIDReserved = 0xFFU
                        };

using McuModeType = enum class McuModeType:uint8_t {
                        kMcuModeNormal = 0U,
                        /**********************************************
                        * Mcu normal mode
                        */
                        kMcuModeBootloader = 1U,
                        /**********************************************
                        * Mcu bootloader mode
                        */
                        kMcuModeSentry = 2U,
                        /**********************************************
                        * Mcu sentry mode
                        */
                        kMcuModeReserved = 0xFFU
                    };

using SysModeGetResult = enum class SysModeGetResult:uint8_t {
                            kEcuSyncInit = 0U,
                            kEcuSyncOnGoing = 1U,
                            /**********************************************
                             * SysMode request was on going
                             */
                            kEcuSyncSuccess = 2U,
                            /**********************************************
                             * SysMode request was executed successfully
                             */
                            kEcuSyncfailed = 3U,
                            /**********************************************
                             * SysMode request was failed
                             */
                            kInvalid = 0xFFU
                        };

using SysModeType = enum class SysModeType:uint8_t {
                        kSysModeNormal = 0U,
                        /**********************************************
                        * SysMode Normal
                        */
                        kSysModeHOL = 1U,
                        /**********************************************
                        * SysMode HOL
                        */
                        kSysModeHIL = 2U,
                        /**********************************************
                        * SysMode HIL
                        */
                        kSysModeSWUpdate = 3U,
                        /**********************************************
                        * SysMode SWUpdate
                        */
                        kSysModeDV = 4U,
                        /**********************************************
                        * SysMode DV
                        */
                        kSysModeCF = 5U,
                        /**********************************************
                        * SysMode CF
                        */
                        kSysModeEOL = 6U,
                        /**********************************************
                        * SysMode EOL
                        */
                        kSysModeRCM = 7U,
                        /**********************************************
                        * SysMode RCM
                        */
                        kSysModeInvalid = 0xFEU,
                        /**********************************************
                        * SysMode InValid
                        */
                        kSysModeReserved = 0xFFU
                    };
using EcuStateNotifierType = struct EcuStateNotifierType {
                                ara::sm::SysModeType MasterSocSysMode;
                                ara::sm::SysModeGetResult MasterSocSysModeGetRet;
                                ara::sm::SysModeType SlaveSocSysMode;
                                ara::sm::SysModeGetResult SlaveSocSysModeGetRet;
                                ara::sm::McuModeType MasterMcuMode;
                                ara::sm::SysModeGetResult MasterMcuModeGetRet;
                                ara::sm::McuModeType SlaveMcuMode;
                                ara::sm::SysModeGetResult SlaveMcuModeGetRet;
                                ara::sm::ClientIDType RequestClientID;
                            };

namespace proxy{

class Mock_EcuStateNotifier
{
public:
    MOCK_METHOD(ara::core::Future<ara::sm::EcuStateNotifierType>, Get, ());
};

class TriggerOut_EcuStateNotifierProxy : public ara::common::AraComProxyBase
{
private:
    static TriggerOut_EcuStateNotifierProxy& getInstance()
    {
        static TriggerOut_EcuStateNotifierProxy sInstance;
        return sInstance;
    };

public:
    TriggerOut_EcuStateNotifierProxy() = default;
    explicit TriggerOut_EcuStateNotifierProxy(HandleType type)
    {
        std::ignore = type;
    }

    static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        std::ignore = insIden;
        using HandleType = ara::common::AraComProxyBase::HandleType;
        std::vector<HandleType> handlers{HandleType(insIden)};
        return ara::core::Result(std::move(handlers));
        // return getInstance().FindServiceImpl();
    }

    // MOCK_METHOD(ara::core::Future<ara::sm::EcuStateNotifierType>, EcuStateNotifier, ());
    Mock_EcuStateNotifier EcuStateNotifier;
};
}   // proxy
}   // sm
}   // ara

#endif  // _TRIGGEROUT_ECUSTATENOTIFIER_PROXY_H_