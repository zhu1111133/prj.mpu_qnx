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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_FACTORY_H_INCLUDED
#define TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_FACTORY_H_INCLUDED

#include "dia_AnyType.h"

#include <vector>
#include <map>
#include <functional>
#include <typeinfo>
#include <typeindex>
#include <string>

namespace dia {

namespace ukernel {

// every factory function pointer will be stored as this type
typedef void ( * voidFunctionType )( void );

// ----------------------------------------------------------------------------------------------------------------- //

class Factory
{
public:

   Factory()
   {
   }

   virtual ~Factory()
   {
   }

   static Factory* getInstance()
   {
      if( nullptr == s_instance_p )
      {
         s_instance_p = new Factory();
      }

      return s_instance_p;
   }

   static void deleteInstance( void )
   {
      delete s_instance_p;
      s_instance_p = nullptr;
   }

   //! Add a new factory method identified by a std::string. A plugin can register a factory method within its ConfigurationItem.
   //! This factory can aftwards be used during creation process. \Note The function must be a global or static function (currently).
   //!
   //! \param[in] f_name     -- Identifier for this factory method
   //! \param[in] f_function -- Generic factory method
   //!
   //! E.g.
   //! addFactoryMethodGeneric( "myFun1", fun1 );
   //! addFactoryMethodGeneric( "myFun2", fun2 );
   //! addFactoryMethodGeneric( "myFun3", fun3 );
   //! addFactoryMethodGeneric( "myFun4", fun4 );
   template<typename T>
   tDiaResult addFactoryMethodGeneric( std::string f_name, T f_function )
   {
      DIA_TR_SCOPE();
      tDiaResult retCode { DIA_FAILED };

      // get type index of our function we will add to our repo
      auto type_index = std::type_index( typeid( f_function ) );

      DIA_TR_INF( "Adding Factory Method: %s -- from Type %s", f_name, type_index.name() );
      // add to repo -- retVal == std::pair(Iterator, true/false)
      auto retVal = m_factoryMethodRepoGeneric.insert( std::make_pair( f_name, std::make_pair( (voidFunctionType) f_function, type_index ) ) );

      if( retVal.second )
      {
         retCode = DIA_SUCCESS;
      }

      return retCode;
   }

   //! \param[in] f_name -- Identifier for this factory method
   //! \param[in] f_args -- Arguments of the factory method
   //!
   //! \return std::pair<tDiaResult, T> -- Return Code DIA_SUCCESS (function was called) or DIA_FAILED (function was not called)
   //!         and the return value of the called factory method.
   //!
   //! E.g. (you should always check return value, to ensure if the function was called or not)
   //!   std::pair<retCode, retVal> l_return = callFactoryMethodGeneric<int>( "fun3", 2 );
   //!   callFactoryMethodGeneric<void>( "fun1" );
   //!   callFactoryMethodGeneric<int>("fun2");
   //!   auto temp = callFactoryMethodGeneric<std::vector<int>>("fun4");
   //!
   template<typename T, typename ... Args>
   std::pair<tDiaResult, T> callFactoryMethodGeneric( std::string f_name, Args&&... f_args )
   {
      DIA_TR_SCOPE();
      // our return code, should be checked before we use retValue outside this function
      tDiaResult retCode { DIA_SUCCESS };
      // our return value of the factory method
      T retValue;

      DIA_TR_INF( "Searching and Calling function with MAP-ID: %s", f_name );
      auto mapIter = m_factoryMethodRepoGeneric.find( f_name );

      // check if we have such a function in our repo
      if( mapIter != m_factoryMethodRepoGeneric.end() )
      {
         auto mapVal = mapIter->second;

         auto typeCastedFun = reinterpret_cast<T ( * ) ( Args... )>( mapVal.first );
         // auto typeCastedFun = (T(*)(Args ...))(mapVal.first);

         if( std::type_index( typeid( typeCastedFun ) ) == mapVal.second )
         {
            DIA_TR_INF( "typeCastedFun and mapVal.second are equal." );
            DIA_TR_INF( "Calling function ..." );
            retValue = typeCastedFun( std::forward<Args>( f_args )... );
         }
         else
         {
            DIA_TR_WRN( "typeCastedFun and mapVal.second are NOT equal. (Currently, we have a lot of false positives.)" );
            DIA_TR_WRN( "typeCastedFun %s", std::type_index( typeid( typeCastedFun ) ).name() );
            DIA_TR_WRN( "mapVal.second %s", mapVal.second.name() );
            retCode = DIA_FAILED;
            // retValue = typeCastedFun( std::forward<Args>(f_args )... );
         }
      }
      else
      {
         DIA_TR_INF( "Could not find Factory Method: %s", f_name );
         retCode = DIA_FAILED;
      }

      return std::make_pair( retCode, retValue );
   }

   static Factory* s_instance_p;

protected:
   std::map<std::string, std::pair<voidFunctionType, std::type_index>> m_factoryMethodRepoGeneric;
};

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_FACTORY_H_INCLUDED
