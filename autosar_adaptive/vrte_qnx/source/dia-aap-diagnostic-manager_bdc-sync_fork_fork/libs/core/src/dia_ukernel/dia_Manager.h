/*!
 * \file
 *
 * \brief      Manager Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MANAGER_H_INCLUDED
#define DIA_UCORE_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_HashCalculator.h>

// 3rd library headers

// C++ standard library headers
#include <map>


namespace dia {

namespace ukernel {

template<typename _Plugin, typename _Key = UID>
class Manager
   : public ObjectWithUID
{
   Manager() = delete;

public:
   //! Constructor
   //!
   //! \param[in] f_name - Name used for UID generation
   explicit Manager( std::string const f_name )
      : Object(),
        ObjectWithUID( std::move( f_name ) )
   {
   }

   //! Destructor
   //! Will clear repository by resetting all shared_ptr<>
   ~Manager() override
   {
      DIA_IMPL_MAP_REPOSITORY_TEAR_DOWN_NEW( _Key, _Plugin, m_pluginRep );
   }

   //! Setup method for the manager.  Will iterate over all registered plugins and call setup for each of them.
   //!
   //! \attention Do not mark as virtual since we dont want to give the end user possibility to override this method.
   //!
   //! \return Result of a setup call at all registered plugins.
   //! \retval DIA_SUCCESS             -- if we could perform setup successfully for *ALL* plugins
   //! \retval DIA_FAILED              -- if at least one plugin's setup call is failing
   //! \retval DIA_E_INVALID_POINTER   -- if at least one plugin is a nullptr
   tDiaResult setup();

   //! shutdown method for the manager. Will iterate over all registered plugins and call shutdown for each of them.
   //!
   //! \attention Do not mark as virtual since we dont want to give the end user possibility to override this method.
   //!
   //! \return Result of a shutdown call at all registered plugins.
   //! \retval DIA_SUCCESS             -- if we could perform shutdown successfully for *ALL* plugins
   //! \retval DIA_FAILED              -- if at least one plugin's shutdown call is failing
   //! \retval DIA_E_INVALID_POINTER   -- if at least one plugin is a nullptr
   tDiaResult shutdown();

   //! Add a new test to the test controller object
   //!
   //! \param[in] f_plugin      -- plugin which will be added to this manager
   //! \param[in] f_forceUpdate -- true: replace a plugin if it exists, otherwise keep already existing plugin
   //!
   //! \return tDiaResult
   virtual tDiaResult addPlugin( const std::shared_ptr<_Plugin> f_plugin_sp, bool f_forceUpdate = false );

   //! Remove the plugin identified by a given key (UID)
   //!
   //! \param[in] f_key -- identifier for plugin which shall be removed
   //!
   //! \return tDiaResult
   virtual tDiaResult removePlugin( const _Key f_key );

   //! query for the engine with the given ID
//   virtual tDiaResult queryPluginByName ( const std::string& name, _Plugin** plugin );

   //! Query for a plugin with a given ID (UID)
   //!
   //! \param[in]  f_key       -- key is used to identify the plugin
   //! \param[out] f_plugin_sp -- plugin identified by key
   //!
   //! \retval DIA_SUCCESS -- if we could find the plugin
   //! \retval DIA_FAILED  -- if we could not find the plugin
   virtual tDiaResult queryPluginByKey( _Key f_key, std::shared_ptr<_Plugin>& f_plugin_sp ) const;

   //! Get repository with all the plugins registered to this manager
   virtual const std::map<_Key, std::shared_ptr<_Plugin>>& getPlugins() const
   {
      return m_pluginRep;
   }

   //! Get the number of Plugins managed by this Manager
   //!
   //! \return number of plugins
   virtual size_t getNumberOfPlugins() const
   {
      return m_pluginRep.size();
   }

protected:
   std::map<_Key, std::shared_ptr<_Plugin>>  m_pluginRep {};             //!< repository of engines managed by this controller
   std::map<_Key, std::shared_ptr<_Plugin>>& mPluginRep { m_pluginRep }; //!< deprecated, use m_pluginRep instead
};

// ------------------------------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::setup()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   for( auto iter = m_pluginRep.begin(); iter != m_pluginRep.end(); ++iter )
   {
      DIA_TR_INF( "Name: %s, Key: 0x%08X, PluginAddr: 0x%08X", this->getName(), iter->first, iter->second.get() );
      std::shared_ptr<_Plugin> plugin_sp { iter->second };

      if( nullptr != plugin_sp )
      {
         if( DIA_SUCCESS != plugin_sp->setup() )
         {
            DIA_TR_ERR( "FAILED TO SETUP PLUGIN (ADDR=0x%08X)", plugin_sp.get() );
            retCode = DIA_FAILED;
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "mPlugin is a nullptr" );
         retCode = DIA_E_INVALID_POINTER;
         break;
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::shutdown()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   for( auto repEntry: m_pluginRep )
   {
      std::shared_ptr<_Plugin> plugin_sp { repEntry.second };

      if( nullptr != plugin_sp )
      {
         if( DIA_SUCCESS != plugin_sp->shutdown() )
         {
            DIA_TR_ERR( "FAILED TO SHUTDOWN PLUGIN (ADDR=0x%08p)", plugin_sp.get() );
            retCode = DIA_FAILED;
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "mPlugin is a nullptr" );
         retCode = DIA_FAILED;
         break;
      }
   }
   m_pluginRep.clear();

   return retCode;
}

// ------------------------------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::addPlugin( const std::shared_ptr<_Plugin> f_plugin_sp, bool f_forceUpdate )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_plugin_sp )
   {
      if( f_forceUpdate )
      {
         DIA_TR_INF( "### ADDING (forced) PLUGIN (%s) TO REPOSITORY (ID=%d, ADDR=0x%08p) ###", f_plugin_sp->getName().c_str(), f_plugin_sp->getUID(), f_plugin_sp.get() );
         m_pluginRep[f_plugin_sp->getUID()] = f_plugin_sp;
         retCode                            = DIA_SUCCESS;
      }
      else
      {
         const auto iter = m_pluginRep.find( f_plugin_sp->getUID() );

         if( iter == m_pluginRep.end() )
         {
            DIA_TR_INF( "### ADDING PLUGIN (%s) TO REPOSITORY (ID=%d, ADDR=0x%08p) ###", f_plugin_sp->getName().c_str(), f_plugin_sp->getUID(), f_plugin_sp.get() );
            m_pluginRep[f_plugin_sp->getUID()] = f_plugin_sp;
            retCode                            = DIA_SUCCESS;
         }
         else
         {
            if( f_plugin_sp->getName() != iter->second->getName() )
            {
               // same UID although the names are equal
               DIA_TR_WRN( "### Detected UID collision (UID = 0x%08x, 1st Plugin = \"%s\", 2nd Plugin = \"%s\" ###", f_plugin_sp->getUID(), iter->second->getName(), f_plugin_sp->getName() );
               retCode = DIA_E_UID_COLLISION;
            }
            else
            {
               DIA_TR_WRN( "### Plugin already in Repo ... adding skipped. (UID = 0x%08x, 1st Plugin = \"%s\") ###", f_plugin_sp->getUID(), f_plugin_sp->getName() );
               retCode = DIA_E_ALREADY_EXISTS;
            }
         }
      }
   }
   else
   {
      DIA_TR_WRN( "f_plugin_sp is a nullptr." );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::removePlugin( _Key f_key )
{
   DIA_TR_SCOPE();

   const auto iter = m_pluginRep.find( f_key );

   if( iter == m_pluginRep.end() )
   {
      return DIA_E_NOT_FOUND;
   }
   m_pluginRep.erase( f_key );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::queryPluginByKey( _Key f_key, std::shared_ptr<_Plugin>& f_plugin_sp ) const
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   const auto iter = m_pluginRep.find( f_key );

   if( iter != m_pluginRep.end() )
   {
      f_plugin_sp = iter->second;
      DIA_TR_INF( "### PLUGIN FOUND (ID=0x%08X, ADDR=0x%08X) ###", f_key, f_plugin_sp.get() );
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_INF( "### PLUGIN NOT FOUND (ID WAS 0x%08X) ###", f_key );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

//tDiaResult
//EngineManager::queryEngine ( const char* name, Engine** ppEngine )
//{
//   DIA_TR_SCOPE();
//   return this->queryEngine(dia_getHashCodeFromString(name),ppEngine);
//}

} // namespace ukernel

} // namespace dia

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Base class for all functor classes
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//class dia_Functor
//{
//public:
//   //! class constructor
//   dia_Functor ( void ) {}
//   //! overloaded () operator. Via this operator an object can be used like a function
//   virtual tDiaResult operator() ( void ) = 0;
//   //! class destructor
//   virtual ~dia_Functor () {}
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions without arguments
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T>
//class dia_FunctorNoArgs
//   : public dia_Functor
//{
//   typedef tDiaResult (_T::*MemFuncPtr) ( /*dia_Functor**/ );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorNoArgs ( _T* pObj, MemFuncPtr pFuncPtr ) : mpObj(pObj), mpMemberFunc(pFuncPtr) {}
//   //! class destructor
//   virtual ~dia_FunctorNoArgs () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { return (*mpObj.*mpMemberFunc)(); }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorNoArgs ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions without arguments
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T>
//class dia_FunctorNoArgsNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( /*dia_Functor**/ );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorNoArgsNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr ) : mpObj(pObj), mpMemberFunc(pFuncPtr) {}
//   //! class destructor
//   virtual ~dia_FunctorNoArgsNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorNoArgsNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with one argument
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//// derived template class
//template <class _T, typename _P1>
//class dia_FunctorOneArg
//   : public dia_Functor
//{
//   typedef tDiaResult (_T::*MemFuncPtr) ( _P1 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorOneArg ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1) {}
//   //! class destructor
//   virtual ~dia_FunctorOneArg () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { return (*mpObj.*mpMemberFunc)(mArg1); }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorOneArg ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with one argument
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//// derived template class
//template <class _T, typename _P1>
//class dia_FunctorOneArgNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( _P1 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorOneArgNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1) {}
//   //! class destructor
//   virtual ~dia_FunctorOneArgNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(mArg1); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorOneArgNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//};
//
//// derived template class
//template <class _T, typename _P1>
//class dia_FunctorOneRefArgNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( const _P1& );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorOneRefArgNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr, _P1& arg1 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1) {}
//   //! class destructor
//   virtual ~dia_FunctorOneRefArgNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(mArg1); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorOneRefArgNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with one argument of template type
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//// derived template class
//template <class _T, class _T2, template <typename, typename> class _T3 >
//class dia_FunctorOneTemplateArgNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( const _T3<_T2, std::allocator<_T2> >& );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorOneTemplateArgNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr, const _T3<_T2,std::allocator<_T2> >& arg1 )
//      : mpObj(pObj),
//        mpMemberFunc(pFuncPtr),
//        mArg1(arg1)
//   {}
//
//   //! class destructor
//   virtual ~dia_FunctorOneTemplateArgNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(mArg1); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorOneTemplateArgNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _T3<_T2, std::allocator<_T2> > mArg1;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with two arguments
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T, typename _P1, typename _P2>
//class dia_FunctorTwoArgs
//   : public dia_Functor
//{
//   typedef tDiaResult (_T::*MemFuncPtr) ( _P1, _P2 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorTwoArgs ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2) {}
//   //! class destructor
//   virtual ~dia_FunctorTwoArgs () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { return (*mpObj.*mpMemberFunc)(mArg1,mArg2); }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorTwoArgs ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with one argument
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//// derived template class
//template <class _T, typename _P1, typename _P2>
//class dia_FunctorTwoArgsNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( _P1, _P2 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorTwoArgsNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2) {}
//   //! class destructor
//   virtual ~dia_FunctorTwoArgsNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(mArg1,mArg2); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorTwoArgsNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with three arguments
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T, typename _P1, typename _P2, typename _P3>
//class dia_FunctorThreeArgs
//   : public dia_Functor
//{
//   typedef tDiaResult (_T::*MemFuncPtr) ( _P1, _P2, _P3 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorThreeArgs ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2, _P3 arg3 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2), mArg3(arg3) {}
//   //! class destructor
//   virtual ~dia_FunctorThreeArgs () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { return (*mpObj.*mpMemberFunc)(mArg1,mArg2,mArg3); }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorThreeArgs ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//    //!
//    _P3 mArg3;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with three arguments no return value
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//// derived template class
//template <class _T, typename _P1, typename _P2, typename _P3>
//class dia_FunctorThreeArgsNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( _P1, _P2, _P3 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorThreeArgsNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2, _P3 arg3 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2), mArg3(arg3) {}
//   //! class destructor
//   virtual ~dia_FunctorThreeArgsNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(mArg1,mArg2,mArg3); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorThreeArgsNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//    //!
//    _P3 mArg3;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with four arguments
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T, typename _P1, typename _P2, typename _P3, typename _P4>
//class dia_FunctorFourArgs
//   : public dia_Functor
//{
//   typedef tDiaResult (_T::*MemFuncPtr) ( _P1, _P2, _P3, _P4 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorFourArgs ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2, _P3 arg3, _P4 arg4 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2), mArg3(arg3), mArg4(arg4) {}
//   //! class destructor
//   virtual ~dia_FunctorFourArgs () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { return (*mpObj.*mpMemberFunc)(mArg1,mArg2,mArg3,mArg4); }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorFourArgs ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//    //!
//    _P3 mArg3;
//    //!
//    _P4 mArg4;
//};
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with four arguments no return value
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T, typename _P1, typename _P2, typename _P3, typename _P4>
//class dia_FunctorFourArgsNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( _P1, _P2, _P3, _P4 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorFourArgsNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2, _P3 arg3, _P4 arg4 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2), mArg3(arg3), mArg4(arg4) {}
//   //! class destructor
//   virtual ~dia_FunctorFourArgsNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(mArg1,mArg2,mArg3,mArg4); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorFourArgsNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//    //!
//    _P3 mArg3;
//    //!
//    _P4 mArg4;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with five arguments
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T, typename _P1, typename _P2, typename _P3, typename _P4, typename _P5>
//class dia_FunctorFiveArgs
//   : public dia_Functor
//{
//   typedef tDiaResult (_T::*MemFuncPtr) ( _P1, _P2, _P3, _P4, _P5 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorFiveArgs ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2, _P3 arg3, _P4 arg4, _P5 arg5 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2), mArg3(arg3), mArg4(arg4), mArg5(arg5) {}
//   //! class destructor
//   virtual ~dia_FunctorFiveArgs () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { return (*mpObj.*mpMemberFunc)(mArg1,mArg2,mArg3,mArg4,mArg5); }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorFiveArgs ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//    //!
//    _P3 mArg3;
//    //!
//    _P4 mArg4;
//    //!
//    _P5 mArg5;
//};
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class for member functions with Five arguments no return value
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////derived class
//template <class _T, typename _P1, typename _P2, typename _P3, typename _P4, typename _P5>
//class dia_FunctorFiveArgsNoReturnValue
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) ( _P1, _P2, _P3, _P4, _P5 );
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorFiveArgsNoReturnValue ( _T* pObj, MemFuncPtr pFuncPtr, _P1 arg1, _P2 arg2, _P3 arg3, _P4 arg4, _P5 arg5 ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mArg1(arg1), mArg2(arg2), mArg3(arg3), mArg4(arg4), mArg5(arg5) {}
//   //! class destructor
//   virtual ~dia_FunctorFiveArgsNoReturnValue () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { (*mpObj.*mpMemberFunc)(mArg1,mArg2,mArg3,mArg4,mArg5); return DIA_SUCCESS; }
//
//    //! deprecated default constructor without implementation
//   dia_FunctorFiveArgsNoReturnValue ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //!
//    _P1 mArg1;
//    //!
//    _P2 mArg2;
//    //!
//    _P3 mArg3;
//    //!
//    _P4 mArg4;
//    //!
//    _P5 mArg5;
//};
//
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////
//// Functor class ...
////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//template <class _T>
//class dia_FunctorImpl
//   : public dia_Functor
//{
//   typedef void (_T::*MemFuncPtr) (void*,dia_Functor*) const;
//
//public:
//   //! constructor - takes pointer to an object and pointer to a member function
//   dia_FunctorImpl ( _T* pObj, MemFuncPtr pFuncPtr, void* pArg ) : mpObj(pObj), mpMemberFunc(pFuncPtr), mpArg(pArg) {}
//   //! class destructor
//   virtual ~dia_FunctorImpl () {}
//
//   //! override operator "()" in order to call the member function with stored argument
//   virtual tDiaResult operator() ( void ) { return (*mpObj.*mpMemberFunc)(mpArg,this); }
//
//    //! deprecated default constructor without implementation
//    dia_FunctorImpl ( void ) = delete;
//
//private:
//    //! pointer to object
//    _T* mpObj;
//    //! function pointer
//    MemFuncPtr mpMemberFunc;
//    //! argument which has to be passed when calling the function
//    void* mpArg;
//};
//

#endif // DIA_UCORE_MANAGER_H_INCLUDED
