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

#ifndef _ICESM_RMU_IF_H_
#define _ICESM_RMU_IF_H_

#include "EsmIPCDefinition.h"

using localEsm::SwitchRegInfo;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

namespace localEsm{

class ICRMU
{
public:
    virtual ~ICRMU() = default;
    virtual bool init() = 0;
    virtual void registerClient(void*, uint8_t) = 0;
    virtual bool getSwitchDevID() = 0;

    virtual void enqueueRxFrame(const uint8_t *buf, uint32_t len) = 0;
    virtual uint8_t sendRMURequest(uint8_t, uint16_t, uint8_t *, uint16_t, uint8_t, SwitchRegInfo*) = 0;

    virtual uint8_t dumpATU(uint16_t, uint8_t, bool, uint64_t) = 0;
    virtual uint8_t dumpMIBInfo(uint8_t, uint16_t, uint8_t, bool) = 0;
    virtual uint32_t setRegCmd(uint8_t cmd, uint8_t dev, uint8_t reg, uint16_t regval) = 0;

    virtual bool clearMapOnTimeout(uint8_t classid, uint16_t reqid) = 0;
};

}

#endif /* _ICESM_RMU_IF_H_ */
