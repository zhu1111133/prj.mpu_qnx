/*!
 * \file    dia_VrteTraceAdapter.h
 *
 * \brief   Fake implementation of dia_VrteTraceAdapter
 *
 * \details    mock
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_

#include <dia_core.h>
#include <dia_Adapter.h>

#include "gmock/gmock.h"

namespace dia {

class dia_VrteTraceAdapter
   : public ukernel::Adapter
{
public:

   dia_VrteTraceAdapter()
      : Adapter( "dia_VrteTraceAdapter" )
   {
   }

   ~dia_VrteTraceAdapter() override
   {
   }

   tDiaResult setup() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult shutdown() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult install() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deinstall() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult activate() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deactivate() override
   {
      return DIA_SUCCESS;
   }

   //MOCK_METHOD0(setup, tDiaResult ( ));
   //MOCK_METHOD0(shutdown, tDiaResult ( ));

   //MOCK_METHOD0(install, tDiaResult  ( ));
   //MOCK_METHOD0(deinstall, tDiaResult  ( ));

   //MOCK_METHOD0(activate, tDiaResult  ( ));
   //MOCK_METHOD0(deactivate, tDiaResult  ( ));
};

} /* namespace dia */

#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_ */
