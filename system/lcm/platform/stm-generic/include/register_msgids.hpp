#ifndef SRC_REGISTER_MSGIDS_HPP
#define SRC_REGISTER_MSGIDS_HPP

#include "inc/Messages.h"

namespace stm
{
namespace ipc
{
inline void RegisterMsgIds()
{
    MessageRouter::getInstance()->RegisterMsgCreateFactory<McuHeartbeatMsg>(EMsgID::GEL_MCU_HEART_BEAT);
    MessageRouter::getInstance()->RegisterMsgCreateFactory<ShutdownP1ReqMsg>(EMsgID::REQ_SHUTDOWN_P1);
    MessageRouter::getInstance()->RegisterMsgCreateFactory<SysModeSetRspMsg>(EMsgID::RSP_MODE_SET);
    MessageRouter::getInstance()->RegisterMsgCreateFactory<ResetRspMsg>(EMsgID::RSP_RESET);
    MessageRouter::getInstance()->RegisterMsgCreateFactory<McuPowerCntMsg>(EMsgID::GEL_MCU_POWER_CNT);

    MessageRouter::getInstance()->RegisterMsgCreateFactory<SysModeRspMsg>(EMsgID::RSP_MODE_GET);

    MessageRouter::getInstance()->RegisterMsgCreateFactory<StartUpSyncRspMsg>(EMsgID::RSP_START_SYNC);
    MessageRouter::getInstance()->RegisterMsgCreateFactory<ShutdownP2ReqMsg>(EMsgID::REQ_SHUTDOWN_P2);

    MessageRouter::getInstance()->RegisterMsgCreateFactory<HotSwitchedSysModeMsg>(EMsgID::GEL_HOT_SWITCHED_SYS_MODE);

#ifdef ECU_EP_MASTER
    MessageRouter::getInstance()->RegisterEincSubMsgCreateFactory<UpdatingProvidedSocModeReqMsg>(MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ);
#endif

#ifdef ECU_MODE_HAS_SLAVE
    MessageRouter::getInstance()->RegisterMsgCreateFactory<ForwardFromMMcuMsg>(g_forward_2_soc_sub_id);

    MessageRouter::getInstance()->RegisterEincSubMsgCreateFactory<PeerEcuModeRspMsg>(MessageId::PEER_ECU_MODE_GET_RSP);
    MessageRouter::getInstance()->RegisterEincSubMsgCreateFactory<PeerEcuModeReqMsg>(MessageId::PEER_ECU_MODE_GET_REQ);
#endif

}

}
}

#endif
