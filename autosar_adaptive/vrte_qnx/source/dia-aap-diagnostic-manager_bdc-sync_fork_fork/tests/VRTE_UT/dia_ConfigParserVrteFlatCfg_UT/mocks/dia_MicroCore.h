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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_MICROCORE_H_INCLUDED
#define TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_MICROCORE_H_INCLUDED

#include "gmock/gmock.h"

#include <dia_Factory.h>

namespace dia {

namespace ukernel {

class MicroCore
{
public:
   static MicroCore* getInstance()
   {
      if( s_instance_p == nullptr )
      {
         s_instance_p = new MicroCore();
      }

      return s_instance_p;
   }

   static MicroCore* s_instance_p;
   static bool       s_preventSingletonCreation; //true: getInstanceOfMicroCore() will return always nullptr / false: getInstanceOfMicroCore() will call MicroCore::getInstance()

   MOCK_CONST_METHOD0( getFactory, Factory * ( ) );
   MOCK_CONST_METHOD0( getFactoryRef, Factory & ( ) );
};

MicroCore* getInstanceOfMicroCore();

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_MICROCORE_H_INCLUDED
