#ifndef DIAGETHERNETHANDLERS_H__
#define DIAGETHERNETHANDLERS_H__

#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace Ethernet {

enum class EthPhyPortNO : uint8_t
{
    PORT_1 = 1u,
    PORT_2 = 2u,
    PORT_3 = 3u,
    PORT_4 = 4u,
    PORT_20 = 20u
};

static const std::vector<uint8_t> ETH_PHY_RB_V{
    static_cast<uint8_t>(EthPhyPortNO::PORT_1), 
    static_cast<uint8_t>(EthPhyPortNO::PORT_2), 
    static_cast<uint8_t>(EthPhyPortNO::PORT_3), 
    static_cast<uint8_t>(EthPhyPortNO::PORT_4), 
    static_cast<uint8_t>(EthPhyPortNO::PORT_20)
    };
/**
* @brief The ReadPHYStatus class is used for reading ethernet phy status
* DID: FD23
*/
DEF_DISPACTHER_HANDLER(ReadPHYStatus)

/**
* @brief The ReadSQIValues class is used for reading ethernet SQI value
* DID: FD24
*/
DEF_DISPACTHER_HANDLER(ReadSQIValues)

/**
* @brief The ReadPolarityDetectionStatus class is used for reading ethernet polarity detection status
* DID: FD25
*/
DEF_DISPACTHER_HANDLER(ReadPolarityDetectionStatus)

/**
* @brief The ReadPHYSpeedMode class is used for reading ethernet PHY speed and mode
* DID: FD27
*/
DEF_DISPACTHER_HANDLER(ReadPHYSpeedMode)

/**
* @brief The ReadPingTestStatus class is used for reading ethernet Mgbe0_0WorkState
* DID: FDE6
*/
DEF_DISPACTHER_HANDLER(ReadPingTestStatus)

/**
* @brief The ReadSwitchSWVersion class is used for reading ethernet switch sw version
* DID: FDE7
*/
DEF_DISPACTHER_HANDLER(ReadSwitchSWVersion)

/**
* @brief The ReadSwitchEFuseStatus class is used for reading ethernet switch efuse status
* DID: FDE8
*/
DEF_DISPACTHER_HANDLER(ReadSwitchEFuseStatus)

/**
* @brief The ReadSwitchChipID class is used for reading ethernet switch chip uid
* DID: FEA2
*/
DEF_DISPACTHER_HANDLER(ReadSwitchChipID)

/**
* @brief The StartPHYTestMode class is used for start ethernet test mode
* RID: FD00
*/
DEF_DISPACTHER_HANDLER(StartPHYTestMode)

/**
* @brief The StartPHYSpeedAndMasterSlave class is used for start set ethernet speed and mode
* RID: FD01
*/
DEF_DISPACTHER_HANDLER(StartPHYSpeedAndMasterSlave)

/**
* @brief The StartTCPDumpAction class is used for start ethernet tcp dump
* RID: FD02
*/
DEF_DISPACTHER_HANDLER(StartTCPDumpAction)

/**
* @brief The StopTCPDumpAction class is used for stop ethernet tcp dump
* RID: FD02
*/
DEF_DISPACTHER_HANDLER(StopTCPDumpAction)

/**
* @brief The StartPortMirror class is used for start ethernet port mirror
* RID: FD03
*/
DEF_DISPACTHER_HANDLER(StartPortMirror)

/**
* @brief The StopPortMirror class is used for stop ethernet port mirror
* RID: FD03
*/
DEF_DISPACTHER_HANDLER(StopPortMirror)

/**
* @brief The StartReadPHYMibStatistics class is used for start read ethernet port MIB statistics
* RID: FD04
*/
DEF_DISPACTHER_HANDLER(StartReadPHYMibStatistics)

/**
* @brief The StartReadPHYLineStatus class is used for start read ethernet port line status
* RID: FD06
*/
DEF_DISPACTHER_HANDLER(StartReadPHYLineStatus)

/**
* @brief The StartEsmTest class is used for start ethernet test info
* RID: FD0D
*/
DEF_DISPACTHER_HANDLER(StartEsmTest)

} // namespace Ethernet
} // namespace MDiag
} // namespace Diag
#endif // DIAGETHERNETHANDLERS_H__
