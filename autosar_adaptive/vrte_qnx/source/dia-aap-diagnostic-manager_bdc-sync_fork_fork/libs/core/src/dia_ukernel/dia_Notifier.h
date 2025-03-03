/*!
 * \file
 *
 * \brief      Template class used to broadcast notification to a defined set of listeners
 *
 * \details    Template class used to broadcast notification to a defined set of listeners
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2011-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_NOTIFIER_H_INCLUDED
#define DIA_UCORE_NOTIFIER_H_INCLUDED
// project headers
#include <dia_Object.h>

// 3rd library headers

// C++ standard library headers
#include <list>


namespace dia {

namespace ukernel {

class NotifierBase
   : public virtual Object
{
public:
   NotifierBase() = default;

   ~NotifierBase() override = default;

   //! clear the respository of listeners
   void clear();

   //! attach a new listener to this notifier
   virtual tDiaResult attachListener( void* pListener );

   //! detach the given listener from the repository
   virtual tDiaResult detachListener( void* pListener );

   //! merge registered listeners from given notifier object
   void mergeListeners( const NotifierBase& f_Notifier );

   //! return list of listener registered at the notifier object
   const std::list<void*>& getListeners() const;

protected:
   std::list<void*> mListenerRep;
};

template<typename TListenerType>
class Notifier
   : public NotifierBase
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( Notifier );

public:
   //! class constructor
   Notifier()
      : Object(),
        NotifierBase()
   {
   }

   //! class destructor
   ~Notifier() override
   {
   }

   //! attach a new listener to this notifier
   virtual tDiaResult attachListener( TListenerType* pListener )
   {
      return NotifierBase::attachListener( static_cast<void*>( pListener ) );
   }

   //! detach the given listener from the repository
   virtual tDiaResult detachListener( TListenerType* pListener )
   {
      return NotifierBase::detachListener( static_cast<void*>( pListener ) );
   }

protected:
   //! convert void* back to concrete type
   TListenerType* convertListenerType( void* pListener )
   {
      return reinterpret_cast<TListenerType*>( pListener );
   }
};

} // namespace ukernel

} // namespace dia

//#define DIA_M_ADD_NOTIFIER_ERROR_INFO()
//   virtual void vOnError ( const dia_ErrorInfo& errInfo )
//   {
//      std::list<void*> listenerRep { mListenerRep };
//      for ( std::list<void*>::iterator it = listenerRep.begin(); it != listenerRep.end(); ++it )
//      {
//         if ( *it ) { convertListenerType(*it)->vOnError(errInfo); }
//      }
//   }

//#define DIA_M_ADD_NOTIFIER_ERROR_INFO_INTERFACE()
//   virtual tVoid vOnError ( const dia_ErrorInfoInterface& errInfoInterface )
//   {
//      std::list<void*> listenerRep { mListenerRep };
//      for ( std::list<void*>::iterator it = listenerRep.begin(); it != listenerRep.end(); ++it )
//      {
//         if ( *it ) { convertListenerType(*it)->vOnError(errInfoInterface); }
//      }
//   }


/*
 * __CTC__ will be defined automatically, if Testwell CTC++ code instrumentation is activated or dependent from the compiler option BUILD_COVERAGE.
 * If BUILD_COVERAGE is set to "gcov", the define __CTC__ will also be defined and the trace macros will have another content than for production code.
 *
 * This is necessary because the tool CTC++ which is used in VRTE environment for generating the code coverage deals with these macros
 * in another way than i.E. GCOV/LCOV in Linux environment. As a result the production code macros would lead to more lines which are
 * not covered in case of branches which will not be covered by a unit test and contains such trace macros. This makes the coverage reports
 * confusing and results in a lower coverage than in reality.
 * The difference between the two versions of the following macros are that the if-statements are removed from the macros.
 *
 * So in the case that you want to make changes or extensions on these macros, take care that you always edit both versions.
 */
#ifdef __CTC__

DIA_PRAGMA_WARNING( "Using CTC_OPTION trace macros - do not use in production code (not fail safe)" )

#define DIA_M_ADD_NOTIFIER_NO_ARG( funcName )                                                     \
   void funcName() override                                                                       \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         convertListenerType( *it )->funcName();                                                  \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_ONE_ARG( funcName, pType1 )                                            \
   void funcName( pType1 p1 ) override                                                            \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         convertListenerType( *it )->funcName( p1 );                                              \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_ONE_ARG_REF( funcName, pType1 )                                        \
   virtual void funcName( pType1 & p1 )                                                           \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         convertListenerType( *it )->funcName( p1 );                                              \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_TWO_ARG( funcName, pType1, pType2 )                                    \
   void funcName( pType1 p1, pType2 p2 ) override                                                 \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         convertListenerType( *it )->funcName( ( p1 ), ( p2 ) );                                  \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_THREE_ARG( funcName, pType1, pType2, pType3 )                                \
   void funcName( pType1 p1, pType2 p2, pType3 p3 ) override                                            \
   {                                                                                                    \
      std::list<void*> listenerRep { mListenerRep };                                                    \
      for( std::list<void*>::const_iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                                 \
         convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ) );                                \
      }                                                                                                 \
   }

#define DIA_M_ADD_NOTIFIER_FOUR_ARG( funcName, pType1, pType2, pType3, pType4 )                   \
   void funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4 ) override                           \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ) );                  \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_FIVE_ARG( funcName, pType1, pType2, pType3, pType4, pType5 )           \
   tVoid funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4, pType5 p5 ) override               \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ), ( p5 ) );          \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_SIX_ARG( funcName, pType1, pType2, pType3, pType4, pType5, pType6 )    \
   tVoid funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4, pType5 p5, pType6 p6 ) override    \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ), ( p5 ), ( p6 ) );  \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_SEVEN_ARG( funcName, pType1, pType2, pType3, pType4, pType5, pType6, pType7 )  \
   tVoid funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4, pType5 p5, pType6 p6, pType7 p7 ) override \
   {                                                                                                      \
      std::list<void*> listenerRep { mListenerRep };                                                      \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it )         \
      {                                                                                                   \
         convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ), ( p5 ), ( p6 ), ( p7 ) );  \
      }                                                                                                   \
   }

#else // __CTC__

#define DIA_M_ADD_NOTIFIER_NO_ARG( funcName )                                                     \
   void funcName() override                                                                       \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         if( *it ) { convertListenerType( *it )->funcName(); }                                    \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_ONE_ARG( funcName, pType1 )                                            \
   void funcName( pType1 p1 ) override                                                            \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         if( *it ) { convertListenerType( *it )->funcName( p1 ); }                                \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_ONE_ARG_REF( funcName, pType1 )                                        \
   virtual void funcName( pType1 & p1 )                                                           \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         if( *it ) { convertListenerType( *it )->funcName( p1 ); }                                \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_TWO_ARG( funcName, pType1, pType2 )                                    \
   void funcName( pType1 p1, pType2 p2 ) override                                                 \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         if( nullptr != *it ) { convertListenerType( *it )->funcName( ( p1 ), ( p2 ) ); }         \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_THREE_ARG( funcName, pType1, pType2, pType3 )                                \
   void funcName( pType1 p1, pType2 p2, pType3 p3 ) override                                            \
   {                                                                                                    \
      std::list<void*> listenerRep { mListenerRep };                                                    \
      for( std::list<void*>::const_iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                                 \
         if( nullptr != *it ) { convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ) ); }       \
      }                                                                                                 \
   }

#define DIA_M_ADD_NOTIFIER_FOUR_ARG( funcName, pType1, pType2, pType3, pType4 )                   \
   void funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4 ) override                           \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         if( *it ) { convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ) ); }    \
      }                                                                                           \
   }

#define DIA_M_ADD_NOTIFIER_FIVE_ARG( funcName, pType1, pType2, pType3, pType4, pType5 )                \
   void funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4, pType5 p5 ) override                     \
   {                                                                                                   \
      std::list<void*> listenerRep { mListenerRep };                                                   \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it )      \
      {                                                                                                \
         if( *it ) { convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ), ( p5 ) ); } \
      }                                                                                                \
   }

#define DIA_M_ADD_NOTIFIER_SIX_ARG( funcName, pType1, pType2, pType3, pType4, pType5, pType6 )                 \
   void funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4, pType5 p5, pType6 p6 ) override                  \
   {                                                                                                           \
      std::list<void*> listenerRep { mListenerRep };                                                           \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it )              \
      {                                                                                                        \
         if( *it ) { convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ), ( p5 ), ( p6 ) ); } \
      }                                                                                                        \
   }

#define DIA_M_ADD_NOTIFIER_SEVEN_ARG( funcName, pType1, pType2, pType3, pType4, pType5, pType6, pType7 )               \
   void funcName( pType1 p1, pType2 p2, pType3 p3, pType4 p4, pType5 p5, pType6 p6, pType7 p7 ) override               \
   {                                                                                                                   \
      std::list<void*> listenerRep { mListenerRep };                                                                   \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it )                      \
      {                                                                                                                \
         if( *it ) { convertListenerType( *it )->funcName( ( p1 ), ( p2 ), ( p3 ), ( p4 ), ( p5 ), ( p6 ), ( p7 ) ); } \
      }                                                                                                                \
   }

#endif // __CTC__

#endif // DIA_UCORE_NOTIFIER_H_INCLUDED
