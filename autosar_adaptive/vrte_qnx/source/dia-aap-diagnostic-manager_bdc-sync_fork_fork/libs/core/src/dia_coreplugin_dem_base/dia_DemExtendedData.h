/*!
 * \file
 *
 * \brief      Extended Data Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_IPersistentObject.h>
#include <vector>


namespace dia {

namespace dem {

class ExtendedData
   : public persistence::IPersistentObject
{
public:

   //! Create a new ExtendedData object with a given DID
   //!
   ExtendedData()
      : persistence::IPersistentObject()
   {
   }

   //! remove content from m_Data
   void reset()
   {
      DIA_TR_SCOPE();
      m_Data.clear();
   }

   bool operator==( ExtendedData const& f_cmp ) const
   {
      return( m_Data == f_cmp.m_Data );
   }

public:
   std::vector<uint8_t> m_Data;       //! ExtendedData collected for associated DiagnosticParameter(s)

   //! Load status
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! Save status
   void save( std::vector<uint8_t>& f_db ) override;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_H_INCLUDED
