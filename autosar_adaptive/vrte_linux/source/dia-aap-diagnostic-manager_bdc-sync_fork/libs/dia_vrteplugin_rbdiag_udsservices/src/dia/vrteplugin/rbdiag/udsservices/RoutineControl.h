//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_

#include <dia_Routine.h>
#include <dia_RoutineCtrlManager.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class RoutineControl
   : public dia::routines::Routine,
     public IUdsServiceListener,
     public IActivatable,
     public std::enable_shared_from_this<RoutineControl>
{
public:
   RoutineControl( const std::string& routineName, std::uint16_t rid, routines::RoutineType routineType,
                   std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesRespLengthMap );

   ~RoutineControl() override;

   virtual dia::tDiaResult start( std::vector<uint8_t>& params, uint8_t timerValue = routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) override;
   virtual dia::tDiaResult stop( std::vector<uint8_t>& /*params*/ ) override;
   virtual dia::tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& params ) override;
   virtual dia::tDiaResult requestResult( std::vector<uint8_t>& results ) override;

   //! \brief Cancel serivice
   //!
   //! \details handle cancellation from UDS session object
   virtual void vOnServiceCancel() override;

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;
   virtual dia::tDiaResult activate() override;
   virtual dia::tDiaResult deactivate() override;

private:
   std::shared_ptr<RoutineControl> getptr()
   {
      return shared_from_this();
   }

   dia::tDiaResult                                           mErrorCode;
   std::shared_ptr<IUdsServiceHandlerWrapper>                processProxy;
   ara::core::String                                         araDiagInstanceSpecifier;
   std::map<uint16_t, std::pair<uint32_t, uint32_t>>         bytesRespLengthMap;
   bosch::vrte::dia::rb_diag_udsservices::RoutineControlType routineControlType;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
