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
#ifndef TESTS_VRTE_UT_MOCKS_DEMEXTENDEDDATARECORD_H_
#define TESTS_VRTE_UT_MOCKS_DEMEXTENDEDDATARECORD_H_

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <dia_DemExtendedDataRecord.h>
#include <dia_DemExtendedData.h>

using namespace dia::dem;
class MockExtendedDataRecord
{
public:
   MOCK_METHOD0(reset, void());
   MOCK_METHOD0(getExtendedRecordNumber, uint8_t());
   MOCK_METHOD2(load, std::vector<uint8_t>::iterator( std::vector<uint8_t>& , std::vector<uint8_t>::iterator ));
   MOCK_METHOD1(save, void( std::vector<uint8_t>& ));
   MOCK_CONST_METHOD1(operator_eq, bool( ExtendedDataRecord const& ));
};

MockExtendedDataRecord* mockExtendedDataRecordptr { nullptr };

namespace dia 
{
namespace dem 
{

void ExtendedDataRecord::reset()
{
   if (!mockExtendedDataRecordptr)
   {
      std::cerr << "Initialize mockExtendedDataRecordptr!" << std::endl;
      return;
   }
   mockExtendedDataRecordptr->reset();
}

uint8_t ExtendedDataRecord::getExtendedRecordNumber() const
{
   if (!mockExtendedDataRecordptr)
   {
      std::cerr << "Initialize mockExtendedDataRecordptr!" << std::endl;
      return 0U;
   }
   return mockExtendedDataRecordptr->getExtendedRecordNumber();
}

std::vector<uint8_t>::iterator ExtendedDataRecord::load( std::vector<uint8_t>& f_Source, std::vector<uint8_t>::iterator f_it ) 
{
   if (!mockExtendedDataRecordptr)
   {
      std::cerr << "Initialize mockExtendedDataRecordptr!" << std::endl;
      return f_it;
   }
   return mockExtendedDataRecordptr->load( f_Source, f_it );
}

void ExtendedDataRecord::save( std::vector<uint8_t>& db ) 
{
   if (!mockExtendedDataRecordptr)
   {
      std::cerr << "Initialize mockExtendedDataRecordptr!" << std::endl;
      return;
   }
   mockExtendedDataRecordptr->save( db );
}

bool ExtendedDataRecord::operator==( ExtendedDataRecord const& f_cmp ) const
{
   if (!mockExtendedDataRecordptr)
   {
      std::cerr << "Initialize mockExtendedDataRecordptr!" << std::endl;
      return false;
   }
   return mockExtendedDataRecordptr->operator_eq( f_cmp );
}

std::vector<uint8_t>::iterator ExtendedData::load( std::vector<uint8_t>& f_Source, std::vector<uint8_t>::iterator f_it )
{
   (void)f_Source;
   return f_it;
}

void ExtendedData::save( std::vector<uint8_t>& db )
{
   (void)db;
}

} // namespace dem
} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DEMEXTENDEDDATARECORD_H_
