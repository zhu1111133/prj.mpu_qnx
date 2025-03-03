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

#ifndef ICESM_NETIF_H_
#define ICESM_NETIF_H_

#include "ICRMU.h"

using localEsm::ICRMU;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

namespace localEsm{

class ICNetif
{
public:
    virtual ~ICNetif() = default;
    virtual int32_t sendData(uint8_t *buf, uint32_t len) = 0;
    virtual void registerClient(ICRMU *ref) = 0;
};

}

#endif /* IESM_NETIF_H_ */
