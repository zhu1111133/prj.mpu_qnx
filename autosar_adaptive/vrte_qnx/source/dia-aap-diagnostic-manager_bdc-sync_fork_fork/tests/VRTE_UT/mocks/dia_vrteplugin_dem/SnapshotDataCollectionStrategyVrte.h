//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_SNAPSHOTDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_SNAPSHOTDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED

#include <dia_DemSnapshotDataCollectionStrategy.h>
#include <aradiagd_flatcfg_generated.h>
#include <cstdint>
#include <list>
#include <memory>

#include <gmock/gmock.h>

namespace dia {

namespace dem {

// Forward declaration
class SnapshotDataCollectionStrategyVrte;

class SnapshotDataCollectionStrategyVrteMockHelper
{
public:
   static SnapshotDataCollectionStrategyVrteMockHelper& getInstance()
   {
      static SnapshotDataCollectionStrategyVrteMockHelper instance {};

      return instance;
   }

   MOCK_METHOD( std::shared_ptr<SnapshotDataCollectionStrategyVrte>, createInstanceMock, ( const ARADIAGDFlatBuffer::DiaVrtepluginDem& ) );
   MOCK_METHOD( std::shared_ptr<SnapshotDataCollectionStrategyVrte>, getInstanceMock, ( ) );
};


class SnapshotDataCollectionStrategyVrte final
   : public SnapshotDataCollectionStrategy
{
public:
   //! Prevent copy and assign operation
   SnapshotDataCollectionStrategyVrte( const SnapshotDataCollectionStrategyVrte& ) = delete;

   SnapshotDataCollectionStrategyVrte& operator=( const SnapshotDataCollectionStrategyVrte ) = delete;

   // This is not thread safe! This is not an issue because it is called from the main thread.
   static std::shared_ptr<SnapshotDataCollectionStrategyVrte> createInstance( const ARADIAGDFlatBuffer::DiaVrtepluginDem& f_flatbuffer )
   {
      return SnapshotDataCollectionStrategyVrteMockHelper::getInstance().createInstanceMock( f_flatbuffer );
   }

   static std::shared_ptr<SnapshotDataCollectionStrategyVrte> getInstance()
   {
      return SnapshotDataCollectionStrategyVrteMockHelper::getInstance().getInstanceMock();
   }

   //! Will be called if we shall collect all information. What happends if several triggers occurs before response is handled.
   MOCK_METHOD( tDiaResult, collectSnapshotData, ( EventRecord&, std::list<std::shared_ptr<SnapshotDataRecord>>& ), ( override ) );
};

} // namespace dem

} // namespace dia


#endif // TESTS_VRTE_UT_MOCKS_SNAPSHOTDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED
