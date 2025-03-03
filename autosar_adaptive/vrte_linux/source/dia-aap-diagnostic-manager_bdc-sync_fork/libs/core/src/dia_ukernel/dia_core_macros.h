/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CORE_MACROS_H_INCLUDED
#define DIA_UCORE_CORE_MACROS_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers
#include <memory>


#define DIA_SHOW_PRAGMAS   0

#if DIA_SHOW_PRAGMAS
// activate this macro e.g. to see the settings of feature toggles while compiling
// Note that we need a two step approach to print "WARNING #x" or "MESSAGE #x", because
// string concatenation is not done before _Pragma arguments are evaluated.
   #define COMPILE_PRAGMA_STRING( string )   _Pragma(#string)

   #if defined( __GNUC__ )
      #define DIA_PRAGMA_MESSAGE( string )   COMPILE_PRAGMA_STRING( message string )
      #define DIA_PRAGMA_WARNING( string )   COMPILE_PRAGMA_STRING( GCC warning string )
   #else
      #define DIA_PRAGMA_MESSAGE( string )   COMPILE_PRAGMA_STRING( MESSAGE( " " #string ) )
      #define DIA_PRAGMA_WARNING( string )   COMPILE_PRAGMA_STRING( WARNING( " " #string ) )
   #endif

#else
// default definition for this macro which results in 'nothing'
   #define DIA_PRAGMA_MESSAGE( string )
   #define DIA_PRAGMA_WARNING( string )
#endif

#define DECL_DEPRECATED_DEFAULT_CONSTRUCTOR( class ) \
protected:                                           \
   /**
    * \brief deleted constructor
    */ \
   class( void ) = delete

#define DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( class ) \
protected:                                                              \
   /**
    * \brief deprecated copy constructor
    */                                     \
   class( const class& /*obj*/ ) = delete; \
                                           \
   /**
    * \brief deprecated assignment operator
    */ \
   class& operator =( const class& /*obj*/ ) & = delete


#define DECL_DEFAULT_CONSTRUCTOR_AND_DESTRUCTOR( class ) \
public:                                                  \
   /**
    * \brief default constructor
    */      \
   class(); \
   /**
    * \brief default destructor
    */ \
   virtual ~class()

#define DECL_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( class ) \
protected:                                                   \
   /**
    * \brief deprecated copy constructor
    */                                                                                            \
   [[deprecated("Do not use anymore or replace in using class by individual copy constructor.")]] \
   class( const class& obj ) = default;                                                           \
                                                                                                  \
   /**
    * \brief deprecated assignment operator
    */                                                                                              \
   [[deprecated("Do not use anymore or replace in using class by individual assigment operator.")]] \
   class& operator =( const class& obj ) = default;

#define DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( class ) \
   /**
    * \brief deleted copy constructor
    */                                     \
   class( const class& /*obj*/ ) = delete; \
                                           \
   /**
    * \brief deleted assignment operator
    */ \
   class& operator =( const class& /*obj*/ ) = delete

#define DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( class ) \
protected:                                                 \
   static class * mpInstance;                              \
                                                           \
public:                                                    \
   static class* getInstance();                            \
   static void deleteInstance()

#define DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_NEW( class ) \
protected:                                                     \
   static std::shared_ptr<class> mpInstance;                   \
                                                               \
public:                                                        \
   static std::shared_ptr<class> getInstance();                \
   static void deleteInstance();

#define DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( class ) \
protected:                                                                         \
   static class* mpInstance;                                                       \
                                                                                   \
public:                                                                            \
   static class* getInstance();                                                    \
   static void deleteInstance();                                                   \
                                                                                   \
protected:                                                                         \
   virtual tDiaResult setup();                                                     \
   virtual tDiaResult tearDown()

#define DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN_NEW( class ) \
protected:                                                                             \
   static std::shared_ptr<class> mpInstance;                                           \
                                                                                       \
public:                                                                                \
   static std::shared_ptr<class> getInstance();                                        \
   static void deleteInstance();                                                       \
                                                                                       \
protected:                                                                             \
   virtual tDiaResult setup();                                                         \
   virtual tDiaResult tearDown()

#define DECL_FACTORY_OBJECT_CONSTRUCTOR_AND_DESTRUCTOR( class ) \
protected:                                                      \
   static class * mpInstance;                                   \
                                                                \
public:                                                         \
   static class* createObject();                                \
   static tVoid destroyObject()

/* -- LINT: Use if paramter should be neglected without LINT objection */
#define DIA_M_PARAMETER_INTENTIONALLY_UNUSED( x )               (void) ( x );
#define DIA_M_RETURNCODE_INTENTIONALLY_IGNORED( x )             (void) ( x );
#define DIA_M_LAST_ASSIGNED_VALUE_INTENTIONALLY_NOT_USED( x )   (void) ( x );

//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_SINGLETON( className ) \
   className*                           \
   className::mpInstance { nullptr };   \
                                        \
   className*                           \
   className::getInstance()             \
   {                                    \
      if( nullptr == mpInstance )       \
      {                                 \
         mpInstance = new( className ); \
      }                                 \
                                        \
      return mpInstance;                \
   }                                    \
                                        \
   void                                 \
   className::deleteInstance()          \
   {                                    \
      if( nullptr != mpInstance )       \
      {                                 \
         delete mpInstance;             \
         mpInstance = nullptr;          \
      }                                 \
   }

//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_SINGLETON_NEW( className )          \
   std::shared_ptr<className>                        \
   className::mpInstance = nullptr;                  \
                                                     \
   std::shared_ptr<className>                        \
   className::getInstance()                          \
   {                                                 \
      if( nullptr == mpInstance )                    \
      {                                              \
         mpInstance = std::make_shared<className>(); \
      }                                              \
                                                     \
      return mpInstance;                             \
   }                                                 \
                                                     \
   void                                              \
   className::deleteInstance()                       \
   {                                                 \
      if( nullptr != mpInstance )                    \
      {                                              \
         /*delete*/ mpInstance.reset();              \
         mpInstance = nullptr;                       \
      }                                              \
   }


//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( className ) \
   className*                                                   \
   className::mpInstance { nullptr };                           \
                                                                \
   className*                                                   \
   className::getInstance()                                     \
   {                                                            \
      if( nullptr == mpInstance )                               \
      {                                                         \
         mpInstance = new( className );                         \
         if( nullptr != mpInstance )                            \
         {                                                      \
            if( mpInstance->setup() != DIA_SUCCESS )            \
            {                                                   \
               delete mpInstance;                               \
               mpInstance = nullptr;                            \
            }                                                   \
         }                                                      \
      }                                                         \
                                                                \
      return mpInstance;                                        \
   }                                                            \
                                                                \
   void                                                         \
   className::deleteInstance()                                  \
   {                                                            \
      if( nullptr != mpInstance )                               \
      {                                                         \
         (void) mpInstance->tearDown();                         \
         delete mpInstance;                                     \
         mpInstance = nullptr;                                  \
      }                                                         \
   }

//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN_NEW( className ) \
   std::shared_ptr<className>                                       \
   className::mpInstance = nullptr;                                 \
                                                                    \
   std::shared_ptr<className>                                       \
   className::getInstance()                                         \
   {                                                                \
      if( nullptr == mpInstance )                                   \
      {                                                             \
         mpInstance = std::make_shared<className>();                \
         if( nullptr != mpInstance )                                \
         {                                                          \
            if( mpInstance->setup() != DIA_SUCCESS )                \
            {                                                       \
               mpInstance.reset();                                  \
               mpInstance = nullptr;                                \
            }                                                       \
         }                                                          \
      }                                                             \
                                                                    \
      return mpInstance;                                            \
   }                                                                \
                                                                    \
   void                                                             \
   className::deleteInstance()                                      \
   {                                                                \
      if( nullptr != mpInstance )                                   \
      {                                                             \
         (void) mpInstance->tearDown();                             \
         /*delete*/ mpInstance.reset();                             \
         mpInstance = nullptr;                                      \
      }                                                             \
   }

//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_FACTORY_OBJECT( className ) \
   className*                                \
   className::mpInstance = nullptr;          \
                                             \
   className*                                \
   className::createObject()                 \
   {                                         \
      if( nullptr == mpInstance )            \
      {                                      \
         mpInstance = new( className );      \
         if( nullptr != mpInstance )         \
         {                                   \
            (void) mpInstance->setup();      \
         }                                   \
      }                                      \
                                             \
      return mpInstance;                     \
   }                                         \
                                             \
   void                                      \
   className::destroyObject()                \
   {                                         \
      if( nullptr != mpInstance )            \
      {                                      \
         (void) mpInstance->tearDown();      \
         delete mpInstance;                  \
         mpInstance = nullptr;               \
      }                                      \
   }

//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_LIST_REPOSITORY_TEAR_DOWN( repType, repName )  \
   if( ( repName ).size() )                                     \
   {                                                            \
      std::list<repType*>::iterator iter = ( repName ).begin(); \
      for( ; iter != ( repName ).end(); ++iter )                \
      {                                                         \
         delete( *iter );                                       \
      }                                                         \
      ( repName ).clear();                                      \
   }

//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_SET_REPOSITORY_TEAR_DOWN( repType, repName )  \
   if( ( repName ).size() )                                    \
   {                                                           \
      std::set<repType*>::iterator iter = ( repName ).begin(); \
      for( ; iter != ( repName ).end(); ++iter )               \
      {                                                        \
         delete( *iter );                                      \
      }                                                        \
      ( repName ).clear();                                     \
   }

//-------------------------------------------------------------------------------------------------

#define DIA_IMPL_VECTOR_REPOSITORY_TEAR_DOWN( repType, repName )  \
   if( ( repName ).size() )                                       \
   {                                                              \
      std::vector<repType*>::iterator iter = ( repName ).begin(); \
      for( ; iter != ( repName ).end(); ++iter )                  \
      {                                                           \
         delete( *iter );                                         \
      }                                                           \
      ( repName ).clear();                                        \
   }

//-------------------------------------------------------------------------------------------------

//! TearDown for std::map with raw pointer
#define DIA_IMPL_MAP_REPOSITORY_TEAR_DOWN( repType1, repType2, repName )                   \
   if( !( repName ).empty() )                                                              \
   {                                                                                       \
      auto /*typename std::map<repType1,repType2*>::iterator*/ iter = ( repName ).begin(); \
      for( ; iter != ( repName ).end(); ++iter )                                           \
      {                                                                                    \
         delete iter->second;                                                              \
      }                                                                                    \
      ( repName ).clear();                                                                 \
   }

//! TearDown for std::map with std::shared_ptr<>
#define DIA_IMPL_MAP_REPOSITORY_TEAR_DOWN_NEW( repType1, repType2, repName )    \
   if( ( repName ).size() )                                                     \
   {                                                                            \
      /* iterate through map and reset all stored shared_ptr */                 \
      for( auto iter = ( repName ).begin(); iter != ( repName ).end(); ++iter ) \
      {                                                                         \
         ( iter->second ).reset();                                              \
      }                                                                         \
      ( repName ).clear();                                                      \
   }

//-------------------------------------------------------------------------------------------------

#define DIA_RETURN_METHOD_NOT_IMPLEMENTED( traceMessage )             \
   DIA_TR_WRN( "##### NOT_IMPLEMENTED: %s #####", ( traceMessage ) ); \
   return DIA_E_NOT_IMPLEMENTED

//-------------------------------------------------------------------------------------------------

#define DIA_RETURN_PROPERTY_BASED_METHOD_NOT_IMPLEMENTED( propID, traceMessage )                  \
   DIA_TR_WRN( "##### NOT_IMPLEMENTED (PROPID=0x%08x): %s #####", ( propID ), ( traceMessage ) ); \
   return DIA_E_NOT_IMPLEMENTED

#define DIA_DECL_INTERFACE_UID( uid ) \
public:                               \
   static dia::IID getUID( void ) { return (dia::IID) ( uid ); }

#define DIA_DECL_INTERFACE_VERSION_MAJOR( versionMajor ) \
public:                                                  \
   static uint16_t getVersionMajor( void ) { return( versionMajor ); }

#define DIA_DECL_INTERFACE_VERSION_MINOR( versionMinor ) \
public:                                                  \
   static uint16_t getVersionMinor( void ) { return( versionMinor ); }

#define DIA_DECL_INTERFACE_VERSION_PATCH( versionPatch ) \
public:                                                  \
   static uint16_t getVersionPatch( void ) { return( versionPatch ); }

#define DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR( versionMajor, versionMinor ) \
public:                                                                      \
   static uint16_t getVersionMajor( void ) { return( versionMajor ); }       \
   static uint16_t getVersionMinor( void ) { return( versionMinor ); }       \
   static uint16_t getVersionPatch( void ) { return 0; }                     \
   static void getVersion( uint16_t & major, uint16_t & minor, uint16_t & patch ) { major = ( versionMajor );minor = ( versionMinor );patch = 0; }

#define DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR_PATCH( versionMajor, versionMinor, versionPatch ) \
public:                                                                                          \
   static uint16_t getVersionMajor( void ) { return( versionMajor ); }                           \
   static uint16_t getVersionMinor( void ) { return( versionMinor ); }                           \
   static uint16_t getVersionPatch( void ) { return( versionPatch ); }                           \
   static void getVersion( uint16_t & major, uint16_t & minor, uint16_t & patch ) { major = ( versionMajor );minor = ( versionMinor );patch = versionPatch; }

#define DIA_DECL_INTERFACE_IID( uid ) \
public:                               \
   static dia::IID getUID( void ) { return (dia::IID) ( uid ); }

#define DIA_DECLARE_TRACE_CONTEXT( f_ctxtName )                              \
   ukernel::LogContextID getTraceContext()                                   \
   {                                                                         \
      constexpr char               strTraceContextName[] { ( f_ctxtName ) }; \
      static ukernel::LogContextID ctxtId { 0U };                            \
      if( !ctxtId )                                                          \
      {                                                                      \
         ctxtId = ukernel::Logger::getTraceContext( strTraceContextName );   \
      }                                                                      \
      return ctxtId;                                                         \
   }

// for backward compatibility
#define DIA_IMPL_TRACE_CONTEXT( f_ctxtName )   DIA_DECLARE_TRACE_CONTEXT( f_ctxtName )

#ifdef DIA_C_CTC_OPTION
#define _STRINGIFY( x )                        #x
#define STRINGIFY( x )                         _STRINGIFY( x )
#define NONCOVERED_BRANCH( annotation )        _Pragma( STRINGIFY( CTC ANNOTATION annotation ) )
#else
#define NONCOVERED_BRANCH( annotation )
#endif // DIA_C_CTC_OPTION

#endif // DIA_UCORE_CORE_MACROS_H_INCLUDED
