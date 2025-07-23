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
 * \copyright  (c) 2011-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LISTENER_H_INCLUDED
#define DIA_UCORE_LISTENER_H_INCLUDED
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_Object.h>

namespace dia {

namespace ukernel {

class Listener
   : public virtual Object
{
public:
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
