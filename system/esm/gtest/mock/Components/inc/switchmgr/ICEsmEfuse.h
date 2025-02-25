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

#ifndef _ICESM_EFUSE_IF_H_
#define _ICESM_EFUSE_IF_H_

namespace localEsm{

class ICEsmEfuse
{
public:
   virtual ~ICEsmEfuse() = default;
   virtual void processResp(uint32_t*, uint16_t) = 0;
   virtual void ReqFWeHSMState()= 0;
   virtual uint8_t GetEfuseStatus(void) const = 0;
};

}

#endif // !defined(_ICESM_EFUSE_IF_H_)
