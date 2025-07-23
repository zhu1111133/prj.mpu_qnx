/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DEMSNAPSHOTDATA_H_
#define TESTS_VRTE_UT_MOCKS_DEMSNAPSHOTDATA_H_

#include "gmock/gmock.h"

namespace dia {

namespace dem {

class SnapshotData
{
public:
   SnapshotData() = delete;

   //! Create a new SnapshotData object with a given DID
   //!
   //! \param[in] f_DID -- DID for this SnapshotData object
   SnapshotData( uint16_t const f_DID )
      : m_DID{ f_DID }
   {
      DIA_DBG_TR_INF( "Creating SnapshotData for DID = 0x%x", f_DID );
   }

   //! remove content from m_Data
   void reset()
   {
      DIA_TR_SCOPE();
      m_Data.clear();
   }

   bool operator==( SnapshotData const& f_cmp ) const
   {
      return ( m_DID == f_cmp.m_DID ) && ( m_Data == f_cmp.m_Data );
   }

public:
   uint16_t             m_DID { 0U }; //! DID of this SnapshotData
   std::vector<uint8_t> m_Data;       //! SnapshotData collected for connected DID
};

} // namespace dem

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DEMSNAPSHOTDATA_H_
