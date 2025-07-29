/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2011-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LISTENER_H_INCLUDED
#define DIA_UCORE_LISTENER_H_INCLUDED
// project headers
#include <dia_Object.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class Listener
   : public virtual Object
{
public:

   Listener()
      : Object()
   {
   }

//   //! method used for all kinds of error notifications
//   virtual void vOnError ( const dia_ErrorInfo& ) {}
   //! virtual destructor
   ~Listener() override
   {
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_LISTENER_H_INCLUDED
