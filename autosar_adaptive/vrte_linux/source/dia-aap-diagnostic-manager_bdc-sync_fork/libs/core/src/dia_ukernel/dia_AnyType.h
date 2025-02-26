/*!
 * \file
 *
 * \brief      Configuration Item Any Data Type (because of missing std::any in C++14)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ANY_TYPE_H_INCLUDED
#define DIA_UCORE_ANY_TYPE_H_INCLUDED
// project headers
#include "dia_core.h"

// 3rd library headers

// C++ standard library headers
#include <typeinfo>


namespace dia {

namespace ukernel {

//! Base Class for our Any implementation
//! \TODO: this shall be replace with c++17
class AnyTypeBase
{
public:
   //! Destructor needs override later
   virtual ~AnyTypeBase() = 0;
};

// ------------------------------------------------------------------------------------------------

inline AnyTypeBase::~AnyTypeBase()
{
}

// ------------------------------------------------------------------------------------------------

//! Concrect implementation for all types which we need
//! \TODO: this shall be replace with c++17 (since it will provide an any implementation)
template<class T>
class AnyType
   : public AnyTypeBase
{
public:
   //! Constructor
   //!
   //! \param[in] f_inputData -- Data of this object
   explicit AnyType( T const& f_inputData )
      : AnyTypeBase(),
        m_typeData( f_inputData )
   {
   }

   // Constructor
   AnyType()
   {
   }

   //! Data itself
   T m_typeData;
};

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ANY_TYPE_H_INCLUDED
