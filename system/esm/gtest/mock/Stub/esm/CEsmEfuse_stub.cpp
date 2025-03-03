/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#include <string.h>
#include "EsmIPCDefinition.h"
#include "CEsmEfuse.h"
#include "CRMU.h"
#include "CEsm.h"
#include "EthSwitchRegDefinition.h"

using localEsm::CEsmEfuse;
using localEsm::efuseAddrInfo;
using localEsm::ICEsmEfuse;
using localEsm::ICRMU;

CEsmEfuse::CEsmEfuse(ICRMU *ref)   /* PRQA S 4207 #RB_DEVIATION_PJ-W3_qac_4207 */
    : ICEsmEfuse{},
      mRMUIf(ref)
{
    if (mRMUIf != nullptr)
    {
        mRMUIf->registerClient(static_cast<void *>(this), ESM_CLASS_ID_EFUSE);   /* PRQA S 3103 #RB_DEVIATION_PJ-W3_qac_3103 */
    }
    efuseStatus = EFUSE_NOT_FLASHED;
}



/*receiving Rx Payload from RMU Protocol adaptor
 * @RMUPayload : RMU Payload
 * @ReqID : Request ID
*/
void CEsmEfuse::processResp(uint32_t *data, uint16_t reqid)
{
   // logic to be implemented for sending data to internal functions and ESM based request code
   if (data != nullptr)
   {
      switch (reqid)   /* PRQA S 4018 #RB_DEVIATION_PJ-W3_qac_4018 */
      {
         case GET_EFUSE_INFO:
            //parseEfuseReadingResp(&data[0]);
            //static_cast<void>(sem_post(&mSemEfuseRx));
            break;
         default:
            break;
      }
   }
}

uint8_t CEsmEfuse::GetEfuseStatus(void) const
{
    return efuseStatus;
}

void CEsmEfuse::ReqFWeHSMState()
{
    uint8_t payload[RMU_PROVISION_STATUS_LEN] = { 0 };

    mRMUIf->sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EHSM_STATE, &payload[0], RMU_PROVISION_STATUS_LEN, RMU_CMD_NA, nullptr);
}

