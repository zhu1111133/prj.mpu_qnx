/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_ROUTINE_CONTROL_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_ROUTINE_CONTROL_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {

namespace routines {

class ServiceHandlerGenericRoutineCtrl
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerGenericRoutineCtrl()
      : engine::ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericRoutineCtrl",
                                          dia::engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL )
   {
   }

   ~ServiceHandlerGenericRoutineCtrl() override
   {
   }
};

} // namespace routines

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_ROUTINE_CONTROL_H_INCLUDED
