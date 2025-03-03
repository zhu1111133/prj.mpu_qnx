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

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_EVENT_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_EVENT_H_INCLUDED
#ifndef DIA_EVENT_H_
#define DIA_EVENT_H_

// #include <dia_core.h>
// #include <dia_Functor.h>
#include <functional>
#include <memory>

namespace dia {

namespace ukernel {

class Event
{
public:
   using CbFuncEvent = std::function<void ( void )>;
   Event( const std::string&, /*std::shared_ptr<EventHandler>*/ void* f_pHandler = nullptr )
   {
      (void) f_pHandler;
   };
   Event( std::string const, CbFuncEvent f_cbFunc )
      : mcbFunc{ f_cbFunc }
   {
      mcbFunc();
   }

   CbFuncEvent mcbFunc;
};

} // namespace ukernel

} // namespace dia
#endif /* DIA_EVENT_H_ */


#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_EVENT_H_INCLUDED
