/*!
 * \file
 *
 * \brief      Factory base class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FACTORY_H_INCLUDED
#define DIA_UCORE_FACTORY_H_INCLUDED
// project headers
#include "dia_core.h"
#include "dia_AnyType.h"

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <map>
#include <functional>
#include <typeinfo>
#include <typeindex>
#include <string>


namespace dia {

namespace ukernel {

class Plugin;
class Adapter;

/*! Mapping between Diagnostics Error-Code and NRC
 */
struct NRCConfig
{
   tDiaResult mErrCode; //!< internal diagnosis error code to be mapped to NRC
   uint8_t    mNRC;     //!< associated NRC
};

// every factory function pointer will be stored as this type
typedef void ( * voidFunctionType )( void );

using CbFuncFactoryMethod = std::function<tDiaResult ( std::vector<std::string> const& )>;

//-----------------------------------------------------------------------------

class Factory
{
public:
   virtual tDiaResult setup();
   virtual tDiaResult tearDown();

   //! This function should be use to create the adapters used in your Diagnostics System
   virtual tDiaResult makeAdapters() = 0;

   //! Getter for Adapters registered/added
   virtual std::list<std::shared_ptr<Adapter>> const& getAdapters() const;

   //! Will be called from uCore during initialization. Should be used to read config files and fill data
   //! into ConfigTree
   virtual tDiaResult makeConfigurations() = 0;

   //! This function should be used to create the plugins used in your Diagnostics System
   virtual tDiaResult makePlugins() = 0;

   //! Getter for Plugins registered/added
   virtual std::list<std::shared_ptr<Plugin>> const& getPlugins() const;

   // \TODO: to be removed later
   virtual tDiaResult makeEngines()         = 0;
   virtual tDiaResult makeProperties()      = 0;
   virtual tDiaResult makeServiceHandlers() = 0;
   virtual tDiaResult makeEvents()          = 0;

   //! map a diagnosis error code to an UDS negative response code (NRC)
   //!
   //! \param[in] f_errorCode -- Diagnostics error code (will be converted to an UDS negative response code (NRC))
   //!
   //! \return converted UDS negative response code (NRC)
   virtual uint8_t makeNRC( tDiaResult const f_errorCode ) const;

   //! load a single NRC Mapping
   //!
   //! \param[in] f_mapping -- NRC Mapping which will be added to the known mappings
   //!
   //! \return
   virtual tDiaResult loadNRCMapping( NRCConfig const& f_mapping );

   //! load a set of NRCs
   //!
   //! \param[in] f_mapping    -- NRC Mappings which will be added to the known mappings
   //! \param[in] f_numOfItems -- number of elements which will be added
   //!
   //! \return
   //!
   //! \deprecated Obsolete ... will be removed later
   virtual tDiaResult loadNRCMappings( NRCConfig const f_mapping[], uint16_t const f_numOfItems );

   //! load a set of NRCs
   //!
   //! \param[in] f_mapping -- NRC Mappings which will be added to the known mappings
   virtual tDiaResult loadNRCMappings( std::vector<NRCConfig> const& f_mapping );

   //! clear set of NRCs
   virtual void clearNRCmappings();

   //! Add a new factory method identified by a std::string. A plugin can register a factory method within its ConfigurationItem.
   //! This factory will afterwards be used during creation process.
   //!
   //! \param[in] f_name     -- Identifier for this factory method
   //! \param[in] f_function -- Factory method
   //!
   virtual void addFactoryMethod( std::string const& f_name, CbFuncFactoryMethod f_function );

   //! Get the Factory Method function pointer identified by ID (std::string)
   //!
   //! \param[in] f_name -- Name of the factory method in m_factoryMethodRepo
   //!
   //! \return std::function<tDiaResult( std::vector<std::string> const& )>
   virtual CbFuncFactoryMethod getFactoryMethod( std::string const& f_name ) const;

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
      auto type_index { std::type_index( typeid( f_function ) ) };

      DIA_TR_INF( "Adding Factory Method: %s -- from Type %s", f_name, type_index.name() );
      // add to repo -- retVal == std::pair(Iterator, true/false)
      auto retVal = m_factoryMethodRepoGeneric.insert( std::make_pair( f_name, std::make_pair( (voidFunctionType) f_function, type_index ) ) );

      if( retVal.second )
      {
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "Factory method already exists in map!" );
      }

      return retCode;
   }

   //! Check if Factory identified by f_name is available.
   //!
   //! \param[in] f_name -- Identifier for this factory method
   //!
   //! \return true if this Factory identified by f_name is available, otherwise false.
   bool hasFactoryMethodGeneric( std::string const& f_name ) const
   {
      bool retValue { false };

      DIA_TR_INF( "Searching function with MAP-ID: %s", f_name );
      auto mapIter = m_factoryMethodRepoGeneric.find( f_name );

      // check if we have such a function in our repo
      if( mapIter != m_factoryMethodRepoGeneric.end() )
      {
         retValue = true;
      }

      return retValue;
   }

   /// @brief getter for generic factory method with name f_name
   ///        Limitation: It must be a function without parameters, only the return type can be specified
   /// @tparam T1 return type of the function
   /// @param f_name name of the function
   /// @return T1
   template<typename T1>
   std::function<T1()> getFactoryMethodGeneric( std::string const& f_name )
   {
      auto mapIter = m_factoryMethodRepoGeneric.find( f_name );

      if( mapIter != m_factoryMethodRepoGeneric.end() )
      {
         // these 2 casts are necessary because it is not allowed to cast a void pointer directly
         // to a std::function pointer
         auto cast1 = ( T1 ( * ) () ) mapIter->second.first;
         auto cast2 = ( std::function<T1()> ) cast1;

         return cast2;
      }

      return nullptr;
   }

   // Alternative implementation (can be deleted when a generic solution was found)
   // Limitation: Two template parameter necessary, both must fit together (see following examples)
   // T1 is the C-Style function pointer ( i.e. std::shared_ptr<Configuration> ( * ) () )
   // T2 is the std::function pointer and the return value (i.e. std::function<std::shared_ptr<Configuration>( )>)
   //
   // template<typename T1, typename T2>
   // T2 getFactoryMethodGeneric( std::string const& f_name )
   // {
   //    auto mapIter = m_factoryMethodRepoGeneric.find( f_name );

   //    if( mapIter != m_factoryMethodRepoGeneric.end() )
   //    {
   //       auto cast1 = (T1) mapIter->second.first;
   //       auto cast2 = (T2) cast1;
   //       return cast2;
   //    }
   //    return nullptr;
   // }

   //! Remove a Factory method identified by f_name.
   //!
   //! \param[in] f_name -- Identifier for this factory method
   //!
   //! \return true if a Factory identified by f_name has been removed, otherwise false.
   bool deleteFactoryMethodGeneric( std::string const& f_name )
   {
      bool retValue { false };

      auto numberOfRemovedElements = m_factoryMethodRepoGeneric.erase( f_name );

      DIA_TR_INF( "We removed %u factory function with MAP-ID: %s", numberOfRemovedElements, f_name );

      if( 0U != numberOfRemovedElements )
      {
         retValue = true;
      }

      return retValue;
   }

   //! Call a Factory method if available.
   //!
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
   std::pair<tDiaResult, T> callFactoryMethodGeneric( std::string f_name, Args&& ... f_args )
   {
      DIA_TR_SCOPE();
      // our return code, should be checked before we use retValue outside this function
      tDiaResult retCode { DIA_SUCCESS };
      // our return value of the factory method
      T retValue {};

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

protected:
   Factory()
   {
      setup();
   }

   virtual ~Factory()
   {
      tearDown();
   }

protected:
   std::list<std::shared_ptr<Adapter>> m_adapterRep;    //!< adapter repository
   std::list<std::shared_ptr<Plugin>>  m_pluginRep;     //!< plugin repository

private:
   std::map<tDiaResult, NRCConfig> m_nrcRepository;     //!< repository of NRC code mapping


   //! Factory method repository. A factory can be registered and will be used during creation process.
   std::map<std::string, std::function<tDiaResult ( std::vector<std::string> const& )>> m_factoryMethodRepo;
   std::map<std::string, std::pair<voidFunctionType, std::type_index>>                  m_factoryMethodRepoGeneric;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FACTORY_H_INCLUDED
