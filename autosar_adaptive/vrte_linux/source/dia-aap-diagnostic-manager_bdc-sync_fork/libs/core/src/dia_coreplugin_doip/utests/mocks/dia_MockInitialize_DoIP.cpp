/**
 * \file
 *
 * \brief      initializes the DoIP mocks
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockInitialize_DoIP.h"
#include "dia_MockCommChannelDoIP.h"

namespace dia {

namespace doip {

/*
 * Initialize all function pointers for mocked classes of DoIP here
 */
void initializeMocks_DoIP()
{
   // initialize mock of EngineManager
   setCommChannelDoIPFunctionPointers
   (
      UTgetInstanceOfCommChannelDoIP,
      UTreleaseInstanceOfCommChannelDoIP
   );
}

} // namespace doip

} // namespace dia
