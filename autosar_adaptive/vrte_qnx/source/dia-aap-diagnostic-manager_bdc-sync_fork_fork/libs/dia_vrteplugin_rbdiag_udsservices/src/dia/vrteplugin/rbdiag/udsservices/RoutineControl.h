//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_INCLUDED

#include <dia_IActivatable.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlManager.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class RoutineControl
   : public dia::routines::Routine,
     public dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener,
     public dia::ukernel::IActivatable,
     public std::enable_shared_from_this<RoutineControl>
{
public:
   RoutineControl( const std::string& routineName, std::uint16_t rid, routines::RoutineType routineType,
                   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesRespLengthMap );

   ~RoutineControl() override;

   dia::tDiaResult start( std::vector<uint8_t>& params, uint8_t timerValue = routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override;
   dia::tDiaResult stop( std::vector<uint8_t>& /*params*/ ) override;
   dia::tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& params ) override;
   dia::tDiaResult requestResult( std::vector<uint8_t>& results ) override;

   //! \brief Cancel serivice
   //!
   //! \details handle cancellation from UDS session object
   void vOnServiceCancel() override;

   void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;
   dia::tDiaResult activate() override;
   dia::tDiaResult deactivate() override;

   tDiaResult getErrorCode() const override
   {
      return mErrorCode;
   }

private:

   std::shared_ptr<RoutineControl> getptr()
   {
      return shared_from_this();
   }

   dia::tDiaResult                                                                   mErrorCode;
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                                                                 araDiagInstanceSpecifier;
   std::map<uint16_t, std::pair<uint32_t, uint32_t>>                                 bytesRespLengthMap;
   bosch::vrte::dia::rb_diag_udsservices::RoutineControlType                         routineControlType;

   // pointer to message, must be stored on start of routine for the stop/timeout usecase
   std::shared_ptr<ukernel::Message> m_message_sp { nullptr };
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_INCLUDED
