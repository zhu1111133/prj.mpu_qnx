/*!
 * \file
 *
 * \brief      UT for ByteBuffer Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"


#include <dia_core.h>
#include <dia_ByteBuffer.h>

namespace dia {

namespace ukernel {

class UTByteBuffer
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------

void UTByteBuffer::SetUp()
{
}

// ----------------------------------------------------------------------------

void UTByteBuffer::TearDown()
{
}

// ----------------------------------------------------------------------------

TEST_F( UTByteBuffer, constructor_array )
{
   uint8_t data[5];

   std::shared_ptr<ByteBuffer> newTestObj_sp { std::make_shared<ByteBuffer>( data, 5 ) };
}

// ----------------------------------------------------------------------------

TEST_F( UTByteBuffer, constructor_sharedPtrToVector )
{
   auto data { std::make_shared<std::vector<uint8_t>>() };

   std::shared_ptr<ByteBuffer> newTestObj_sp { std::make_shared<ByteBuffer>( data ) };
}

// --------------------------------------------------------------------------------------

TEST_F( UTByteBuffer, assignment )
{
   ByteBuffer newTestObj_sp1;
   ByteBuffer newTestObj_sp2( newTestObj_sp1 );

   newTestObj_sp1 = newTestObj_sp2;
}


// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
