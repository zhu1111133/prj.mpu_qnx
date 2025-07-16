/*!
 * \file    dia_Event.h
 *
 * \class   Event
 *
 * \brief      Mock for Event Class header
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DIA_EVENT_H_
#define MOCK_DIA_EVENT_H_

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
#endif /* MOCK_DIA_EVENT_H_ */
