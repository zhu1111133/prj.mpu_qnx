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
 * \copyright  (c) 2017-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MANAGER_H_INCLUDED
#define DIA_UCORE_MANAGER_H_INCLUDED

// C++ standard library headers
#include <map>

// project headers
#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_HashCalculator.h>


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
      DIA_IMPL_MAP_REPOSITORY_TEAR_DOWN_NEW( _Key, _Plugin, mPluginRep );
   }

   //! Setup method for the application (will iterate over all added plugins and perform setup for each of them)
   /*virtual*/ tDiaResult setup();

   //! shutdown method for the application
   //!
   //! \return tDiaResult
   virtual tDiaResult shutdown( void );

   //! Add a new test to the test controller object
   //!
   //! \param[in] plugin -- plugin which will be added to this manager
   //!
   //! \return tDiaResult
   virtual tDiaResult addPlugin( const std::shared_ptr<_Plugin> f_Plugin, bool f_ForceUpdate = false );

   //! Remove the plugin identified by a given key (UID)
   //!
   //! \param[in]
   //!
   //! \return tDiaResult
   virtual tDiaResult removePlugin( const _Key f_Key );

   //! query for the engine with the given ID
//   virtual tDiaResult queryPluginByName ( const std::string& name, _Plugin** plugin );

   //! Query for a plugin with a given ID (UID)
   //!
   //! \param[in]  key     -- key is used to identify the plugin
   //! \param[out] plugin  -- plugin identified by key
   //!
   //! \return tDiaResult
   virtual tDiaResult queryPluginByKey( _Key f_Key, std::shared_ptr<_Plugin>& f_pPlugin ) const;

   virtual const std::map<_Key, std::shared_ptr<_Plugin>>& getPlugins( void ) const
   {
      return mPluginRep;
   }

   //! Get the number of Plugins managed by this Manager
   //!
   //! \return number of plugins
   virtual size_t getNumberOfPlugins( void ) const
   {
      return mPluginRep.size();
   }

protected:
   std::map<_Key, std::shared_ptr<_Plugin>> mPluginRep;      //!< repository of engines managed by this controller
//   Lock mSyncObj;
};

//-----------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::setup( void )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   for( auto iter = mPluginRep.begin(); iter != mPluginRep.end(); ++iter )
   {
      DIA_TR_INF( "Name: %s, Key: 0x%08X, PluginAddr: 0x%08X", this->getName(), iter->first, iter->second.get() );
      std::shared_ptr<_Plugin> pPlugin = iter->second;

      if( nullptr != pPlugin )
      {
         if( DIA_SUCCESS != pPlugin->setup() )
         {
            DIA_TR_ERR( "FAILED TO SETUP PLUGIN (ADDR=0x%08X)", pPlugin.get() );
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

//-----------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::shutdown( void )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   for( auto repEntry: mPluginRep )
   {
      std::shared_ptr<_Plugin> pPlugin = repEntry.second;

      if( nullptr != pPlugin )
      {
         if( DIA_SUCCESS != pPlugin->shutdown() )
         {
            DIA_TR_ERR( "FAILED TO SHUTDOWN PLUGIN (ADDR=0x%08p)", pPlugin.get() );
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
   mPluginRep.clear();

   return retCode;
}

//-----------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::addPlugin( const std::shared_ptr<_Plugin> f_Plugin, bool f_ForceUpdate )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( nullptr != f_Plugin )
   {
      if( f_ForceUpdate )
      {
         DIA_TR_INF( "### ADDING (forced) PLUGIN (%s) TO REPOSITORY (ID=%d, ADDR=0x%08p) ###", f_Plugin->getName().c_str(), f_Plugin->getUID(), f_Plugin.get() );
         mPluginRep[f_Plugin->getUID()] = f_Plugin;
         retCode                        = DIA_SUCCESS;
      }
      else
      {
         const auto iter = mPluginRep.find( f_Plugin->getUID() );

         if( iter == mPluginRep.end() )
         {
            DIA_TR_INF( "### ADDING PLUGIN (%s) TO REPOSITORY (ID=%d, ADDR=0x%08p) ###", f_Plugin->getName().c_str(), f_Plugin->getUID(), f_Plugin.get() );
            mPluginRep[f_Plugin->getUID()] = f_Plugin;
            retCode                        = DIA_SUCCESS;
         }
         else
         {
            if( f_Plugin->getName() != iter->second->getName() )
            {
               // same UID although the names are equal
               DIA_TR_WRN( "### Detected UID collision (UID = 0x%08x, 1st Plugin = \"%s\", 2nd Plugin = \"%s\" ###", f_Plugin->getUID(), iter->second->getName(), f_Plugin->getName() );
               retCode = DIA_E_UID_COLLISION;
            }
            else
            {
               DIA_TR_WRN( "### Plugin already in Repo ... adding skipped. (UID = 0x%08x, 1st Plugin = \"%s\") ###", f_Plugin->getUID(), f_Plugin->getName() );
               retCode = DIA_E_ALREADY_EXISTS;
            }
         }
      }
   }
   else
   {
      DIA_TR_WRN( "f_Plugin is a nullptr." );
   }

   return retCode;
}

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::removePlugin( _Key f_Key )
{
   DIA_TR_SCOPE();

   const auto iter = mPluginRep.find( f_Key );

   if( iter == mPluginRep.end() )
   {
      return DIA_E_NOT_FOUND;
   }
   mPluginRep.erase( f_Key );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

template<typename _Plugin, typename _Key>
tDiaResult Manager<_Plugin, _Key>::queryPluginByKey( _Key f_Key, std::shared_ptr<_Plugin>& f_pPlugin ) const
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   const auto iter = mPluginRep.find( f_Key );

   if( iter != mPluginRep.end() )
   {
      f_pPlugin = iter->second;
      DIA_TR_INF( "### PLUGIN FOUND (ID=0x%08X, ADDR=0x%08X) ###", f_Key, f_pPlugin.get() );
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_INF( "### PLUGIN NOT FOUND (ID WAS 0x%08X) ###", f_Key );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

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
