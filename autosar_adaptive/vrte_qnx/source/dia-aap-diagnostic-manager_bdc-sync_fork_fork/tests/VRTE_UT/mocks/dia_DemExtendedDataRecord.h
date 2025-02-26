//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_DEMEXTENDEDDATARECORD_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_DEMEXTENDEDDATARECORD_H_INCLUDED

#include "mock_delegatee.h"
#include "gmock/gmock.h"

namespace dia {

namespace dem {

class ExtendedDataMock
{
public:
   ExtendedDataMock() = default;

   ~ExtendedDataMock() = default;

   std::vector<uint8_t> m_Data {};
};

class ExtendedDataRecord
{
public:
   ExtendedDataRecord() = delete;

   ExtendedDataRecord( uint8_t const )
   {
   }

   ~ExtendedDataRecord() = default;

   MOCK_METHOD( uint8_t, getExtendedRecordNumber, ( ), ( const ) );

   //! vector of extended data stored in this record
   std::vector<std::unique_ptr<ExtendedDataMock>> m_ExtendedDataRepo {};
};

} // namespace dem

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIA_DEMEXTENDEDDATARECORD_H_INCLUDED
