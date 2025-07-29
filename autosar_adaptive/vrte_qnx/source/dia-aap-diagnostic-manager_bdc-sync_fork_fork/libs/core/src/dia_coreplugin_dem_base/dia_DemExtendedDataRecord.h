/*!
 * \file
 *
 * \brief      Extended Data Record
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_RECORD_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_RECORD_H_INCLUDED

#include <dia_core.h>
#include <vector>
#include <dia_DemExtendedData.h>
#include <dia_IPersistentObject.h>

#include <memory> // for shared pointer

namespace dia {

namespace dem {

class ExtendedDataRecord
   : public persistence::IPersistentObject
{
public:
   ExtendedDataRecord() = delete;

   ExtendedDataRecord( uint8_t const f_recno )
      : persistence::IPersistentObject(),
        m_ExtendedRecordNumber{ f_recno }
   {
   }

   ~ExtendedDataRecord()
   {
   }

   void reset();

   uint8_t getExtendedRecordNumber() const;

   //! Load status
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! Save status
   void save( std::vector<uint8_t>& f_db ) override;

   //! Compare operator
   bool operator==( ExtendedDataRecord const& f_cmp ) const;


   //! number of the record.
   uint8_t m_ExtendedRecordNumber { 0U };


   //! vector of extended data stored in this record
   std::vector<std::unique_ptr<ExtendedData>> m_ExtendedDataRepo;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_RECORD_H_INCLUDED
