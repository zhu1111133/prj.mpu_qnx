/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  esminterface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EsmInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_ESM_ESMINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_ESM_ESMINTERFACE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_string.h"
#include "impl_type_efusestatus.h"
#include "impl_type_esmresult.h"
#include "impl_type_vector_uint32_t.h"
#include "impl_type_vector_uint8_t.h"
#include "impl_type_fwupdatestate.h"
#include "impl_type_vector_esmresult.h"
#include "impl_type_vector_portmode.h"
#include "impl_type_vector_portspeed.h"
#include "impl_type_vector_switchatu.h"




namespace com {
namespace bosch {
namespace wave3 {
namespace esm {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for GetEsmSwitchFwVersion. **/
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
  /** Output structure for GetSwitchATU. **/
  using OutputGetSwitchATU = struct OutputGetSwitchATU {
      vector_SwitchATU atu;        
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
  /** Output structure for ReadPortFramLoseRate. **/
  using OutputReadPortFramLoseRate = struct OutputReadPortFramLoseRate {
      vector_uint8_t rate;        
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

class EsmInterface
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("com/bosch/wave3/esm/EsmInterface");
        return identifier;
    }

    static const ara::com::ServiceIdentifier& GetServiceVersion()
    {
        static const ara::com::ServiceVersion version = "0.0";
        return version;
    }        

    static uint8_t GetMajorVersion()
    {
        uint8_t major = 1;
        return major;
    }

    static uint32_t GetMinorVersion()
    {
        uint32_t minor = 0;
        return minor;
    }

    static bool IsSerialized() {return false;}
};

} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
