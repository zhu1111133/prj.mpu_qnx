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
 * \copyright  (c) 2017-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKFILETRANSFERFSM_H_
#define DIA_MOCKFILETRANSFERFSM_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_FileTransferFSM.h>

namespace dia {

namespace updownload {

namespace dia_FileTransferFSM {

class MockFileTransferFSM
   : public Fsm
{
public:
   MockFileTransferFSM( void )
   {
   }

   virtual ~MockFileTransferFSM()
   {
   }

   MOCK_METHOD2( acceptEvent, void ( FsmEvent event, void* pArg ) );
   MOCK_CONST_METHOD0( getStateName, const char* ( void ) );
   MOCK_METHOD0( init, bool ( void ) );
};

} // namespace dia_FileTransferFSM

} // namespace updownload

} // namespace dia
#endif /* DIA_MOCKFILETRANSFERFSM_H_ */
