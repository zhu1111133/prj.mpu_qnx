//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_VRTEPLUGIN_DEM_EXTENDEDDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_VRTEPLUGIN_DEM_EXTENDEDDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED

#include <dia_DemExtendedDataCollectionStrategy.h>
#include <aradiagd_flatcfg_generated.h>
#include <map>

#include <gmock/gmock.h>

namespace dia {

namespace dem {

// Forward declaration
class ExtendedDataCollectionStrategyVrte;

class ExtendedDataCollectionStrategyVrteMockHelper
{
public:
   static ExtendedDataCollectionStrategyVrteMockHelper& getInstance()
   {
      static ExtendedDataCollectionStrategyVrteMockHelper instance {};

      return instance;
   }

   MOCK_METHOD( std::shared_ptr<ExtendedDataCollectionStrategyVrte>, createInstanceMock, ( const ARADIAGDFlatBuffer::DiaVrtepluginDem& ) );
   MOCK_METHOD( std::shared_ptr<ExtendedDataCollectionStrategyVrte>, getInstanceMock, ( ) );
};


class ExtendedDataCollectionStrategyVrte final
   : public ExtendedDataCollectionStrategy
{
public:
   //! Prevent copy and assign operation
   ExtendedDataCollectionStrategyVrte( const ExtendedDataCollectionStrategyVrte& ) = delete;

   ExtendedDataCollectionStrategyVrte& operator=( const ExtendedDataCollectionStrategyVrte ) = delete;

   // This is not thread safe! This is not an issue because it is called from the main thread.
   static std::shared_ptr<ExtendedDataCollectionStrategyVrte> createInstance( const ARADIAGDFlatBuffer::DiaVrtepluginDem& f_flatbuffer )
   {
      return ExtendedDataCollectionStrategyVrteMockHelper::getInstance().createInstanceMock( f_flatbuffer );
   }

   static std::shared_ptr<ExtendedDataCollectionStrategyVrte> getInstance()
   {
      return ExtendedDataCollectionStrategyVrteMockHelper::getInstance().getInstanceMock();
   }

   MOCK_METHOD( tDiaResult, collectExtendedData, ( EventRecord&, std::list<std::shared_ptr<ExtendedDataRecord>>& ), ( override ) );
};

} // namespace dem

} // namespace dia


#endif // TESTS_VRTE_UT_MOCKS_DIA_VRTEPLUGIN_DEM_EXTENDEDDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED
