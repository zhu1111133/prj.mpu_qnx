/**
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerTesterPresent class.
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ENGINE_DIA_SRC_HANDLER_TESTER_PRESENT_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SRC_HANDLER_TESTER_PRESENT_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>

namespace dia {

namespace engine {

class ServiceHandlerTesterPresent
   : public ServiceHandlerUDSWithSPR
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerTesterPresent );

   //! class constructor
   ServiceHandlerTesterPresent();

   //! class destructor
   ~ServiceHandlerTesterPresent() override;

   //! process the received request
   void vProcessRequest( std::vector<tArgsType> const& f_VecArgs ) override;

   //! lookup keys for this service handler
   //!
   //! \param[out] f_Keys -- lookup keys
   tDiaResult makeLookupKeys( std::vector<engine::LookupKey*>& f_keys ) override;

private:
   const uint8_t TP_BYTEPOS_SUB_FUNC_ID { 1U }; //!< Subfunction position in the Message buffer
   const uint8_t TP_REQUEST_LENGTH { 2U };      //!< Tester Present request length SID + Subfunc
};

} // namespace engine

} // namespace dia
#endif // DIA_COREPLUGIN_ENGINE_DIA_SRC_HANDLER_TESTER_PRESENT_H_INCLUDED
