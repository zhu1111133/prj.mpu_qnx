/*!
 * \file
 *
 * \brief      interface of dia_IRoutineControl
 *
 * \details    The interface-class covers methods for sending requests and data to SAFeature. The reception and processing is replied with a tDiaResult value.
 *             For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_INTERFACE_ROUTINECONTROL__
#define __INCLUDED_DIA_INTERFACE_ROUTINECONTROL__

#include <dia_core.h>
#include <vector>
#include <dia_routines.h>

namespace dia {

namespace ukernel {

class Message;

} // namespace ukernel

namespace routines {

constexpr IID IID_ROUTINE_CONTROL = 0xc6f4c2ee; // {017D3D1F-2F2F-4CD5-B939-52C920079A51}

class Routine;

//------------------------------------------------------------------------------

/// @brief IRoutineControl class
/// @version IRoutineControl_MAJOR_1
/// @version IRoutineControl_MINOR_0
class IRoutineControl
{
public:
//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)
   static IID getUID( void )
   {
      return IID_ROUTINE_CONTROL;
   }

public:
   //! start the specified routine. The derived method has to store f_message_sp into m_message_sp. This is mandatory for stop/timeout of the routine.
   virtual tDiaResult startRoutine( UID f_uid, std::vector<uint8_t>& f_params, uint8_t f_timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0;

   //! stop the specified routine
   virtual tDiaResult stopRoutine( UID f_uid, std::vector<uint8_t>& f_params ) = 0;

   //! return control back to the ECU for the specified signal
   //! dmdm
   virtual tDiaResult requestRoutineResult( UID f_uid, std::vector<uint8_t>& f_results ) = 0;

   //! query for a certain routine
   virtual tDiaResult queryRoutine( UID f_uid, std::shared_ptr<Routine>& f_routine_sp ) = 0;

   //! query for a certain routine
   virtual tDiaResult queryRoutineByUdsRoutineID( uint16_t f_udsRoutineID, std::shared_ptr<Routine>& f_routine_sp ) = 0;

   //! query for a certain routine
   virtual tDiaResult onRoutineTimeout( UID f_uid ) = 0;

   //! \brief Cancel service processing for a certain routine
   //!
   //! \param[in] uid - UID for routine identifier
   //!
   //! \details called when cancel service processing for the routine
   virtual tDiaResult onRoutineCancel( UID f_uid ) = 0;

protected:
   //! virtual base class destructor
   virtual ~IRoutineControl()
   {
   }
};

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_ROUTINECONTROL__ */
