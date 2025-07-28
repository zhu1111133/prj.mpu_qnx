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
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_MOCK_FACTORY_H_INCLUDED
#define DIA_UKERNEL_MOCK_FACTORY_H_INCLUDED

#include "dia_core.h"
#include "dia_AnyType.h"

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

// ----------------------------------------------------------------------------------------------------------------- //

class Factory //: public Factory
{
public:
   virtual tDiaResult setup()
   {
      return dia::DIA_SUCCESS;
   }

   virtual tDiaResult tearDown()
   {
      return dia::DIA_SUCCESS;
   }

   //! This function should be use to create the adapters used in your Diagnostics System
   //virtual tDiaResult makeAdapters( ) = 0;

   //! Getter for Adapters registered/added
   std::list<std::shared_ptr<Adapter>> const& getAdapters() const;

   //! Will be called from uCore during initialization. Should be used to read config files and fill data
   //! into ConfigTree
   //virtual tDiaResult makeConfigurations( ) = 0;

   //! This function should be used to create the plugins used in your Diagnostics System
   //virtual tDiaResult makePlugins( ) = 0;

   //! Getter for Plugins registered/added
   std::list<std::shared_ptr<Plugin>> const& getPlugins() const
   {
      return m_pluginRep;
   };

   // \TODO: to be removed later
   //virtual tDiaResult makeEngines( )         = 0;
   //virtual tDiaResult makeProperties( )      = 0;
   //virtual tDiaResult makeServiceHandlers( ) = 0;
   //virtual tDiaResult makeEvents( )          = 0;

   MOCK_METHOD0( makePlugins, tDiaResult() );
   MOCK_METHOD0( makeAdapters, tDiaResult() );
   MOCK_METHOD0( makeConfigurations, tDiaResult() );
   MOCK_METHOD0( makeEngines, tDiaResult() );
   MOCK_METHOD0( makeProperties, tDiaResult() );
   MOCK_METHOD0( makeServiceHandlers, tDiaResult() );
   MOCK_METHOD0( makeEvents, tDiaResult() );

   //! map a diagnosis error code to an UDS negative response code (NRC)
   //!
   //! \param[in] f_errorCode -- Diagnostics error code (will be converted to an UDS negative response code (NRC))
   //!
   //! \return converted UDS negative response code (NRC)
   virtual uint8_t makeNRC( tDiaResult const /*f_errorCode*/ ) const
   {
      return 42U;
   };

   //! load a single NRC Mapping
   //!
   //! \param[in] f_mapping -- NRC Mapping which will be added to the known mappings
   //!
   //! \return
   virtual tDiaResult loadNRCMapping( NRCConfig const& /*f_mapping*/ )
   {
      return DIA_SUCCESS;
   }

   //! load a set of NRCs
   //!
   //! \param[in] f_mapping    -- NRC Mappings which will be added to the known mappings
   //! \param[in] f_numOfItems -- number of elements which will be added
   //!
   //! \return
   //!
   //! \deprecated Obsolete ... will be removed later
   virtual tDiaResult loadNRCMappings( NRCConfig const /*f_mapping*/[], uint16_t const /*f_numOfItems*/ )
   {
      return DIA_SUCCESS;
   }

   //! load a set of NRCs
   //!
   //! \param[in] f_mapping -- NRC Mappings which will be added to the known mappings
   virtual tDiaResult loadNRCMappings( std::vector<NRCConfig> const& /*f_mapping*/ )
   {
      return DIA_SUCCESS;
   }

   //! clear set of NRCs
   virtual void clearNRCmappings()
   {
   }

   //! Add a new factory method identified by a std::string. A plugin can register a factory method within its ConfigurationItem.
   //! This factory will aftwards be used during creation process.
   //!
   //! \param[in] f_name     -- Identifier for this factory method
   //! \param[in] f_function -- Factory method
   //!
   void addFactoryMethod( std::string const& f_name, std::function<tDiaResult ( std::vector<std::string> const& )> f_function );

   //! Get the Factory Method function pointer identified by ID (std::string)
   //!
   //! \param[in] f_name -- Name of the factory method in m_factoryMethodRepo
   //!
   //! \return std::function<tDiaResult( std::vector<std::string> const& )>
   std::function<tDiaResult ( std::vector<std::string> const& )> getFactoryMethod( std::string const& f_name ) const;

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

      if( f_name.empty() )
      {
         return retCode;
      }

      // get type index of our function we will add to our repo
      auto l_type_index = std::type_index( typeid( f_function ) );

      DIA_TR_INF( "Adding Factory Method: %s -- from Type %s", f_name, l_type_index.name() );
      // add to repo -- retVal == std::pair(Iterator, true/false)
      auto retVal = m_factoryMethodRepo2.insert( std::make_pair( f_name, std::make_pair( (voidFunctionType) f_function, l_type_index ) ) );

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
      auto mapIter { m_factoryMethodRepo2.find( f_name ) };

      // check if we have such a function in our repo
      if( mapIter != m_factoryMethodRepo2.end() )
      {
         auto mapVal { mapIter->second };

         auto typeCastedFun { reinterpret_cast<T ( * ) ( Args... )>( mapVal.first ) };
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

public:
   Factory()
   {
      setup();
   }

   virtual ~Factory()
   {
      tearDown();
   }

protected:
   std::list<std::shared_ptr<Plugin>>  m_pluginRep;     //!< plugin repository
   std::list<std::shared_ptr<Adapter>> m_adapterRep;    //!< adapter repository
   std::map<tDiaResult, NRCConfig>     m_nrcRepository; //!< repository of NRC code mapping

   //! Factory method repository. A factory can be registered and will be used during creation process.
   std::map<std::string, std::function<tDiaResult ( std::vector<std::string> const& )>> m_factoryMethodRepo;
   std::map<std::string, std::pair<voidFunctionType, std::type_index>>                  m_factoryMethodRepo2;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_FACTORY_H_INCLUDED
