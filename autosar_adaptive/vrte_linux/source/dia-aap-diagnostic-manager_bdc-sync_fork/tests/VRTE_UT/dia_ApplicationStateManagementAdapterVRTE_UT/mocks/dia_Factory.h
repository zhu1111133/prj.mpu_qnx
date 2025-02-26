/*!
 * \file
 *
 * \brief      MOCK for class Factory
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_FACTORY_MOCK_H_
#define DIA_FACTORY_MOCK_H_

#include <dia_core.h>
#include <map>
#include "gmock/gmock.h"

#define  DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT   ( (tU8) 0x22 )

namespace dia {

namespace ukernel {

class Factory
{
public:
   Factory()
   {
   }

   uint8_t makeNRC( tDiaResult retCode )
   {
      return (uint8_t) retCode;
   }

   virtual ~Factory()
   {
   };

   static std::shared_ptr<Factory> getInstance()
   {
      if( !mpInstance )
      {
         mpInstance = std::make_shared<Factory>();
      }

      return mpInstance;
   }

   static void deleteInstance( void )
   {
      mpInstance.reset();
   }

   static std::shared_ptr<Factory> mpInstance;
};

}

}


#endif /* DIA_FACTORY_MOCK_H_ */
