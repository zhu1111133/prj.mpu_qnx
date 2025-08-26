/*!
 * \file
 *
 * \brief      Foundation class providing reference counting services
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
#ifndef DIA_UCORE_OBJECT_H_INCLUDED
#define DIA_UCORE_OBJECT_H_INCLUDED

/**
 * \class   dia::Object
 *
 * \brief   Foundation class providing reference counting services
 *
 *          This foundation class implements the dia_IRefCountable interface and
 *          therefore provides reference count handling to subclasses.
 *
 * \see     dia_IRefCountable
 *
 * \ingroup diaCoreAppFrw
 */
// project headers
#include <dia_core_types.h>
#include <dia_core_macros.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class Object
//    : public virtual dia_IRefCountable
{
public:
   //! default class constructor
   Object( void )  /*: mRefCount(0)*/
   {
   }

   //! copy constructor
//   Object ( const Object& obj );
   //! class destructor
   virtual ~Object()
   {
   }

   /**
    * \brief increment the reference counter
    *
    * See \ref dia_IRefCountable::addRef()
    *
    */

/*
   virtual void addRef ( void ) { mRefCount++; }

   //! decrement the reference counter
   virtual void releaseRef ( void ) { if ( mRefCount ) mRefCount--; }
   //! return the reference counter value
   virtual uint16_t getRefCount ( void ) { return mRefCount; }

   protected:
   //! reference counter for this object
   uint16_t mRefCount;
 */
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_OBJECT_H_INCLUDED
