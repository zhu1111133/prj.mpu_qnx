#ifndef MESSAGES_H_INCLUDED
#define MESSAGES_H_INCLUDED

#include "SocHeartMsg.h"
#include "McuHeartbeatMsg.h"
#include "inc/messages/McuPowerCntMsg.h"
#include "inc/messages/DiagActiveMsg.h"
#include "inc/messages/ResetReqMsg.h"
#include "inc/messages/ResetRspMsg.h"
#include "inc/messages/ReqPlatformStartSyncMsg.h"

#include "inc/messages/ShutdownP1ReqMsg.h"
#include "inc/messages/ShutdownP1RspMsg.h"

#include "inc/messages/ShutdownP1DoneReqMsg.h"
#include "inc/messages/ShutdownP1DoneRspMsg.h"


#include "inc/messages/GetProxyMCUModeReqMsg.h"
#include "inc/messages/GetProxyMCUModeRspMsg.h"
#include "inc/messages/SetProxyMCUModeReqMsg.h"
#include "inc/messages/SetProxyMCUModeRspMsg.h"

#include "inc/messages/SysModeSetReqMsg.h"
#include "inc/messages/SysModeSetRspMsg.h"
#include "inc/messages/PeerEcuModeReqMsg.h"
#include "inc/messages/ResetToSwupdateMsg.h"
#include "inc/messages/StartUpSyncReqMsg.h"
#include "inc/messages/StartUpSyncRspMsg.h"

#include "inc/messages/SysModeReqMsg.h"
#include "inc/messages/SysModeRspMsg.h"

#include "inc/messages/UpdatingProvidedSocModeReqMsg.h"

#endif  // define MESSAGES_H_INCLUDED
