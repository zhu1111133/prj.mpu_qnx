/*!
 * \file
 *
 * \brief      This file contains the definition of the RoutineCtrlGenericCalculateConfigFingerprint
 *             class, that provides a generic routine service that can be used to process
 *             calculation of fingerprint for configuration data.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ROUTINES_DIA_ROUTINE_CTRL_GENERIC_CALCULATE_CONFIG_FINGERPRINT_H_INCLUDED
#define DIA_COREPLUGIN_ROUTINES_DIA_ROUTINE_CTRL_GENERIC_CALCULATE_CONFIG_FINGERPRINT_H_INCLUDED

#include <dia_PropertyManager.h>
#include <dia_defsUds.h>
#include "dia_Routine.h"
#include <dia_SHA1.h>

namespace dia {

namespace routines {

class RoutineCtrlGenericCalculateConfigFingerprint
   : public routines::Routine
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( RoutineCtrlGenericCalculateConfigFingerprint );

public:

   RoutineCtrlGenericCalculateConfigFingerprint() = delete;

   RoutineCtrlGenericCalculateConfigFingerprint( std::string const& name, uint16_t const udsID );

   RoutineCtrlGenericCalculateConfigFingerprint( std::string const& name, uint16_t udsID, props::dia_FingerprintInfo const fingerprintData[], uint16_t const numOfInfo );

   ~RoutineCtrlGenericCalculateConfigFingerprint() override
   {
   }

   //! start the specified routine
   tDiaResult start( std::vector<uint8_t>& params, uint8_t timerValue = routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override; //lint !e1735 Info: verified that same default parameter is used as in base class

   //! return control back to the ECU for the specified signal
   tDiaResult requestResult( std::vector<uint8_t>& results ) override;

   //! handle timeout from UDS session object
   void vOnServiceTimeout() override;

   //! load fingerprint info data
   tDiaResult loadFingerprintInfo( props::dia_FingerprintInfo const fingerprintData[], uint16_t const numOfInfo );

   tDiaResult getErrorCode() const override
   {
      return DIA_SUCCESS;
   }

protected:
   //! DID
   uint16_t m_DID;
   //! repository of dia_FingerprintInfo
   std::vector<props::dia_FingerprintInfo> m_FingerprintInfoRep;
};

} // namespace routines

} // namespace dia

#endif // DIA_COREPLUGIN_ROUTINES_DIA_ROUTINE_CTRL_GENERIC_CALCULATE_CONFIG_FINGERPRINT_H_INCLUDED
