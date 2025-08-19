/*!
 * \file
 *
 * \brief      Base Class for Predicate
 *
 * \details    This class provides the basic framework for predicates. Later, certain functions can be
 *             activated by means of these predicates as soon as a predicate is fulfilled.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_Predicate.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

Predicate::Predicate( CLASSID f_CID, std::string f_Name )
   : m_UID( getHashCodeFromString( f_Name ) ),
     m_ClassID( f_CID ),
     m_IsMatched( false )
{
}

//-----------------------------------------------------------------------------

Predicate::Predicate( CLASSID f_CID, UID f_UID )
   : m_UID( f_UID ),
     m_ClassID( f_CID ),
     m_IsMatched( false )
{
}

//-----------------------------------------------------------------------------

Predicate::Predicate( CLASSID f_CID )
   : m_UID( 0 ),
     m_ClassID( f_CID ),
     m_IsMatched( false )
{
}

//-----------------------------------------------------------------------------

Predicate& Predicate::operator =( const Predicate& f_Obj )
{
   if( this != &f_Obj )
   {
      m_UID       = f_Obj.m_UID;
      m_ClassID   = f_Obj.m_ClassID;
      m_IsMatched = f_Obj.m_IsMatched;
   }

   return *this;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
