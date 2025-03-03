/*!
 * \file
 *
 * \brief      Singleton Class
 *
 *              Usage:
 *                  class MyClass : public Singleton<MyClass>
 *
 *                  MyClass(){};
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_SINGLETON_H_INCLUDED
#define DIA_UCORE_SINGLETON_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ISingletonSetupAndTearDown.h>
#include <dia_LockScope.h>
#include <dia_Lock.h>

// 3rd library headers

// C++ standard library headers
#include <memory>


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

//!
//!   // Example For Usage
//!   class ExampleSingleton
//!      : public Singleton<ExampleSingleton>
//!   {
//!      // Singleton can create this Manager
//!      friend Singleton;
//!
//!   public:
//!      explicit ExampleSingleton();
//!      {
//!      }
//!
//!      virtual ~ExampleSingleton()
//!      {
//!      }
//!
//!   private:
//!      tDiaResult setupSingleton() override;
//!      tDiaResult tearDownSingleton() override;
//!   };
//!
template<typename T>
class Singleton
   : public ISingletonSetupAndTearDown
{
   //! This class will track the lifetime of the singleton itself.
   //! At system end this class will cleanup the created singleton.
   class SingletonMonitor
   {
public:
      SingletonMonitor( T* f_obj_p )
         : m_obj_p( f_obj_p )
      {
         DIA_STD_TRACER( __FUNCTION__, "for", typeid( T ).name(), "at", m_obj_p );
      }

      ~SingletonMonitor()
      {
         DIA_STD_TRACER( __FUNCTION__, "for", typeid( T ).name(), "at", m_obj_p );

         if( nullptr != m_obj_p )
         {
            (void) m_obj_p->tearDownSingleton();
            delete m_obj_p;
            m_obj_p = nullptr;
         }
      }

      // Delete the copy constructor
      SingletonMonitor( const SingletonMonitor& ) = delete;

      // Delete the assignment operator
      SingletonMonitor& operator=( const SingletonMonitor& ) = delete;

private:
      //! Pointer to singleton this class is monitoring
      T* m_obj_p { nullptr };
   };

public:
   static T* createInstance()
   {
      return getInstance();
   }

   //! Get pointer to the object, if it does not exist we will create an object.
   static T* getInstance()
   {
      DIA_DBG_TR_INF( "Singleton: getInstance" );

      // if we are in shutdown mode, prevent from recreation
      if( s_shutdownMode )
      {
         DIA_DBG_TR_INF( "Singleton: we are in shutdown mode" );

         return( nullptr );
      }

      if( !s_initDone )
      {
         DIA_DBG_TR_INF( "Singleton: we need to init singleton" );
         ukernel::LockScope lockScope( s_lock );

         if( nullptr == s_instance_p )
         {
            s_instance_p = new T();

            if( DIA_SUCCESS != s_instance_p->setupSingleton() )
            {
               DIA_TR_FAT( "Setup for Singleton failed." );
               delete s_instance_p;
               s_instance_p = nullptr;
            }
            else
            {
               // create a unique ptr monitoring object, which will delete the singleton at the end of its own lifetime.
               static auto s_monitor = std::make_unique<SingletonMonitor>( s_instance_p );
               DIA_DBG_TR_INF( "Singleton: getInstance newly created." );
               s_initDone = true;
            }
         }
      }

      DIA_DBG_TR_INF( "Singleton: return singleton" );

      return s_instance_p;
   }

   //! Delete the old object and create a new one using placement new approach.
   static T* resetInstance() noexcept
   {
      // if we are in shutdown mode, prevent from recreation
      if( s_shutdownMode )
      {
         DIA_DBG_TR_INF( "Singleton: we are in shutdown mode" );

         return( nullptr );
      }

      if( DIA_SUCCESS != s_instance_p->tearDownSingleton() )
      {
         DIA_TR_FAT( "tearDownSingleton failed." );
      }

      s_instance_p->~T();
      s_instance_p = new( s_instance_p ) T;

      if( DIA_SUCCESS != s_instance_p->setupSingleton() )
      {
         DIA_TR_FAT( "setupSingleton failed." );
      }
      DIA_DBG_TR_INF( "Singleton: new created" );

      return s_instance_p;
   }

   //! Shall not be used. Only to be backward compatible
   static void deleteInstance() noexcept
   {
      s_shutdownMode = false;
      DIA_TR_INF( "Singleton deleted ... shall not be called by the user." );
   }

   Singleton()
   {
      DIA_STD_TRACER( __FUNCTION__, "for", typeid( T ).name() );
   }

   // Delete the copy constructor
   Singleton( const Singleton& ) = delete;

   // Delete the assignment operator
   Singleton& operator=( const Singleton& ) = delete;

   //! Method to inform singleton that we are in shutdown mode, thus we will not recreate the object or provide new references to this class
   void setShutdownMode( bool f_mode = true )
   {
      s_shutdownMode = f_mode;
   }

   //! To setup this singleton (should be overwritten by special singleton class)
   tDiaResult setupSingleton() override
   {
      return DIA_SUCCESS;
   }

   //! To tearDown this singleton (should be overwritten by special singleton class)
   tDiaResult tearDownSingleton() override
   {
      return DIA_SUCCESS;
   }

protected:
   ~Singleton()
   {
      DIA_STD_TRACER( __FUNCTION__, "for", typeid( T ).name() );
   }

private:
   static T*            s_instance_p;     //!< Instance of the singleton
   static bool          s_shutdownMode;   //!< Shutdown flag, should be set to avoid recreation of this singleton
   static ukernel::Lock s_lock;           //!< To avoid racetime creation issues
   static bool          s_initDone;       //!< To lock getInstance only on first call
};

template<typename T>
T * Singleton<T>::s_instance_p;

template<typename T>
bool Singleton<T>::s_shutdownMode { false };

template<typename T>
bool Singleton<T>::s_initDone { false };

template<typename T>
ukernel::Lock Singleton<T>::s_lock( "Singleton" );

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_SINGLETON_H_INCLUDED
