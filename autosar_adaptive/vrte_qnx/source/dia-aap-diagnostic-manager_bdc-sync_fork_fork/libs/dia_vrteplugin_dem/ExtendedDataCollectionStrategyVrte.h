//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_DEM_EXTENDEDDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_DEM_EXTENDEDDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED


#include <dia_DemExtendedDataCollectionStrategy.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataElementProxy.h>
#include <aradiagd_flatcfg_generated.h>
#include <map>

namespace dia {

namespace dem {

class ExtendedDataCollectionStrategyVrte
   : public ExtendedDataCollectionStrategy
{
private:
   //! Constructor
   ExtendedDataCollectionStrategyVrte( const ARADIAGDFlatBuffer::DiaVrtepluginDem& );

public:
   ~ExtendedDataCollectionStrategyVrte() = default;

   //! Prevent copy and assign operation
   ExtendedDataCollectionStrategyVrte( const ExtendedDataCollectionStrategyVrte& ) = delete;

   ExtendedDataCollectionStrategyVrte& operator=( const ExtendedDataCollectionStrategyVrte ) = delete;

   // This is not thread safe! This is not an issue because it is called from the main thread.
   static std::shared_ptr<ExtendedDataCollectionStrategyVrte> createInstance( const ARADIAGDFlatBuffer::DiaVrtepluginDem& );

   static std::shared_ptr<ExtendedDataCollectionStrategyVrte> getInstance();

   //! Collect the ExtendedData information
   //! \param[in] f_EventRecord
   //! \param[in,out] f_pRecords
   tDiaResult collectExtendedData( EventRecord&, std::list<std::shared_ptr<ExtendedDataRecord>>& f_pRecords ) override;

private:
   static std::set<std::uint8_t> getRecordNumbers( const std::list<std::shared_ptr<ExtendedDataRecord>>& f_extendedDataRecords );
   static void fillExtendedDataFromResponse( std::uint32_t f_recordNumber, std::list<std::shared_ptr<ExtendedDataRecord>> f_extendedDataRecords, ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_response );

   std::map<std::uint32_t, dia::vrte::rbdiag::diagnosticservices::DataElementProxy> m_dataElementProxyMap {};
   static std::shared_ptr<ExtendedDataCollectionStrategyVrte>                       m_instance_sp;
};

} // namespace dem

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_DEM_EXTENDEDDATACOLLECTIONSTRATEGYVRTE_H_INCLUDED
