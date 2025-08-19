//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_DEM_SNAPSHOTDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_DEM_SNAPSHOTDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED

#include <dia_DemSnapshotDataCollectionStrategy.h>
#include <dia/vrte/rbdiag/diagnosticservices/IDataIdentifierReader.h>
#include <aradiagd_flatcfg_generated.h>
#include <cstdint>
#include <list>
#include <map>
#include <memory>
#include <set>

namespace dia {

namespace dem {

class SnapshotDataCollectionStrategyVrte final
   : public SnapshotDataCollectionStrategy
{
private:
   //! Constructor
   SnapshotDataCollectionStrategyVrte( const ARADIAGDFlatBuffer::DiaVrtepluginDem& );

public:
   //! Prevent copy and assign operation
   SnapshotDataCollectionStrategyVrte( const SnapshotDataCollectionStrategyVrte& ) = delete;

   SnapshotDataCollectionStrategyVrte& operator=( const SnapshotDataCollectionStrategyVrte ) = delete;

   // This is not thread safe! This is not an issue because it is called from the main thread.
   static std::shared_ptr<SnapshotDataCollectionStrategyVrte> createInstance( const ARADIAGDFlatBuffer::DiaVrtepluginDem& );

   static std::shared_ptr<SnapshotDataCollectionStrategyVrte> getInstance();

   //! Will be called if we shall collect all information. What happends if several triggers occurs before response is handled.
   tDiaResult collectSnapshotData( EventRecord&, std::list<std::shared_ptr<SnapshotDataRecord>>& ) override;

private:
   static std::set<std::uint16_t> getDids( const std::list<std::shared_ptr<SnapshotDataRecord>>& f_snapshotDataRecords );
   static void fillSnapshotDataFromResponse( std::uint16_t f_did, std::list<std::shared_ptr<SnapshotDataRecord>> f_snapshotDataRecords, ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_response );


   /// @brief Map storing proxy objects for data collection strategy.
   /// Key: Data Identifier (DID)
   /// Value: Unique pointer to one of the proxy objects (DataIdentifierProxy or DataElementProxy).
   std::map<std::uint16_t, std::unique_ptr<dia::vrte::rbdiag::diagnosticservices::IDataIdentifierReader>> m_dataIdentifierProxyMap {};
   static std::shared_ptr<SnapshotDataCollectionStrategyVrte>                                             m_instance_sp;
};

} // namespace dem

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
