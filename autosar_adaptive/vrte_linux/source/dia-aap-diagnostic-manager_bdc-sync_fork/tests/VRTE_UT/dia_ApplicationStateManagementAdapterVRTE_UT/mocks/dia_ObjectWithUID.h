/*!
 * \file
 *
 * \brief      MOCK for ObjectWithUID
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_OBJECT_WITH_UID_H_INCLUDED
#define DIA_OBJECT_WITH_UID_H_INCLUDED

#include <dia_core.h>
#include <dia_Object.h>

/**
 * \class   ObjectWithUID
 *
 * \brief   Foundation class for objects having a name, that is used to
 *          calculate a unique ID of the name using a hashcode
 *
 * \ingroup diaCoreAppFrw
 */

namespace dia {

namespace ukernel {

class ObjectWithUID
   : public virtual Object
{
   ObjectWithUID() = delete;

   ObjectWithUID( const ObjectWithUID& /*obj*/ ) = delete;

   ObjectWithUID& operator =( const ObjectWithUID& /*obj*/ )& = delete;

public:
   //! class constructor: name will be stored and hash code will be generated to be used as unique ID
   explicit ObjectWithUID( std::string const f_Name );

   //! class destructor
   ~ObjectWithUID() noexcept override = default;

   //! retrieve the objects name
   const std::string& getName( void ) const
   {
      return mName;
   }

   //! return the type of the signal
   UID getUID( void ) const
   {
      return mUID;
   }

private:
   //! name of the object
   std::string mName;
   //! unique ID of the object (hashcode calculated from name)
   UID mUID;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_OBJECT_WITH_UID_H_INCLUDED
