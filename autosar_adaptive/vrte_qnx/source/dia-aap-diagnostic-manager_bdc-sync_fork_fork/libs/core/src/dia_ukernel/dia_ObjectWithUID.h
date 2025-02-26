/*!
 * \file
 *
 * \brief      Foundation class for objects having a name, that is used to
 *             calculate a unique ID of the name using a hashcode
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_OBJECT_WITH_UID_H_INCLUDED
#define DIA_UCORE_OBJECT_WITH_UID_H_INCLUDED
// project headers
#include <dia_Object.h>

// 3rd library headers

// C++ standard library headers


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
   explicit ObjectWithUID( std::string const& f_name );

   //! class destructor
   ~ObjectWithUID() noexcept override = default;

   //! retrieve the objects name
   const std::string& getName() const
   {
      return m_name;
   }

   //! Hashed value generated out of objects name
   //!
   //! \return hash value of the name
   UID getUid() const
   {
      return m_uid;
   }

   //! Hashed value generated out of objects name
   //! \deprecated please use getUid() method
   UID getUID() const
   {
      return getUid();
   }

private:
   std::string m_name {};    //!< name of the object
   UID         m_uid { 0U }; //!< unique ID of the object (hash code calculated from name)
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_OBJECT_WITH_UID_H_INCLUDED
