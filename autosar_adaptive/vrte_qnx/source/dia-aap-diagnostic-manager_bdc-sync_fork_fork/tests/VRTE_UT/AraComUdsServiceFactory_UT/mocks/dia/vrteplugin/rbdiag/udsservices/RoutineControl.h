//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_INCLUDED

#include <dia_Routine.h>
#include <dia_IActivatable.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class RoutineControl
   : public dia::ukernel::IActivatable
{
public:
   RoutineControl( const std::string&, std::uint16_t, routines::RoutineType,
                   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>, ara::core::String, std::map<uint16_t, std::pair<uint32_t, uint32_t>> )
   {
   }

   virtual ~RoutineControl()
   {
   }

   virtual dia::tDiaResult start( std::vector<uint8_t>&, const std::shared_ptr<ukernel::Message>& f_message_sp, uint8_t )
   {
      m_message_sp = f_message_sp;

      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult stop( std::vector<uint8_t>& )
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& )
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult requestResult( std::vector<uint8_t>& )
   {
      return DIA_SUCCESS;
   }

   virtual void vOnServiceTimeout()
   {
   }

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse )
   {
   }

   virtual dia::tDiaResult activate()
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult deactivate()
   {
      return DIA_SUCCESS;
   }

private:
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                                                                 araDiagInstanceSpecifier;

   // pointer to message, must be stored on start of routine for the stop/timeout usecase
   std::shared_ptr<ukernel::Message> m_message_sp { nullptr };
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_INCLUDED
