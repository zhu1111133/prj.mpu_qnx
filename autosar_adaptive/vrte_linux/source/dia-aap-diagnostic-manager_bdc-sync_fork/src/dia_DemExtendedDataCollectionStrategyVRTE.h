/*!
 * \file
 *
 * \brief      Extended Data Collection Strategy -- concrete implementation VRTE
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    src
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_VRTE_H_INCLUDED
#define DIA_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_VRTE_H_INCLUDED

// C++ standard library headers
#include <condition_variable>
#include <map>
#include <memory>
#include <set>
#include <queue>

// project headers
#include <dia_core.h>
#include <dia_DemExtendedDataCollectionStrategy.h>
#include <dia_Message.h>
#include <dia_MessageBuffer.h>


namespace dia {

namespace dem {

class EventRecord;
class ServiceAccessInfo;

//! Singleton_ExtData Class will be part of uCore soon ( \todo remove afterwards)
//! Ensure we have only a single instance of the object. Lifetime is tracked via c++ memory management.
template<typename T>
class Singleton_ExtData
{
public:
   //! Get pointer to the object, if it does not exist we will create an object.
   static T* getInstance()
   {
      DIA_DBG_TR_INF( "Singleton_ExtData: getInstance" );
      static auto& instance = []( ) -> T&
                              {
                                 m_instance = std::make_unique<T>();
                                 DIA_DBG_TR_INF( "Singleton_ExtData: getInstance new created." );

                                 if( nullptr != m_instance )
                                 {
                                    m_instance->setup();
                                 }

                                 return *m_instance;
                              }
                                 ();

      return &( instance );
   }

   //! Delete the old object and create a new one.
   static void resetInstance() noexcept
   {
      if( nullptr != m_instance )
      {
         m_instance->tearDown();
      }
      m_instance.reset( nullptr );
      DIA_DBG_TR_INF( "Singleton_ExtData: reset to nullptr" );
      m_instance = std::make_unique<T>();

      if( nullptr != m_instance )
      {
         m_instance->setup();
      }
      DIA_DBG_TR_INF( "Singleton_ExtData: new created" );
   }

   //! Shall not be used. Only to be backward compatible
   static void deleteInstance() noexcept
   {
      DIA_TR_INF( "Singleton_ExtData deleted ... shall not be called by the user." );
   }

private:
   static std::unique_ptr<T> m_instance;  //!< Instance of this object
};
template<typename T>
std::unique_ptr<T> Singleton_ExtData<T>::m_instance;


// ----------------------------------------------------------------------------


class ExtendedDataCollectionStrategyVRTE
   : public ExtendedDataCollectionStrategy,
     public Singleton_ExtData<ExtendedDataCollectionStrategyVRTE>
{
   //! Singleton_ExtData can create this Manager
   friend Singleton_ExtData;

public:
   ~ExtendedDataCollectionStrategyVRTE() noexcept override;

   //! Prevent copy and assign operation
   ExtendedDataCollectionStrategyVRTE( const ExtendedDataCollectionStrategyVRTE& ) = delete;

   ExtendedDataCollectionStrategyVRTE& operator=( const ExtendedDataCollectionStrategyVRTE ) = delete;

   //! Collect the ExtendedData information
   //!
   //! \param[in] f_EventRecord
   //! \param[in,out] f_pRecords
   tDiaResult collectExtendedData( EventRecord const& f_EventRecord, std::list<std::shared_ptr<ExtendedDataRecord>>& f_pRecords ) override;

private:

   //! For future use.
   tDiaResult setup();

   //! Clear all members (especially static ones) of this object.
   tDiaResult tearDown();

   //! Check if we have an element in the queue and process if we are not busy.
   tDiaResult handleQueue();

   //! Callback method which will be called when internal service to retrieve data elements is processed.
   //! \TODO: add handling for these situations:
   //!      --> timeouts on collecting information for an extended data record?
   //!      --> Not all DataElements values are received (--> padding: separate story #23293)
   static void onReadExtDataRecResponse( engine::MessageBuffer const* const f_pMsgBuffer );

public:
   //! Constructor
   ExtendedDataCollectionStrategyVRTE();

private:
   std::string const                                                                                m_CustomResponseMethodName { "ExtendedDataCollectionStrategyVRTE_ResponseMethod" }; //!< Name of the response method used for callback
   static bool                                                                                      m_SetupIsDone;                                                                      //!< Used to check if we need to call setup
   static bool                                                                                      m_Processing;                                                                       //!< Used to check if we currently processing a request
   static std::queue<std::pair<EventRecord const&, std::list<std::shared_ptr<ExtendedDataRecord>>>> m_Queue;                                                                            //!< Queue where we hold new request
};

/*std::shared_ptr<ExtendedDataCollectionStrategyVRTE>*/ ExtendedDataCollectionStrategyVRTE* getInstanceOfExtendedDataCollectionStrategyVRTE();
void releaseInstanceOfExtendedDataCollectionStrategyVRTE();

} // namespace dem

} // namespace dia

#endif // DIA_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_VRTE_H_INCLUDED
