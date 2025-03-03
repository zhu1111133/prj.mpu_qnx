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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ANY_TYPE_H_INCLUDED
#define DIA_UCORE_ANY_TYPE_H_INCLUDED
// project headers
#include "dia_core.h"

// 3rd library headers

// C++ standard library headers
#include <typeinfo>
#if defined( DIA_ENABLE_DBG_TRACE )
   #include <sstream>
#endif


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

#if defined( DIA_ENABLE_DBG_TRACE )
namespace any_to_string {

template<class Class>
struct has_ostream_operator_impl
{
   template<class V>
   static auto test( V* ) -> decltype( std::declval<std::ostream>() << std::declval<V>() );

   template<typename>
   static auto test( ... ) -> std::false_type;

   using type = typename std::is_same<std::ostream&, decltype( test<Class>( 0 ) )>::type;
};

// ------------------------------------------------------------------------------------------------

template<class Class>
struct has_ostream_operator
   : has_ostream_operator_impl<Class>::type {};

// ------------------------------------------------------------------------------------------------

inline std::ostream& operator<<( std::ostream& f_os, uint8_t const& f_t )
{
   uint16_t val { f_t };

   f_os << val;

   return f_os;
}

// ------------------------------------------------------------------------------------------------

inline std::ostream& operator<<( std::ostream& f_os, int8_t const& f_t )
{
   int16_t val { f_t };

   f_os << val;

   return f_os;
}

} // namespace any_to_string

// ------------------------------------------------------------------------------------------------

template<class T>
inline typename std::enable_if_t<!any_to_string::has_ostream_operator<T>::value, std::string> anyToStringImpl( T const& /*f_t*/ )
{
   return "no toString method found";
}

// ------------------------------------------------------------------------------------------------

template<class T>
inline typename std::enable_if_t<any_to_string::has_ostream_operator<T>::value, std::string> anyToStringImpl( T const& f_t )
{
   using namespace any_to_string;
   std::ostringstream stream;
   stream << f_t;

   return stream.str();
}

// ------------------------------------------------------------------------------------------------

template<class T>
inline
auto anyToString( T const& f_t ) -> decltype( anyToStringImpl( f_t ) )
{
   auto res = anyToStringImpl( f_t );

   return res;
}

// ------------------------------------------------------------------------------------------------

template< >
inline std::string anyToString( uint8_t const& f_t )
{
   uint16_t    val { f_t };
   std::string res = anyToString( val );

   return res;
}

// ------------------------------------------------------------------------------------------------

template< >
inline std::string anyToString( std::string const& f_t )
{
   std::string res = std::string( "\"" ) + f_t + "\"";

   return res;
}

// ------------------------------------------------------------------------------------------------

template<class A, class B>
inline std::string anyToString( std::pair<A, B> const& f_t )
{
   std::string res = std::string( "[" ) + anyToString( f_t.first ) + ", " + anyToString( f_t.second ) + "]\n";

   return res;
}

// ------------------------------------------------------------------------------------------------

template<class T>
inline std::string anyToString( std::vector<T> const& f_t )
{
   std::string res = std::string( "[" );
   std::string sep;

   for(auto const& e  : f_t)
   {
      res += sep + anyToString( e );
      sep  = ", ";
   }
   res += "]";

   return res;
}

// ------------------------------------------------------------------------------------------------

template<class T, class V>
inline std::string anyToString( std::map<T, V> const& f_t )
{
   std::string sep;
   std::string res = std::string( "{" );

   for(auto const& e  : f_t)
   {
      res += sep + anyToString( e.first ) + " : " + anyToString( e.second );
      sep  = ", ";
   }
   res += "}";

   return res;
}

// ------------------------------------------------------------------------------------------------
#endif // DIA_ENABLE_DBG_TRACE


//! Base Class for our Any implementation
//! \TODO: this shall be replace with c++17
class AnyTypeBase
{
public:
   //! Destructor needs override later
   virtual ~AnyTypeBase() = 0;

   virtual std::string toString() const = 0;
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

   std::string toString() const override
   {
#if defined( DIA_ENABLE_DBG_TRACE )
      return anyToString( m_typeData );
#else
      return "";
#endif
   }

   //! Data itself
   T m_typeData;
};

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ANY_TYPE_H_INCLUDED
