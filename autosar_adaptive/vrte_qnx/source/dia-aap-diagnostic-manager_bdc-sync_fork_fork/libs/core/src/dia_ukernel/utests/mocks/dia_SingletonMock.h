/**
 * \file
 *
 * \brief base class for singleton mocks
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_DIA_SINGLETON_MOCK_H_INCLUDED
#define DIA_UKERNEL_DIA_SINGLETON_MOCK_H_INCLUDED

// project headers
// -

// 3rd library headers
// -

// C++ standard library headers
// -

namespace dia {

namespace ukernel {

class SingletonMockSettings
{
public:

   SingletonMockSettings() = default;

   virtual ~SingletonMockSettings() = default;

   void storeAndSet( bool const f_useMockSingleton, bool const f_preventSingletonCreation = false )
   {
      m_preventSingletonCreationStored = m_preventSingletonCreation;
      m_useMockSingletonStored         = m_useMockSingleton;

      m_useMockSingleton         = f_useMockSingleton;
      m_preventSingletonCreation = f_preventSingletonCreation;
   }

   void restore()
   {
      m_preventSingletonCreation = m_preventSingletonCreationStored;
      m_useMockSingleton         = m_useMockSingletonStored;
   }

   bool m_preventSingletonCreation { false };
   bool m_useMockSingleton { false };

private:
   bool m_preventSingletonCreationStored { false };
   bool m_useMockSingletonStored { false };
};

template<typename T1, typename T2>
class SingletonMockUTGetter
{
public:
   static T1* getInstanceGeneric()
   {
      if( T2::s_settings.m_useMockSingleton )
      {
         return ( T2::s_settings.m_preventSingletonCreation ) ? nullptr : T2::getInstance();
      }

      return T1::getInstance();
   }

   static void releaseInstanceGeneric()
   {
      if( T2::s_settings.m_useMockSingleton )
      {
         if( false == T2::s_settings.m_preventSingletonCreation )
         {
            T2::deleteInstance();
         }
      }
      else
      {
         T1::deleteInstance();
      }
   }

   // Each derived class has its own static member s_settings.
   // But take care of the following execptional case:
   // All derived classes with _exactly the same template paramameters T1 and T2_ share the same s_settings (!)
   static ukernel::SingletonMockSettings s_settings;
};

// init static member
template<typename T1, typename T2>
ukernel::SingletonMockSettings SingletonMockUTGetter<T1, T2>::s_settings;

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_DIA_SINGLETON_MOCK_H_INCLUDED
