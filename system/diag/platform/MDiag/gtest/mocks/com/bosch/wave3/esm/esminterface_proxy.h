#ifndef COM_BOSCH_WAVE3_ESM_ESMINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_ESM_ESMINTERFACE_PROXY_INCLUDED

#include <cstdint>
#include "ara/com/types.h"
#include "ara/core/future.h"
#include "ara/core/vector.h"
#include "ara/core/string.h"
#include "ara/common/mock_aracomproxybase.h"
#include "gmock/gmock.h"

using string = ara::core::String;
using EfuseStatus = enum class EfuseStatus:uint8_t {
                        NONE_EFUSE = 0U,
                        EFUSE = 1U
                        };
using vector_uint8_t = ara::core::Vector<uint8_t>;
using vector_uint32_t = ara::core::Vector<uint32_t>;

using EsmResult = enum class EsmResult:uint8_t {
                    SUCCESS = 0U,
                    TEST_MODE_NOT_SUPPORT = 0x81U,
                    INVALID_PORT_ID = 0x82U,
                    INVALID_PORT_SPEED = 0x83U,
                    FAIL = 0xFFU
                };
using vector_EsmResult = ara::core::Vector<EsmResult>;


using FwUpdateCode = enum class FwUpdateCode:uint8_t {
                        NORMAL = 0U,
                        IN_PROGRESS,
                        COMPLETE_WAIT_FOR_REBOOT,
                        FW_FILE_NOT_FOUND,
                        FW_FILE_OPERATION_ERROR,
                        FW_FILE_READ_ERROR,
                        FW_FILE_SIZE_ERROR,
                        GENERIC_ERROR
                    };
using FwUpdateState = struct FwUpdateState {
                        FwUpdateCode state;
                        uint8_t percent;
                    };

using PortMode = enum class PortMode:uint8_t {
                    SLAVE = 0U,
                    MASTER = 1U
                };
using vector_PortMode = ara::core::Vector<PortMode>;

using PortSpeed = enum class PortSpeed:uint8_t {
                    SPEED_10M = 0U,
                    SPEED_100M = 1U,
                    SPEED_1G = 2U,
                    SPEED_10G = 3U
                };
using vector_PortSpeed = ara::core::Vector<PortSpeed>;

namespace com
{
namespace bosch
{
namespace wave3
{
namespace esm
{  /** Output structure for GetEsmSwitchFwVersion. **/
    using OutputGetEsmSwitchFwVersion = struct OutputGetEsmSwitchFwVersion {
        string switchFwVer;
    };
    /** Output structure for GetSwitchEfuseStatus. **/
    using OutputGetSwitchEfuseStatus = struct OutputGetSwitchEfuseStatus {
        EfuseStatus status;
    };
    /** Output structure for GetPortLinkStatus. **/
    using OutputGetPortLinkStatus = struct OutputGetPortLinkStatus {
        vector_uint8_t status;
    };
    /** Output structure for GetPortCurSqiValue. **/
    using OutputGetPortCurSqiValue = struct OutputGetPortCurSqiValue {
        vector_uint8_t sqi;
    };
    /** Output structure for GetPortMinSqiValue. **/
    using OutputGetPortMinSqiValue = struct OutputGetPortMinSqiValue {
        vector_uint8_t sqi;
    };
    /** Output structure for GetPortPolarityStatus. **/
    using OutputGetPortPolarityStatus = struct OutputGetPortPolarityStatus {
        vector_uint8_t status;
    };
    /** Output structure for GetPortMode. **/
    using OutputGetPortMode = struct OutputGetPortMode {
        vector_uint8_t mode;
    };
    /** Output structure for SetPortMode. **/
    using OutputSetPortMode = struct OutputSetPortMode {
        vector_EsmResult result;
    };
    /** Output structure for GetPortSpeed. **/
    using OutputGetPortSpeed = struct OutputGetPortSpeed {
        vector_uint8_t speed;
    };
    /** Output structure for SetPortSpeed. **/
    using OutputSetPortSpeed = struct OutputSetPortSpeed {
        vector_EsmResult result;
    };
    /** Output structure for GetPortTestMode. **/
    using OutputGetPortTestMode = struct OutputGetPortTestMode {
        vector_uint8_t mode;
    };
    /** Output structure for SetPortTestMode. **/
    using OutputSetPortTestMode = struct OutputSetPortTestMode {
        vector_EsmResult result;
    };
    /** Output structure for GetPortLineStatus. **/
    using OutputGetPortLineStatus = struct OutputGetPortLineStatus {
        vector_uint8_t status;
    };
    /** Output structure for GetPortDropPktNum. **/
    using OutputGetPortDropPktNum = struct OutputGetPortDropPktNum {
        vector_uint32_t pktNum;
    };
    /** Output structure for EnableTcpdump. **/
    using OutputEnableTcpdump = struct OutputEnableTcpdump {
        EsmResult result;
    };
    /** Output structure for DisableTcpDump. **/
    using OutputDisableTcpDump = struct OutputDisableTcpDump {
        EsmResult result;
    };
    /** Output structure for EnableSwitchPortMirror. **/
    using OutputEnableSwitchPortMirror = struct OutputEnableSwitchPortMirror {
        EsmResult result;
    };
    /** Output structure for DisableSwitchPortMirror. **/
    using OutputDisableSwitchPortMirror = struct OutputDisableSwitchPortMirror {
        EsmResult result;
    };
    /** Output structure for GetPortMibStatistics. **/
    using OutputGetPortMibStatistics = struct OutputGetPortMibStatistics {
        vector_uint32_t mib;
    };
    /** Output structure for GetMgbe0_0WorkState. **/
    using OutputGetMgbe0_0WorkState = struct OutputGetMgbe0_0WorkState {
        EsmResult result;
    };
    /** Output structure for ReadSwitchReg. **/
    using OutputReadSwitchReg = struct OutputReadSwitchReg {
        uint32_t regVal;
    };
    /** Output structure for WriteSwitchReg. **/
    using OutputWriteSwitchReg = struct OutputWriteSwitchReg {
        EsmResult result;
    };
    /** Output structure for ReadPhyReg. **/
    using OutputReadPhyReg = struct OutputReadPhyReg {
        uint32_t regVal;
    };
    /** Output structure for WritePhyReg. **/
    using OutputWritePhyReg = struct OutputWritePhyReg {
        EsmResult result;
    };
    /** Output structure for EthWildcardCmd. **/
    using OutputEthWildcardCmd = struct OutputEthWildcardCmd {
        string rsp;
    };
    /** SwitchFwUpdate is a fire-and-forget method. **/
    /** Output structure for GetSwitchFwUpdateState. **/
    using OutputGetSwitchFwUpdateState = struct OutputGetSwitchFwUpdateState {
        FwUpdateState updateState;
    };

namespace proxy
{

class Mock_FindService
{
public:
    using HandleType = ara::common::AraComProxyBase::HandleType;
    MOCK_METHOD(ara::core::Result<std::vector<HandleType>>, FindService, (ara::com::InstanceIdentifier insIden));
};

class EsmInterfaceProxy : public ara::common::AraComProxyBase
{
private:
    static EsmInterfaceProxy& getInstance()
    {
        static EsmInterfaceProxy sInstance;
        return sInstance;
    };

public:
    EsmInterfaceProxy() = default;
    explicit EsmInterfaceProxy(HandleType type)
    {
        std::ignore = type;
    };

    static Mock_FindService* mock_findService;
    static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        return mock_findService->FindService(insIden);
    };
public:
    MOCK_METHOD(ara::core::Future<OutputGetEsmSwitchFwVersion>, GetEsmSwitchFwVersion, ());
    MOCK_METHOD(ara::core::Future<OutputGetSwitchEfuseStatus>, GetSwitchEfuseStatus, ());
    MOCK_METHOD(ara::core::Future<OutputGetPortLinkStatus>, GetPortLinkStatus, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputGetPortCurSqiValue>, GetPortCurSqiValue, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputGetPortMinSqiValue>, GetPortMinSqiValue, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputGetPortPolarityStatus>, GetPortPolarityStatus, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputGetPortMode>, GetPortMode, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputSetPortMode>, SetPortMode, (vector_uint8_t, vector_PortMode));
    MOCK_METHOD(ara::core::Future<OutputGetPortSpeed>, GetPortSpeed, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputSetPortSpeed>, SetPortSpeed, (vector_uint8_t, vector_PortSpeed));
    MOCK_METHOD(ara::core::Future<OutputGetPortTestMode>, GetPortTestMode, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputSetPortTestMode>, SetPortTestMode, (vector_uint8_t, vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputGetPortLineStatus>, GetPortLineStatus, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputGetPortDropPktNum>, GetPortDropPktNum, (vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputEnableTcpdump>, EnableTcpdump, (uint8_t, uint16_t));
    MOCK_METHOD(ara::core::Future<OutputDisableTcpDump>, DisableTcpDump, ());
    MOCK_METHOD(ara::core::Future<OutputEnableSwitchPortMirror>, EnableSwitchPortMirror, (uint8_t, uint16_t, uint16_t));
    MOCK_METHOD(ara::core::Future<OutputDisableSwitchPortMirror>, DisableSwitchPortMirror, ());
    MOCK_METHOD(ara::core::Future<OutputGetPortMibStatistics>, GetPortMibStatistics, (uint8_t));
    MOCK_METHOD(ara::core::Future<OutputGetMgbe0_0WorkState>, GetMgbe0_0WorkState, ());
    MOCK_METHOD(ara::core::Future<OutputReadSwitchReg>, ReadSwitchReg, (uint8_t, uint16_t));
    MOCK_METHOD(ara::core::Future<OutputWriteSwitchReg>, WriteSwitchReg, (uint8_t, uint16_t, uint32_t));
    MOCK_METHOD(ara::core::Future<OutputReadPhyReg>, ReadPhyReg, (uint8_t, uint8_t, uint16_t));
    MOCK_METHOD(ara::core::Future<OutputWritePhyReg>, WritePhyReg, (uint8_t, uint8_t, uint16_t, uint32_t));
    MOCK_METHOD(ara::core::Future<OutputEthWildcardCmd>, EthWildcardCmd, (string));
    MOCK_METHOD(ara::core::Future<void>, SwitchFwUpdate, (string));
    MOCK_METHOD(ara::core::Future<OutputGetSwitchFwUpdateState>, GetSwitchFwUpdateState, ());
};

} // proxy
} // esm
} // wave3
} // bosch
} // com

#endif // COM_BOSCH_WAVE3_ESM_ESMINTERFACE_PROXY_INCLUDED