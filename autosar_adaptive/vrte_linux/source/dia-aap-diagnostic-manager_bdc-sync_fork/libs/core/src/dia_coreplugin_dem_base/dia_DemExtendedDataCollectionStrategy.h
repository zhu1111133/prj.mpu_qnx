/*!
 * \file
 *
 * \brief      Extended Data Collection Strategy Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_H_INCLUDED

#include <dia_core.h>
#include <dia_DemExtendedDataRecord.h>

namespace dia {

namespace dem {

class EventRecord;

class ExtendedDataCollectionStrategy
   : public ukernel::ObjectWithUID
{
public:
   //! constructor
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ExtendedDataCollectionStrategy( std::string const f_Name )
      : ObjectWithUID( f_Name )
   {
   }

   ~ExtendedDataCollectionStrategy() override
   {
   }

   //! fill the identified extended data records of the given event record with extended data information
   //!
   //! \param[in]  f_rEventRecord
   //! \param[out] f_pRecords
   virtual tDiaResult collectExtendedData( EventRecord const& f_rEventRecord, std::list<std::shared_ptr<ExtendedDataRecord>>& f_pRecords ) = 0;

private:
   ExtendedDataCollectionStrategy() = delete;

   ExtendedDataCollectionStrategy( ObjectWithUID const& f_Obj ) = delete;

   ExtendedDataCollectionStrategy& operator=( ObjectWithUID const& f_Obj ) = delete;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_H_INCLUDED
