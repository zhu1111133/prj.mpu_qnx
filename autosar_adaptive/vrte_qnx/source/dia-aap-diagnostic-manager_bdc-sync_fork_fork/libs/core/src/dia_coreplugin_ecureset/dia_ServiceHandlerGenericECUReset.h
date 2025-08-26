/*!
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerGenericECUReset class,
 *             which provides a generic service handler to reset the ECU.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ECURESET_DIA_SRVHANDLER_GENERIC_ECU_RESET_H_INCLUDED
#define DIA_COREPLUGIN_ECURESET_DIA_SRVHANDLER_GENERIC_ECU_RESET_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_IEcuResetListener.h>
#include <dia_EcuResetStrategy.h>


namespace dia {

namespace ecureset {

class ServiceHandlerGenericECUReset
   : public engine::ServiceHandlerUDSWithSPR,
     public ecureset::IEcuResetListenerImpl
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericECUReset );

public:
   //! class constructor
   ServiceHandlerGenericECUReset();

   //! class destructor
   ~ServiceHandlerGenericECUReset() override;

   //! Create Lookup Keys and return all generated lookup keys
   //!
   //! \param[out] f_Keys -- all generated lookup keys
   //!
   tDiaResult makeLookupKeys( std::vector<engine::LookupKey*>& f_Keys ) override;

   //! Handle the received request
   void vProcessRequest( std::vector<tArgsType> const& f_VecArgs ) override;

   //! post process the received request
   void postProcessRequest() override;

   //! \brief Cancel the request
   void vOnCancel() override;

   //! \brief Notify Cancellation confirmed
   //!
   //! \param[in] f_Strategy - EcuResetStrategy
   static void onSendCancellationConfirmed( std::shared_ptr<ecureset::EcuResetStrategy> f_Strategy );

   static void onSendResponse( tDiaResult f_ResultCode, std::shared_ptr<ecureset::EcuResetStrategy> f_Strategy );

protected:
   void vOnEcuResetPositiveUpdate( uint8_t f_ResetType, uint8_t f_PowerDownTime = static_cast<uint8_t>( 0xFFU ) ) override;
   void vOnEcuResetNegativeUpdate( tDiaResult f_NRC ) override;

   static ServiceHandlerGenericECUReset* mpInstance;
};

} // namespace ecureset

} // namespace dia

#endif // DIA_COREPLUGIN_ECURESET_DIA_SRVHANDLER_GENERIC_ECU_RESET_H_INCLUDED
