/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2015-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_STRING_COMPOSER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_STRING_COMPOSER_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_StringComposer.h>

namespace dia {

namespace ukernel {

class dia_MockStringComposer
   : public StringComposer
{
public:
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( dia_MockStringComposer );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

protected:
   dia_MockStringComposer( void )
   {
   }

   virtual ~dia_MockStringComposer()
   {
   }
};

StringComposer* dia_UTgetInstanceOfStringComposer();
void dia_UTreleaseInstanceOfStringComposer();

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_STRING_COMPOSER_H_INCLUDED
