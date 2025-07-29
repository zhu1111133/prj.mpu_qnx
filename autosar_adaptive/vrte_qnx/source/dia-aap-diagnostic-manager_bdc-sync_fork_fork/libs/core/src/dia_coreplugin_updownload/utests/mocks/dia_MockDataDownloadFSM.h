/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload_UT
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_MOCKDATADOWNLOADFSM_H_
#define DIA_MOCKDATADOWNLOADFSM_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_DataDownloadFSM.h>

namespace dia {

namespace updownload {

namespace dia_DataDownloadFSM {

class MockDataDownloadFSM
   : public Fsm
{
public:
   MockDataDownloadFSM()
   {
   }

   virtual ~MockDataDownloadFSM()
   {
   }

   MOCK_METHOD2( acceptEvent, void ( FsmEvent event, void* pArg ) );
   MOCK_CONST_METHOD0( getStateName, const char* ( void ) );
   MOCK_METHOD0( init, bool ( void ) );
};

} // dia_DataDownloadFSM

} // namespace updownload

} // namespace dia
#endif /* DIA_MOCKDATADOWNLOADFSM_H_ */
