//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MAIN_UT_MOCKS_DIA_PROTOFACTORY_H_INCLUDED
#define TESTS_VRTE_UT_MAIN_UT_MOCKS_DIA_PROTOFACTORY_H_INCLUDED

#include <dia_Factory.h>

namespace dia {

class ProtoFactory
   : public ukernel::Factory
{
public:
   ProtoFactory( void )
   {
   }

   virtual ~ProtoFactory()
   {
   }

   tDiaResult makeConfigurations()
   {
      return DIA_SUCCESS;
   }
};

}

#endif // TESTS_VRTE_UT_MAIN_UT_MOCKS_DIA_PROTOFACTORY_H_INCLUDED
